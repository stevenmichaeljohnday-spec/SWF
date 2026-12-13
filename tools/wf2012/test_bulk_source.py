import io,json,struct,tempfile,zipfile
from pathlib import Path
from PIL import Image
from bulk_donor_library import decode_sst,validate_tables,inspect_rom
from superstars_tiles import decode
import numpy as np

def test_all():
    # Decodes 2x2 source palette pixels and transparent indexes from synthetic SST.
    pal=[0]*128;pal[1]=0xffff;pal[2]=0xf00f
    raw=bytes.fromhex('0074737301006d4b')+struct.pack('<II',2,2)+struct.pack('<H',0x43)+b'\0\0'+struct.pack('<128H',*pal)+bytes([0,1,2,1])
    assert len(raw)==280
    im=decode_sst(raw)
    assert im.size==(2,2) and im.getpixel((1,0))==(255,255,255,255)
    alt=raw[:6]+bytes.fromhex('6800')+raw[8:]
    assert decode_sst(alt).tobytes()==im.tobytes()
    sprites={'0':{},'1':{}}
    anim=[{'id':0,'frame_sprite_ids':[0,1],'frame_count':2}]
    moves=[{'ID':1}]
    groups=[{'list_count':1,'attack_ids':[1],'energy_modifiers':[0],'motion_modifiers':[0],'score_weights':[5]}]
    assert validate_tables(sprites,anim,moves,groups)['frame_uses']==2
    try:
        validate_tables(sprites,anim,[{'ID':2}],groups)
        raise AssertionError('missing move accepted')
    except ValueError:pass
    reg=np.zeros(0x200000,dtype=np.uint8)
    assert decode(reg).shape==(16384,16,16)
    reg[0]|=1<<4
    tiles=decode(reg)
    assert tiles[0,0,0]==2,tiles[0,0,0]
    with tempfile.TemporaryDirectory() as tmp:
        rom=Path(tmp)/'rom.zip'
        with zipfile.ZipFile(rom,'w') as z:z.writestr('a.rom',b'a')
        assert inspect_rom(rom,Path(tmp)/'out')['rom_components']==1
    print('PASS synthetic SST variants, source tables, ROM metadata, 16x16 bitplanes')
if __name__=='__main__':test_all()
