#!/usr/bin/env python3
"""Synthetic tests, with no commercial artwork in the GitHub repository."""
import io,json,tempfile,zipfile
from pathlib import Path
from PIL import Image
from extract_2012_avatars import convert,build,LABELS
def run():
    img=Image.new("RGBA",(125,125),(255,0,0,255))
    for x in range(30,90):
        for y in range(20,100):img.putpixel((x,y),(0,0,255,x%255))
    native=convert(img)
    assert native.size==(80,80) and native.getpixel((0,0))==(17,17,34)
    assert len(set(native.get_flattened_data()))<=15
    with tempfile.TemporaryDirectory() as temp:
        root=Path(temp);parts=[root/f"p{i}.zip" for i in range(3)]
        actors=[{"source_character":"00_"+key,"proposed_slot":12+i} for i,key in enumerate(LABELS)]
        for i,part in enumerate(parts):
            with zipfile.ZipFile(part,"w") as z:
                for j in range(i,len(actors),3):
                    b=io.BytesIO()
                    Image.new("RGB",(125,125),(j*5%256,70,100)).save(b,format="PNG")
                    z.writestr("Payload/WrestleFest Premium.app/Sprites/Character/"+actors[j]["source_character"]+"/avatar.png",b.getvalue())
        manifest=root/"manifest.json";manifest.write_text(json.dumps({"actors":actors}))
        out=root/"select";rows=build(parts,manifest,out)
        assert len(rows)==38
        assert len(list(out.glob("*.png")))==38 and len(list(out.glob("*.txt")))==38
        for x in rows:
            slot=x["slot"]
            assert (out/f"{slot:02}.txt").read_text().strip()==x["label"]
            assert len(set(Image.open(out/f"{slot:02}.png").get_flattened_data()))<=15
    print("CP415_SYNTHETIC_AVATAR_PASS 38/38")
if __name__=="__main__":run()
