#!/usr/bin/env python3
"""Audit embedded WWF Superstars ROM members in user-supplied Basic Fun firmware.
Does not fetch game data; does not commit commercial ROM data. Outputs hashes.
"""
import argparse,hashlib,json,struct,zipfile,zlib
from pathlib import Path
ROM_NAMES=('24ad-07.35','24j2-0.118','24j3-0.119','24j4-0.115',
           '24j5-0.116','24j6-0.112','24j7-0.113','24j8-0.45',
           'c950.117','c951.114','24a9-0.46','24aa-0.58','24ab-0.12','24ac-06.34')
SPRITES=('c951.114','24j4-0.115','24j5-0.116',
         'c950.117','24j2-0.118','24j3-0.119')
def read_payload(img,name):
    pos=img.find(name.encode('ascii'))
    if pos<30 or img[pos-30:pos-26]!=b'PK\x03\x04':
        raise ValueError('embedded ZIP header missing for '+name)
    offset=pos-30
    _,flag,method,_,_,crc,packed,size,nlen,extra=struct.unpack_from('<HHHHHIIIHH',img,offset+4)
    if method!=8 or flag!=0 or nlen!=len(name) or packed==0 or packed>4_000_000 or size>4_000_000:
        raise ValueError('unsupported or unsafe deflate member '+name)
    if img[offset+30:offset+30+nlen]!=name.encode('ascii'):
        raise ValueError('name/header mismatch '+name)
    begin=offset+30+nlen+extra
    payload=zlib.decompress(img[begin:begin+packed],-15)
    if len(payload)!=size or zlib.crc32(payload)!=crc:
        raise ValueError('decompressed size/CRC mismatch '+name)
    return payload, {'name':name,'embedded_offset':offset,'size':size,
                     'crc32':f'{crc:08x}','sha256':hashlib.sha256(payload).hexdigest(),
                     'status':'verified'}
def probe(firmware, private_sprite_zip=None):
    with zipfile.ZipFile(firmware) as outer:
        images=[n for n in outer.namelist() if n.lower().endswith('.img')]
        if len(images)!=1:raise ValueError('expected exactly one firmware IMG')
        img=outer.read(images[0])
    results=[];recovered={}
    for name in ROM_NAMES:
        try:
            raw,row=read_payload(img,name)
            recovered[name]=raw
        except (zlib.error,ValueError,struct.error) as e:
            row={'name':name,'status':'unverified','failure':str(e)}
        results.append(row)
    missing=[name for name in SPRITES if name not in recovered]
    if private_sprite_zip is not None:
        if missing:raise ValueError('sprite ROM incomplete: '+','.join(missing))
        with zipfile.ZipFile(private_sprite_zip,'w',zipfile.ZIP_DEFLATED) as z:
            for name in SPRITES:z.writestr(name,recovered[name])
    region=b''.join(recovered[x] for x in SPRITES) if not missing else b''
    return {'kind':'WWF_Superstars_1989_embedded_rom_probe',
            'source_firmware_sha256':hashlib.sha256(firmware.read_bytes()).hexdigest(),
            'rom_headers_found':len(ROM_NAMES),'verified':len(recovered),
            'verified_sprite_components':6-len(missing),
            'sprite_region_sha256':hashlib.sha256(region).hexdigest() if region else None,
            'raw_16x16_sprite_tiles':16384 if len(region)==0x200000 else None,
            'character_composition_and_native_art_ready':False,
            'members':results}
def main():
    p=argparse.ArgumentParser();p.add_argument('--firmware',required=True,type=Path)
    p.add_argument('--report',required=True,type=Path)
    p.add_argument('--private-sprite-zip',type=Path)
    a=p.parse_args();result=probe(a.firmware,a.private_sprite_zip)
    a.report.parent.mkdir(parents=True,exist_ok=True)
    a.report.write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({k:v for k,v in result.items() if k!='members'},indent=2))
if __name__=='__main__':main()
