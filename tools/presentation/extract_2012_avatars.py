#!/usr/bin/env python3
"""Rebuild independent 1991 presentation assets from privately supplied 2012 ZIPs.
The original 2012 artwork is never committed to GitHub.
"""
import argparse,hashlib,io,json,zipfile
from pathlib import Path
from PIL import Image
LABELS = {
"Randy Savage":"R. SAVAGE","Jake the Snake":"J. ROBERTS","John Cena":"JOHN CENA",
"Randy Orton":"R. ORTON","Rey Mysterio":"MYSTERIO","Stone Cold":"STONE COLD",
"The Rock":"THE ROCK","Undertaker":"UNDERTAKER","Big_Bossman":"BOSS MAN",
"CM punk":"CM PUNK","Shawn_Michaels":"MICHAELS","Sheamus":"SHEAMUS",
"TripleH":"TRIPLE H","Alberto Del Rio":"DEL RIO","Sgt. Slaughter":"SLAUGHTER",
"The Miz":"THE MIZ","Yokozuna":"YOKOZUNA","Zack Ryder":"ZACK RYDER",
"Animal":"ANIMAL","BigShow":"BIG SHOW","Christian":"CHRISTIAN",
"Hawk":"HAWK","R-truth":"R-TRUTH","DanielBryan":"D. BRYAN",
"Eddie Guerrero":"GUERRERO","Edge":"EDGE","Mark Henry":"MARK HENRY",
"MrPerfect":"MR PERFECT","Cody Rhodes":"C. RHODES","Kane":"KANE",
"Million Dollar Man":"DIBIASE","RowdyRoddyPiper":"R. PIPER",
"Sin Cara":"SIN CARA","Bartista":"BATISTA","Dolph Ziggler":"ZIGGLER",
"DustyRhodes":"D. RHODES","KevinNash":"KEVIN NASH","Kofi Kingston":"KOFI",
}
PANEL=(17,17,34)
def convert(image):
    image=image.convert("RGBA")
    portrait=Image.new("RGBA",(76,76),PANEL+(255,))
    portrait.alpha_composite(image.resize((76,76),Image.Resampling.LANCZOS))
    q=portrait.convert("RGB").quantize(colors=14,method=Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE).convert("RGB")
    canvas=Image.new("RGB",(80,80),PANEL)
    q.putdata([tuple(min(255,max(0,((v+8)//17)*17)) for v in p) for p in q.get_flattened_data()])
    canvas.paste(q,(2,2))
    assert len(set(canvas.get_flattened_data()))<=15
    assert all(v%17==0 for p in canvas.get_flattened_data() for v in p)
    return canvas
def build(parts,manifest,out):
    entries=json.loads(Path(manifest).read_text())["actors"]
    if len(entries)!=38 or len({x["proposed_slot"] for x in entries})!=38: raise ValueError("38 distinct actors required")
    sources={}
    for zpath in parts:
        with zipfile.ZipFile(zpath) as archive:
            bad=archive.testzip()
            if bad:raise ValueError("ZIP CRC failure "+bad)
            for n in archive.namelist():
                if n.startswith("Payload/WrestleFest Premium.app/Sprites/Character/") and n.endswith("/avatar.png"):
                    key=n.split("/")[-2]
                    if key in sources:raise ValueError("duplicate original avatar "+key)
                    sources[key]=(n,archive.read(n))
    if len(sources)!=38:raise ValueError(f"expected 38 source avatars; got {len(sources)}")
    out=Path(out);out.mkdir(parents=True,exist_ok=True);rows=[]
    for actor in entries:
        key=actor["source_character"];slot=int(actor["proposed_slot"])
        member,original=sources[key]
        img=Image.open(io.BytesIO(original))
        if img.size!=(125,125):raise ValueError("unexpected original image size "+key)
        converted=convert(img)
        label=LABELS.get(key.split("_",1)[-1])
        if not label or len(label)>10:raise ValueError("unmapped selection label "+key)
        png=out/f"{slot:02d}.png";converted.save(png)
        (out/f"{slot:02d}.txt").write_text(label+"\n")
        rows.append(dict(slot=slot,source_character=key,original_sha256=hashlib.sha256(original).hexdigest(),
                         source_member=member,select_sha256=hashlib.sha256(png.read_bytes()).hexdigest(),
                         label=label,kind="provisional original 2012 avatar"))
    return rows
if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--parts",nargs="+",type=Path,required=True)
    p.add_argument("--manifest",type=Path,required=True)
    p.add_argument("--output",type=Path,required=True)
    p.add_argument("--report",type=Path,required=True)
    a=p.parse_args()
    rows=build(a.parts,a.manifest,a.output)
    a.report.write_text(json.dumps(dict(actors=rows,source_avatar_count=len(rows)),indent=2)+"\n")
    print("CP415_SOURCE_AVATARS_CONVERTED",len(rows))
