#!/usr/bin/env python3
"""CRC-verified RNC method-1 recovery from 1992 Ocean Amiga donor disk images.

Format reference: https://github.com/bitplane/propack (Unlicense).
This implementation returns ONLY validated source bytes. It does not make
claims about wrestler identities, palettes, frame widths or animation order.
"""
from pathlib import Path
import struct, hashlib, csv, argparse

def crc16(data):
    crc=0
    for x in data:
        crc^=x
        for _ in range(8):
            crc=(crc>>1)^(0xA001 if crc&1 else 0)
    return crc

def reverse_bits(value,n):
    result=0
    for _ in range(n):
        result=(result<<1)|(value&1)
        value>>=1
    return result

class Reader:
    def __init__(self,data,offset=18):
        self.d=data
        self.pos=offset
        self.buffer=0
        self.count=0
    def peek(self,n):
        i=self.pos+n
        return self.d[i] if 0<=i<len(self.d) else 0
    def byte(self):
        # Bounded zero-padded RNC lookahead beyond the final packed token.
        # Length and unpacked CRC are independently verified after recovery.
        if self.pos>len(self.d)+8:
            raise EOFError('excessive RNC lookahead')
        b=self.peek(0)
        self.pos+=1
        return b
    def bits(self,n):
        result=0
        for j in range(n):
            if not self.count:
                b1=self.byte()
                b2=self.byte()
                self.buffer=(self.peek(1)<<24)|(self.peek(0)<<16)|(b2<<8)|b1
                self.count=16
            result|=(self.buffer&1)<<j
            self.buffer>>=1
            self.count-=1
        return result
    def reload(self):
        self.buffer=((((self.peek(2)<<16)|(self.peek(1)<<8)|self.peek(0))<<self.count)|
                     (self.buffer&((1<<self.count)-1)))

def make_table(r):
    n=min(r.bits(5),16)
    if not n:
        return []
    depths=[r.bits(4) for _ in range(n)]
    codes=[0]*n
    val=0
    div=0x80000000
    for count in range(1,17):
        for i,depth in enumerate(depths):
            if depth==count:
                codes[i]=reverse_bits(val//div,count)
                val+=div
        div>>=1
    return list(zip(depths,codes))

def table_value(r,t):
    for i,(depth,code) in enumerate(t):
        if depth and (r.buffer & ((1<<depth)-1))==code:
            r.bits(depth)
            return i if i<2 else (r.bits(i-1)|(1<<(i-1)))
    raise ValueError('invalid Huffman data at offset '+str(r.pos))

def unpack(data):
    if data[:4]!=b'RNC\x01':
        raise ValueError('not RNC1')
    size,packed,plain_crc,packed_crc=struct.unpack_from('>IIHH',data,4)
    if packed>len(data)-18:
        raise ValueError('truncated packed stream')
    if crc16(data[18:18+packed])!=packed_crc:
        raise ValueError('packed CRC mismatch')
    r=Reader(data[:18+packed])
    if r.bits(1):
        raise ValueError('locked RNC')
    if r.bits(1):
        raise ValueError('encrypted RNC')
    out=bytearray()
    while len(out)<size:
        raw=make_table(r)
        lengths=make_table(r)
        positions=make_table(r)
        chunks=r.bits(16)
        if chunks==0:
            raise ValueError('empty subchunk')
        for j in range(chunks):
            count=table_value(r,raw)
            for _ in range(count):
                out.append(r.byte())
            if count:
                r.reload()
            if j<chunks-1:
                offset=table_value(r,lengths)+1
                length=table_value(r,positions)+2
                if offset>len(out):
                    raise ValueError('invalid backreference')
                for _ in range(length):
                    out.append(out[-offset])
            if len(out)>size:
                raise ValueError('decompressed size overflow')
    if len(out)!=size:
        raise ValueError('decompressed size mismatch')
    if crc16(out)!=plain_crc:
        raise ValueError('original-source CRC mismatch')
    return bytes(out)

def scan(disk,output):
    data=Path(disk).read_bytes()
    rows=[]
    start=0
    while True:
        offset=data.find(b'RNC\x01',start)
        if offset<0:
            break
        start=offset+4
        if offset+18>len(data):
            continue
        unpacked,packed,plain_crc,packed_crc=struct.unpack_from('>IIHH',data,offset+4)
        if not (32<=unpacked<=4_000_000 and 16<=packed<=len(data)-offset-18):
            continue
        chunk=data[offset:offset+18+packed]
        row=dict(disk=Path(disk).name,offset=f'0x{offset:x}',
                 uncompressed_bytes=unpacked,compressed_bytes=packed,
                 unpacked_crc=f'{plain_crc:04x}',packed_crc=f'{packed_crc:04x}')
        try:
            recovered=unpack(chunk)
            row['status']='CRC_OK'
            row['decoded_sha256']=hashlib.sha256(recovered).hexdigest()
            (output/f'{Path(disk).name}_offset_{offset:06x}.bin').write_bytes(recovered)
        except Exception as exc:
            row['status']=str(exc)
            row['decoded_sha256']=''
        rows.append(row)
    return rows

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('disk',nargs='+')
    parser.add_argument('--output',default='decoded')
    parser.add_argument('--csv',default='rnc_inventory.csv')
    args=parser.parse_args()
    dest=Path(args.output)
    dest.mkdir(parents=True,exist_ok=True)
    rows=[]
    for disk in args.disk:
        rows.extend(scan(disk,dest))
    with open(args.csv,'w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=list(rows[0].keys()))
        writer.writeheader()
        writer.writerows(rows)
    print('RNC blocks',len(rows),'CRC_OK',sum(r['status']=='CRC_OK' for r in rows))
