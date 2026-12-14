#!/usr/bin/env python3
"""CP436 lossless per-16x16 tile multi-palette source actor encoder.

The caller supplies the reviewed greedy colour-bank plan. The native PNG stores
indexes only. No image recreation, colour reduction, or guessed source frames.
"""
from PIL import Image
CANVAS=(256,320)
ORIGIN=(128,176)
TILE=16

def xbgr(rgb):
    r,g,b=rgb
    if any(type(c)!=int or c<0 or c>255 or c%17 for c in rgb):
        raise ValueError('invalid source 4-bit colour')
    return ((b//17)<<8)|((g//17)<<4)|(r//17)

def pose_tiles_multibank(crop,slot,base,plan):
    """Lossless source tiles: up to two 16-pen banks, one bank per 16x16 tile.

    No shared-PNG-palette quantisation. The sheet stores INDEX bytes only;
    palette.json and palette2.json carry the two distinct original palettes.
    Each native OWN record uses pal's high nibble as a palette-bank selector.
    """
    if not 1<=plan['required_banks_by_greedy_plan']<=2:
        raise ValueError('source requires unsupported third palette bank')
    groups=[set() for _ in range(plan['required_banks_by_greedy_plan'])]
    original=crop.load()
    for a in plan['original_tile_to_bank_plan']:
        x,y=a['tile_origin'];idx=a['bank_index']
        for dy in range(min(16,crop.height-y)):
            for dx in range(min(16,crop.width-x)):
                r,g,b,alpha=original[x+dx,y+dy]
                if alpha:groups[idx].add((r,g,b))
    ordered=[sorted(group) for group in groups]
    if any(not 1<=len(g)<=15 for g in ordered):
        raise ValueError('palette bank exceeds 15 colours')
    pens=[[0]+[xbgr(rgb) for rgb in group]+[0]*(15-len(group)) for group in ordered]
    lookup=[{rgb:i+1 for i,rgb in enumerate(group)} for group in ordered]
    positions={tuple(a['tile_origin']):a['bank_index'] for a in plan['original_tile_to_bank_plan']}
    ox=ORIGIN[0]-crop.width//2; oy=ORIGIN[1]-crop.height+3
    first=0x10000+(slot-12)*0x6000
    tiles=[];records=[]
    for y in range(0,crop.height,TILE):
        for x in range(0,crop.width,TILE):
            if (x,y) not in positions:continue
            bank=positions[x,y]
            indices=[0]*256
            for py in range(min(TILE,crop.height-y)):
                for px in range(min(TILE,crop.width-x)):
                    r,g,b,alpha=original[x+px,y+py]
                    if alpha:indices[py*TILE+px]=lookup[bank][(r,g,b)]
            index=len(tiles)
            if index>=4096:raise ValueError('native tile limit exceeded')
            tiles.append(indices)
            records.append({'tile':first+index,'x':ox+x-ORIGIN[0],
                            'y':ORIGIN[1]-(oy+y),'flipx':0,'flipy':0,
                            'chain':0,'pal':base|(bank<<4)})
    sheet=Image.new('P',(256,((len(tiles)+15)//16)*16),0)
    # Native packer reads PNG INDEX bytes; true native colours come solely
    # from the explicit per-tile bank in the two 16-pen palette sections.
    pal=[]
    for w in pens[0]:pal.extend(((w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17))
    sheet.putpalette(pal+[0]*(768-len(pal)))
    for i,t in enumerate(tiles):
        patch=Image.new('P',(16,16),0);patch.putdata(t)
        sheet.paste(patch,((i%16)*16,(i//16)*16))
    atlas=list(sheet.getdata());out=Image.new('RGBA',CANVAS,(0,0,0,0));dst=out.load()
    for r in records:
        tid=r['tile']-first;sx=(tid%16)*16;sy=(tid//16)*16
        x0=ORIGIN[0]+r['x'];y0=ORIGIN[1]-r['y']
        bank=r['pal']>>4
        for yy in range(16):
            for xx in range(16):
                k=atlas[(sy+yy)*sheet.width+sx+xx]
                if k:
                    w=pens[bank][k]
                    dst[x0+xx,y0+yy]=((w&15)*17,((w>>4)&15)*17,((w>>8)&15)*17,255)
    expected=Image.new('RGBA',CANVAS,(0,0,0,0));expected.paste(crop,(ox,oy))
    if expected.tobytes()!=out.tobytes():
        raise ValueError('multibank native tiles change original 1989 pixels')
    return sheet,pens,records
