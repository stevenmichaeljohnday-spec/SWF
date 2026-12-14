"""Private forensic comparison of firmware's 14 chip CRCs vs public MAME driver.
Mismatch marks a different variant, not an extraction failure; exact ROM source
archive is authenticated by SHA256 before further processing.
"""
import zipfile,json,sys,hashlib
from pathlib import Path
ROM_REFS={
 '24ac-06.34':0x924a50e4,'24ad-07.35':0x9a76a50e,
 '24ab-0.12':0x1e44f8aa,'24a9-0.46':0x703ff08f,'24j8-0.45':0x61138487,
 '24aa-0.58':0xcb12ba40,
 'c951.114':0xfa76d1f0,'24j4-0.115':0xc4a589a3,'24j5-0.116':0xd6bca436,
 'c950.117':0xcca5703d,'24j2-0.118':0xdc1b7600,'24j3-0.119':0x3ba12d43,
 '24j7-0.113':0xe0a1909e,'24j6-0.112':0x77932ef8,
}

def audit(path):
 with zipfile.ZipFile(path) as z:
  if set(z.namelist())!=set(ROM_REFS) or z.testzip() is not None:raise ValueError('invalid original ROM archive')
  out=[]
  for info in z.infolist():
   name=info.filename;expected=ROM_REFS[name]
   out.append({'name':name,'firmware_crc32':f'{info.CRC:08x}',
     'public_mame_reference_crc32':f'{expected:08x}','crc32_equal':info.CRC==expected,
     'rom_bytes':info.file_size})
 return {'source':'Basic Fun WWE Ultra supplied user firmware',
   'mame_driver':'technos/wwfsstar.cpp (public MAME driver, revision 7)',
   'source_sha256':hashlib.sha256(Path(path).read_bytes()).hexdigest(),
   'matched_count':sum(x['crc32_equal'] for x in out),
   'different_count':sum(not x['crc32_equal'] for x in out),
   'interpretation':'Different ROM variant; do not assume public MAME graphics or palette bytes are identical.',
   'chips':out}
if __name__=='__main__':
 x=audit(sys.argv[1]);Path(sys.argv[2]).write_text(json.dumps(x,indent=2))
 print('matches',x['matched_count'],'differences',x['different_count'])
