#!/usr/bin/env python3
"""CP453 deterministic private extraction of Basic Fun WWE Ultra Superstars ROM.
For user-supplied firmware only. SHA-locked, read-only filesystem and ZIP audit.
Does NOT run firmware or modify the Golden Master / CP380 / Royal Rumble.
"""
from __future__ import annotations
import argparse,hashlib,io,json,struct,tempfile,zipfile
from pathlib import Path
from squashfs_readonly import SquashFS
EXPECTED_ZIP='40c6575dfb679966a98fb7d93e86393a5c937d61c9806c7ccf385fda5e28c808'
EXPECTED_ROM='93992683cb73293f3d487fe71ef8f2b3db9dc39c4a730688ebe5d302e89960f6'
EXPECTED_ELF='94a1ae7db7918b44bb76f87a9c33d6307f43ce49eab39568f3805043548644b2'
def digest(b):return hashlib.sha256(b).hexdigest()
def recover(firmware_zip,destination):
 firmware_zip=Path(firmware_zip);destination=Path(destination)
 if destination.exists():raise ValueError('output destination already exists')
 if digest(firmware_zip.read_bytes())!=EXPECTED_ZIP:raise ValueError('not the approved Basic Fun firmware SHA256')
 with zipfile.ZipFile(firmware_zip) as z:
  if z.testzip() is not None:raise ValueError('outer firmware archive CRC invalid')
  entries=[x for x in z.namelist() if x.endswith('.img')]
  if len(entries)!=1:raise ValueError('ambiguous firmware disk image')
  image=z.read(entries[0])
 sig=b'hsqs';off=image.find(sig)
 if off<0 or image.find(sig,off+1)>=0:raise ValueError('missing or ambiguous SquashFS')
 if off+96>len(image):raise ValueError('truncated SquashFS')
 size=struct.unpack_from('<Q',image,off+40)[0]
 if size<96 or off+size>len(image):raise ValueError('invalid SquashFS length')
 with tempfile.TemporaryDirectory(prefix='swf_cp453_') as temp:
  rootfs=Path(temp)/'read_only.squashfs';rootfs.write_bytes(image[off:off+size])
  fs=SquashFS(rootfs);files={x['path']:x for x in fs.walk()}
  rom=fs.file_data(files['/wwe17/games/wwfsstaru7.zip'],max_bytes=8_000_000)
  elf=fs.file_data(files['/wwe17/wwe17'],max_bytes=50_000_000)
 if digest(rom)!=EXPECTED_ROM or digest(elf)!=EXPECTED_ELF:
  raise ValueError('extracted game components fail original-source verification')
 with zipfile.ZipFile(io.BytesIO(rom)) as z:
  if z.testzip() is not None or len(z.namelist())!=14:raise ValueError('invalid recovered Superstars ROM')
 destination.mkdir(parents=True)
 (destination/'wwfsstaru7.zip').write_bytes(rom)
 (destination/'wwe17').write_bytes(elf)
 result={'firmware_sha256':EXPECTED_ZIP,'squashfs_offset':off,'squashfs_bytes':size,
         'rootfs_inodes':len(files),'wwfsstaru7_sha256':digest(rom),'arm_elf_sha256':digest(elf),
         'no_original_source_mutations':True}
 (destination/'RECOVERY_AUDIT.json').write_text(json.dumps(result,indent=2))
 return result
if __name__=='__main__':
 ap=argparse.ArgumentParser();ap.add_argument('--firmware-zip',required=True);ap.add_argument('--out',required=True)
 a=ap.parse_args();print(json.dumps(recover(a.firmware_zip,a.out),indent=2))
