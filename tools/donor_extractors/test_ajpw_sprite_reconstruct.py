#!/usr/bin/env python3
"""Synthetic art tests; NEVER certify source wrestler identities."""
import json, subprocess, sys, tempfile
from pathlib import Path
from PIL import Image
from ajpw_sprite_reconstruct import load,composite,render_obj,expand5
assert [expand5(x) for x in (0, 10, 18, 25, 31)] == [0, 82, 148, 206, 255], 'SNES 5-bit colour bit replication'
def solid(vram,a,value):
    for row in range(8):
        for bit,off in enumerate((row*2,row*2+1,16+row*2,17+row*2)):
            vram[a+off]=255 if (value>>bit)&1 else 0
with tempfile.TemporaryDirectory() as temp:
    root=Path(temp);oam=bytearray(544);vram=bytearray(65536);cgram=bytearray(512)
    for i in range(128):oam[4*i+1]=240
    oam[0:4]=bytes((10,30,0,0x60));oam[4:8]=bytes((25,30,0,0x62))
    solid(vram,0xA000,1);solid(vram,0xB000,2)
    cgram[2*(128+1):2*(128+1)+2]=bytes((31,0))
    cgram[2*(128+2):2*(128+2)+2]=bytes((224,3))
    cgram[2*(144+1):2*(144+1)+2]=bytes((0,124))
    data={"oam":oam,"vram":vram,"cgram":cgram}
    img,es=composite(data,0xA000,0,4096)
    assert len(es)==2 and img.getpixel((10,30))==(255,0,0,255)
    assert img.getpixel((25,30))==(0,0,255,255)
    assert img.getpixel((0,0))[3]==0
    for k in (0,1,16,17):vram[0xA000+k]=0
    vram[0xA000]=240
    art=render_obj(es[0],vram,cgram,0xA000,4096)
    assert art.getpixel((0,0))[3]==0 and art.getpixel((7,0))[3]==255
    alternate=dict(es[0]);alternate["attr"]=0x61
    assert render_obj(alternate,vram,cgram,0xA000,4096).getpixel((0,0))==(0,255,0,255)
    for key,raw in data.items():(root/f"{key}_100.bin").write_bytes(raw)
    for key,size in (("oam",544),("vram",65536),("cgram",512)):
        (root/f"{key}_100.bin").write_bytes(bytes(size-1))
        try:load(root,100);raise AssertionError("truncation accepted")
        except ValueError:pass
        (root/f"{key}_100.bin").write_bytes(data[key])
    script=Path(__file__).with_name("ajpw_sprite_reconstruct.py")
    p=subprocess.run([sys.executable,str(script),str(root),str(root/"out"),"--frame","100","--obj-base","0xA000","--obj-size-mode","0","--name-select","4096"],capture_output=True,text=True)
    assert p.returncode==0,p.stderr
    assert json.loads(p.stdout)["groups"]==2
    manifest=json.loads((root/"out"/"manifest.json").read_text())
    assert all(x["identity_verified"]==False for x in manifest["candidates"])
    assert Image.open(root/"out"/"candidate_contact_sheet.png").size==(320,360)
    assert Image.open(root/"out"/"full_plane_RGBA.png").getpixel((17,30))[3]==255
print("PASS sprite-native decode, flip, name table, palette, OAM, PNG, contact sheet, manifest, strict dumps")
