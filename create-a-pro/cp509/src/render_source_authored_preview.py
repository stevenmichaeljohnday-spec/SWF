#!/usr/bin/env python3
"""Visual proof of independent SOURCE DEFAULT steps on CP508 approved artwork.
A sheet's two lanes are not confirmed performer/recipient or live-synchronised.
"""
import argparse,csv,json
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont

def main():
 ap=argparse.ArgumentParser();ap.add_argument('--index',required=True);ap.add_argument('--geometry',required=True);ap.add_argument('--sheets',required=True);ap.add_argument('--output',required=True);a=ap.parse_args()
 with open(a.index,newline='') as f:r=list(csv.DictReader(f))
 geometry=json.loads(Path(a.geometry).read_text());idx={int(x['source_candidate']):x for x in geometry}
 samples=[1,4,10,56,79,340];ticks=(0,1,2,3,4,5)
 W=1580;lane_w=120;cell_w=228;row_h=295;H=74+len(samples)*row_h
 im=Image.new('RGB',(W,H),(22,29,40));d=ImageDraw.Draw(im)
 d.text((24,16),'RETROMANIA / CP509 ORIGINAL SOURCE-AUTHORED DEFAULT RATES',fill='white')
 d.text((24,42),'25 approved physiques retained • 60 engine ticks/sec • samples NOT certified live playback or synchronized moves',fill=(193,201,212))
 for n,candidate in enumerate(samples):
  meta=idx[candidate];y0=74+n*row_h;source=Image.open(Path(a.sheets)/meta['file']).convert('RGBA')
  cliprows=[r[2*candidate],r[2*candidate+1]]
  d.line((15,y0,W-15,y0),fill=(64,74,89),width=2)
  d.text((20,y0+9),f"{meta['actor_group']} / {meta['source_stem']} (source names only)",fill=(238,240,245))
  for lane,row in enumerate(cliprows):
   yy=y0+36+lane*124
   d.text((20,yy),f"lane {lane}: {row['original_sprite_name'][:31]}",fill=(195,209,228))
   d.text((20,yy+20),f"{row['original_source_speed']} {row['speed_mode']}",fill=(171,183,198))
   rate=float(row['authored_default_frames_per_game_tick']);frame_count=int(row['source_frames'])
   frame_layout={int(f['ordinal']):f for f in meta['frames'] if int(f['lane'])==lane}
   for j,tick in enumerate(ticks):
    x=470+j*176
    ordinal=int(tick*rate+1e-10)
    if ordinal>=frame_count:
     d.rectangle((x,yy,x+160,yy+109),outline=(103,74,78),width=1)
     d.text((x+8,yy+35),'OUT OF',fill=(240,167,160));d.text((x+8,yy+53),'SOURCE',fill=(240,167,160))
     d.text((x+8,yy+79),f'tick {tick}',fill=(160,173,192))
     continue
    f=frame_layout[ordinal];tile=source.crop((f['x'],f['y'],f['x']+224,f['y']+224))
    bbox=tile.getchannel('A').getbbox()
    if bbox:
     crop=tile.crop(bbox);crop.thumbnail((156,100),Image.Resampling.NEAREST)
     im.paste(crop,(x+(160-crop.width)//2,yy+(105-crop.height)),mask=crop.getchannel('A'))
    d.text((x+7,yy+108),f't={tick:02d}  frame={ordinal}',fill=(225,225,225))
 Path(a.output).parent.mkdir(parents=True,exist_ok=True);im.save(a.output)
 print('SWF509_SOURCE_RATE_VISUAL_PASS',len(samples),'sample pairs',a.output)
if __name__=='__main__':main()
