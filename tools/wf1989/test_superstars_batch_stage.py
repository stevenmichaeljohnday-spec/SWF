import json,tempfile
from pathlib import Path
from PIL import Image
from superstars_batch_stage import ROSTER,REQUIRED,audit,stage
def main():
    with tempfile.TemporaryDirectory() as t:
        root=Path(t);src=root/"input";src.mkdir()
        actors=[]
        for i,name in enumerate(ROSTER):
            d=src/f"actor{i}";d.mkdir()
            for fn in REQUIRED:
                path=d/fn
                if fn.endswith(".png"):Image.new("RGBA",(16,16),(i+5,40,50,255)).save(path)
                else:path.write_text(json.dumps({"reference":"synthetic_fixture"}))
            actors.append({"name":name,"native_slot":100+i,
                           "body_class":"giant" if name=="Andre the Giant" else "standard",
                           "assets":{fn:f"actor{i}/{fn}" for fn in REQUIRED},
                           "source_composition_verified":True,"palette_verified":True,
                           "native_geometry_verified":True})
        mp=root/"manifest.json";mp.write_text(json.dumps({"actors":actors}))
        assert audit(mp,src)["ready"]==8
        assert stage(mp,src,root/"staged")["ready"]==8
        assert (root/"staged"/"hud"/"107.png").is_file()
        assert (root/"staged"/"select"/"107.png").is_file()
        try:stage(mp,src,root/"staged");assert False
        except ValueError:pass
        actors[7]["body_class"]="standard";mp.write_text(json.dumps({"actors":actors}))
        try:audit(mp,src);assert False
        except ValueError:pass
        actors[7]["body_class"]="giant"
        actors[0]["native_geometry_verified"]=False;mp.write_text(json.dumps({"actors":actors}))
        assert audit(mp,src)["ready"]==7
        try:stage(mp,src,root/"failed");assert False
        except ValueError:pass
        assert not (root/"failed").exists()
        actors[0]["native_geometry_verified"]=True
        actors[0]["assets"]["avatar.png"]="../../etc/passwd";mp.write_text(json.dumps({"actors":actors}))
        try:audit(mp,src);assert False
        except ValueError:pass
        actors[0]["assets"]["avatar.png"]="actor0/avatar.png"
        actors[1]["native_slot"]=actors[0]["native_slot"];mp.write_text(json.dumps({"actors":actors}))
        try:audit(mp,src);assert False
        except ValueError:pass
        print("CP422_SUPERSTARS_BULK_AVATAR_HUD_FACTORY_PASS")
if __name__=="__main__":main()
