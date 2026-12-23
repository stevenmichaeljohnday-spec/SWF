#!/usr/bin/env python3
"""Recover private WWF Superstars ROM ZIP from a supplied Basic Fun firmware.

Source-neutral implementation of SquashFS v4 XZ inode/directory/block decoding;
never includes, downloads or publishes any ROM content itself.
"""
from __future__ import annotations
import argparse
import hashlib
import io
import json
import lzma
import struct
import zipfile
from pathlib import Path

FIELDS=('root_inode','bytes_used','id_table','xattr','inode_table',
        'directory_table','fragment_table','lookup')
REQUIRED=('24ad-07.35','24j2-0.118','24j3-0.119','24j4-0.115',
          '24j5-0.116','24j6-0.112','24j7-0.113','24j8-0.45',
          'c950.117','c951.114','24a9-0.46','24aa-0.58','24ab-0.12','24ac-06.34')
SPRITES=('c951.114','24j4-0.115','24j5-0.116','c950.117','24j2-0.118','24j3-0.119')
SPRITE_SIZE=(0x80000,0x40000,0x40000,0x80000,0x40000,0x40000)
BLOCK_SIZE=262144

def sha(raw:bytes)->str:return hashlib.sha256(raw).hexdigest()

class SquashImage:
    def __init__(self,data:bytes):
        if len(data)<96 or data[:4]!=b'hsqs':raise ValueError('not SquashFS v4')
        v=struct.unpack_from('<5I6H8Q',data)
        if v[5]!=4 or v[6]!=18 or v[9]!=4 or v[10]!=0 or v[3]!=BLOCK_SIZE:
            raise ValueError('unsupported SquashFS format (requires v4, XZ, 256KiB blocks)')
        self.b=data
        self.info=dict(zip(FIELDS,v[11:]))
        self.length=self.info['bytes_used']
        if not 96<=self.length<=len(data):raise ValueError('truncated SquashFS volume')
        self._meta_cache={}
    def meta(self,pos:int):
        if pos in self._meta_cache:return self._meta_cache[pos]
        if pos<96 or pos+2>self.length:raise ValueError('metadata position out of range')
        header=struct.unpack_from('<H',self.b,pos)[0]
        length=header&0x7fff
        if length<1 or pos+2+length>self.length:raise ValueError('bad metadata block')
        raw=self.b[pos+2:pos+2+length]
        if not header&0x8000:raw=lzma.decompress(raw,format=lzma.FORMAT_XZ)
        if len(raw)>8192:raise ValueError('oversized metadata block')
        self._meta_cache[pos]=(raw,pos+2+length)
        return self._meta_cache[pos]
    def read_metadata(self,table:int,block:int,offset:int,length:int)->bytes:
        if length<0 or length>1048576:raise ValueError('metadata read exceeds cap')
        pos=table+block;out=[]
        while length:
            raw,nxt=self.meta(pos)
            if offset>len(raw):raise ValueError('bad metadata offset')
            part=raw[offset:offset+length]
            if not part:raise ValueError('empty metadata block')
            out.append(part);length-=len(part)
            pos=nxt;offset=0
        return b''.join(out)
    def inode(self,ref:int):
        raw=self.read_metadata(self.info['inode_table'],ref>>16,ref&0xffff,32)
        kind,mode,uid,guid,mtime,index=struct.unpack_from('<HHHHII',raw)
        if kind==1:
            start,nlink,size,off,parent=struct.unpack_from('<IIHHI',raw,16)
            return {'type':'dir','start':start,'size':size,'offset':off,'ref':ref}
        if kind==2:
            start,fragment,offset,size=struct.unpack_from('<IIII',raw,16)
            return {'type':'file','start':start,'fragment':fragment,'offset':offset,'size':size,'ref':ref}
        raise ValueError('unsupported inode type '+str(kind))
    def directory(self,node):
        if node['type']!='dir':raise ValueError('not a directory')
        data=self.read_metadata(self.info['directory_table'],node['start'],node['offset'],node['size'])
        out=[];i=0
        while i+12<=len(data):
            count,start_block,inode_num=struct.unpack_from('<III',data,i);i+=12
            if count>255:raise ValueError('directory entry count too large')
            for _ in range(count+1):
                if i+8>len(data):raise ValueError('truncated directory entry')
                off,delta,kind,sz=struct.unpack_from('<HhHH',data,i);i+=8
                if sz>255 or i+sz+1>len(data):raise ValueError('invalid file name')
                name=data[i:i+sz+1].decode('utf-8');i+=sz+1
                out.append((name,(start_block<<16)|off,kind))
        return out
    def lookup(self,parts):
        node=self.inode(self.info['root_inode'])
        for name in parts:
            refs={item[0]:item[1] for item in self.directory(node)}
            if name not in refs:raise ValueError('missing SquashFS member '+name)
            node=self.inode(refs[name])
        return node
    def file_bytes(self,node):
        if node['type']!='file' or node['fragment']!=0xffffffff:
            raise ValueError('unsupported fragmented or non-regular file')
        size=node['size']
        if size<=0 or size>16*1024*1024:raise ValueError('ROM archive size invalid')
        count=(size+BLOCK_SIZE-1)//BLOCK_SIZE
        raw=self.read_metadata(self.info['inode_table'],node['ref']>>16,
                               (node['ref']&0xffff)+32,count*4)
        stored=struct.unpack('<'+'I'*count,raw)
        pos=node['start'];out=[];decoded=0;blocks=[]
        for idx,header in enumerate(stored):
            length=header&0xffffff;uncompressed=bool(header&0x1000000)
            expected=min(BLOCK_SIZE,size-decoded)
            if length<1 or length>BLOCK_SIZE or pos+length>self.length:
                raise ValueError('file data block out of bounds')
            raw=self.b[pos:pos+length];pos+=length
            chunk=raw if uncompressed else lzma.decompress(raw,format=lzma.FORMAT_XZ)
            if len(chunk)!=expected:raise ValueError('file block size differs')
            out.append(chunk);decoded+=len(chunk)
            blocks.append({'index':idx,'encoded_bytes':length,'decoded_bytes':len(chunk),
                           'xz':not uncompressed,'sha256':sha(chunk)})
        return b''.join(out),blocks

def recover_from_squash(data:bytes,include_bytes:bool=True):
    sq=SquashImage(data)
    node=sq.lookup(('wwe17','games','wwfsstaru7.zip'))
    packed,blocks=sq.file_bytes(node)
    with zipfile.ZipFile(io.BytesIO(packed)) as source:
        if source.testzip() is not None:raise ValueError('ROM CRC check failed')
        names=set(source.namelist())
        if names!=set(REQUIRED):raise ValueError('unexpected Superstars revision/member set')
        for name,length in zip(SPRITES,SPRITE_SIZE):
            if len(source.read(name))!=length:raise ValueError('sprite ROM length invalid')
        members=[{'name':f.filename,'size':f.file_size,'crc32':f'{f.CRC:08x}',
                  'sha256':sha(source.read(f.filename))} for f in source.infolist()]
    report={'source':'original owned firmware SquashFS file /wwe17/games/wwfsstaru7.zip',
            'zip_size_bytes':len(packed),'zip_sha256':sha(packed),
            'rom_crc_verified':14,'total_rom_components':len(members),
            'sprite_rom_components_verified':len(SPRITES),
            'complete_original_emulator_program_recovered':True,
            'native_wrestlers_integrated':0,'source_animation_ownership':'unmapped',
            'squashfs_block_evidence':blocks,'rom_members':members}
    return (packed if include_bytes else None),report

def extract_firmware(outer:Path,private_output:Path|None,report_path:Path):
    with zipfile.ZipFile(outer) as z:
        img_files=[n for n in z.namelist() if n.lower().endswith('.img')]
        if len(img_files)!=1:raise ValueError('firmware must contain exactly one IMG')
        img=z.read(img_files[0])
    offset=img.find(b'hsqs')
    if offset<0:raise ValueError('SquashFS image not found')
    original,report=recover_from_squash(img[offset:])
    report['firmware_sha256']=sha(outer.read_bytes())
    report['squashfs_offset_in_img']=offset
    report_path.parent.mkdir(parents=True,exist_ok=True)
    report_path.write_text(json.dumps(report,indent=2)+'\n')
    if private_output is not None:
        private_output.parent.mkdir(parents=True,exist_ok=True)
        if private_output.exists():raise ValueError('will not overwrite existing ROM archive')
        private_output.write_bytes(original)
    return report

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--firmware',required=True,type=Path)
    p.add_argument('--report',required=True,type=Path)
    p.add_argument('--private-rom-output',type=Path)
    args=p.parse_args()
    print(json.dumps({k:v for k,v in extract_firmware(args.firmware,args.private_rom_output,args.report).items()
                      if k not in ('rom_members','squashfs_block_evidence')},indent=2))
if __name__=='__main__':main()
