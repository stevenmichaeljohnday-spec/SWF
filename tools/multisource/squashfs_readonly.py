"""CP453: bounded, read-only SquashFS 4.0/XZ directory explorer.
The firmware image and any recovered assets remain private.
Uses documented SquashFS metadata block and directory-inode formats.
"""
from __future__ import annotations
import lzma,struct,sys,json
from pathlib import Path
class SquashFS:
 def __init__(self,path):
  self.blob=Path(path).read_bytes()
  b=self.blob
  if b[:4]!=b'hsqs':raise ValueError('missing SquashFS 4.0')
  self.inodes_count,self.mkfs_time,self.block_size,self.fragments=struct.unpack_from('<4I',b,4)
  self.compression_id,self.block_log,self.flags,self.idcount,self.major,self.minor=struct.unpack_from('<6H',b,20)
  (self.root_ref,self.bytes_used,self.id_start,self.xattr_start,self.inode_start,self.dir_start,self.fragment_start,self.lookup_start)=struct.unpack_from('<8Q',b,32)
  if self.major!=4 or self.minor!=0 or self.compression_id!=4 or self.bytes_used>len(b) or not self.inode_start<self.dir_start<self.bytes_used:raise ValueError('unsupported/corrupt SquashFS')
  self.inode_data,self.inode_pos=self._meta_region(self.inode_start,self.dir_start)
  self.dir_data,self.dir_pos=self._meta_region(self.dir_start,self.fragment_start)
 def _meta_region(self,start,end):
  p=start;chunks=[];positions={};cursor=0
  while p<end:
   h=struct.unpack_from('<H',self.blob,p)[0];size=h&0x7fff
   if not size or size>8192 or p+size+2>end:raise ValueError(f'bad metablock at {p} (size {size})')
   data=self.blob[p+2:p+2+size]
   if not h&0x8000:data=lzma.decompress(data)
   if not 0<len(data)<=8192:raise ValueError(f'bad decoded block {p}')
   positions[p-start]=cursor
   chunks.append(data);cursor+=len(data);p+=2+size
  return b''.join(chunks),positions
 def inode(self,ref):
  block=(ref>>16)&0xffffffff;offset=ref&0xffff
  if block not in self.inode_pos:raise ValueError('unknown inode metablock '+hex(block))
  ptr=self.inode_pos[block]+offset;d=self.inode_data
  if ptr+16>len(d):raise ValueError('inode truncated')
  typ,perm,uid,gid,mtime,num=struct.unpack_from('<4H2I',d,ptr)
  meta={'type':typ,'number':num,'ref':ref,'permissions':perm};ptr+=16
  if typ==1:
   start,nlink,size,off,parent=struct.unpack_from('<IIHHI',d,ptr)
   meta.update(start=start,size=size,offset=off,parent=parent)
  elif typ==8:
   nlink,size,start,parent,index_count,off,xattr=struct.unpack_from('<IIIIHHI',d,ptr)
   meta.update(start=start,size=size,offset=off,parent=parent,index_count=index_count)
  elif typ==2:
   start,frag,off,size=struct.unpack_from('<4I',d,ptr)
   meta.update(start=start,fragment=frag,fragment_offset=off,size=size)
   blocks=(size//self.block_size) if frag!=0xffffffff else (size+self.block_size-1)//self.block_size
   if blocks>100000:raise ValueError('invalid block count')
   meta['block_sizes']=list(struct.unpack_from('<'+str(blocks)+'I',d,ptr+16)) if blocks else []
  elif typ==9:
   start,size,sparse,nlink,frag,off,xattr=struct.unpack_from('<3Q4I',d,ptr)
   meta.update(start=start,fragment=frag,fragment_offset=off,size=size)
   blocks=(size//self.block_size) if frag!=0xffffffff else (size+self.block_size-1)//self.block_size
   if blocks>100000:raise ValueError('invalid block count')
   meta['block_sizes']=list(struct.unpack_from('<'+str(blocks)+'I',d,ptr+40)) if blocks else []
  elif typ in (3,10):
   nlink,size=struct.unpack_from('<2I',d,ptr);meta['link']=d[ptr+8:ptr+8+size].decode('utf-8','replace')
  return meta
 def entries(self,ino):
  if ino['type'] not in (1,8):return []
  if ino['size']<=3:return []
  if ino['start'] not in self.dir_pos:raise ValueError('bad dir metadata offset')
  ptr=self.dir_pos[ino['start']]+ino['offset'];end=ptr+ino['size']-3
  if end>len(self.dir_data):raise ValueError('directory out of bounds')
  entries=[];d=self.dir_data
  while ptr<end:
   if ptr+12>end:raise ValueError('truncated directory header')
   count,start,inode_base=struct.unpack_from('<III',d,ptr);ptr+=12
   if count>255:raise ValueError('directory header count too high')
   for _ in range(count+1):
    if ptr+8>end:raise ValueError('truncated directory entry')
    off,offset,typ,name_len=struct.unpack_from('<HhHH',d,ptr);ptr+=8
    name_len+=1
    if not name_len<=256 or ptr+name_len>end:raise ValueError('bad name len')
    name=d[ptr:ptr+name_len].decode('utf-8','replace');ptr+=name_len
    entries.append({'name':name,'type':typ,'inode_number':inode_base+offset,'ref':(start<<16)|off})
  return entries
 def walk(self,max_depth=24):
  visited=set();stack=[('',self.root_ref,0)];out=[]
  while stack:
   name,ref,depth=stack.pop()
   if ref in visited:continue
   visited.add(ref)
   node=self.inode(ref);node['path']=name
   out.append(node)
   if node['type'] in (1,8):
    if depth>=max_depth:continue
    children=self.entries(node)
    for e in reversed(children):
     if '/' in e['name'] or e['name'] in ('..','.'):raise ValueError('invalid path')
     stack.append((name+'/'+e['name'],e['ref'],depth+1))
  return out
 def file_data(self,node,max_bytes=16_000_000):
  if node['type'] not in (2,9):raise ValueError('not a regular file')
  if node['size']>max_bytes:raise ValueError('too large')
  data=[];pos=node['start'];remain=node['size'];bs=self.block_size
  for block in node['block_sizes']:
   is_uncomp=bool(block&0x1000000);size=block&0xffffff
   expected=min(bs,remain)
   if not size:
    data.append(bytes(expected))
   else:
    if pos+size>self.bytes_used:raise ValueError('file data out of bounds')
    raw=self.blob[pos:pos+size];pos+=size
    part=raw if is_uncomp else lzma.decompress(raw)
    if len(part)!=expected:raise ValueError('bad file data chunk')
    data.append(part)
   remain-=expected
  if remain>0:
   # Fragment table needed for trailing partial-block files. Avoid guessing.
   raise NotImplementedError(f'fragment extraction not yet implemented ({remain} bytes)')
  return b''.join(data)
if __name__=='__main__':
 fs=SquashFS(sys.argv[1]);items=fs.walk()
 for it in items:print(f"{it['type']}\t{it.get('size',0)}\t{it['path']}")
 print(f'FILES={len(items)} / INODES={fs.inodes_count}',file=sys.stderr)
