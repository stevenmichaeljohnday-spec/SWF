#!/usr/bin/env python3
"""Verify 42 CHR/TAB assets against the original raw Sega CD Mode-1 track (2352 bytes/sector).
Usage: python rage_iso9660_verify.py "Track 1.bin" --original original --out iso_report.json
Read only; never modifies or copies original content.
"""
import argparse, hashlib, json
from pathlib import Path
class RawCD:
    def __init__(self,path):self.f=open(path,"rb")
    def read(self,lba,size):
        data=bytearray()
        while size:
            n=min(2048,size)
            self.f.seek(lba*2352)
            head=self.f.read(16)
            if head[:12] != b"\x00"+(b"\xff"*10)+b"\x00" or head[15]!=1:
                raise ValueError("Not a mode-1 raw 2352-byte sector")
            data.extend(self.f.read(n));size-=n;lba+=1
        return bytes(data)
    @staticmethod
    def record(buf):
        if len(buf)<34:raise ValueError("Short ISO9660 directory entry")
        return (int.from_bytes(buf[2:6],"little"),
                int.from_bytes(buf[10:14],"little"),
                buf[33:33+buf[32]].decode("ascii","replace"),buf[25])
    def files(self):
        pvd=self.read(16,2048)
        if pvd[:6]!=b"\x01CD001":raise ValueError("No ISO9660 primary volume")
        entries=[]
        def walk(record,prefix=""):
            lba,sz,_,_=self.record(record)
            b=self.read(lba,sz);at=0
            while at<len(b):
                n=b[at]
                if not n:
                    at=((at//2048)+1)*2048
                    continue
                row=b[at:at+n];at+=n
                sector,size,name,flag=self.record(row)
                if name in ("\x00","\x01"):continue
                item={"path":prefix+name,"sector":sector,
                      "size":size,"directory":bool(flag&2)}
                entries.append(item)
                if flag&2:walk(row,prefix+name+"/")
        walk(pvd[156:156+pvd[156]])
        return entries
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("disc",type=Path)
    p.add_argument("--original",type=Path,required=True)
    p.add_argument("--out",type=Path,required=True)
    a=p.parse_args()
    cd=RawCD(a.disc)
    listing=cd.files()
    matched=[];missing=[];mismatch=[]
    for f in listing:
        if not f["path"].endswith((".CHR;1",".TAB;1")):continue
        name=f["path"].split("/")[-1].removesuffix(";1")
        local=a.original/name
        if not local.is_file():
            missing.append(name);continue
        payload=cd.read(f["sector"],f["size"])
        if payload!=local.read_bytes():mismatch.append(name)
        else:matched.append({"file":name,"bytes":len(payload),
              "sha256":hashlib.sha256(payload).hexdigest()})
    a.out.write_text(json.dumps({"disc":a.disc.name,"listed":listing,
      "byte_exact":matched,"missing":missing,"mismatched":mismatch},indent=2)+"\n")
    print("Files listed:",len(listing),
          "CHR/TAB byte-exact:",len(matched),"missing:",len(missing),
          "mismatched:",len(mismatch))
    if len(matched)!=42 or missing or mismatch:raise SystemExit(1)
if __name__=="__main__":main()
