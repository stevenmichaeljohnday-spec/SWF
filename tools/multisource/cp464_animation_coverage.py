#!/usr/bin/env python3
"""Independent CP464 coverage audit of real five-part 2012 SML source.
No original image is modified or bundled. No source frame timing is assumed.
"""
import argparse,hashlib,json,re,zipfile
from pathlib import Path
from cp464_real_2012_roster import META_FILES

def array(source, tag):
    match=re.search(r'<ARRAY\|'+re.escape(tag)+r'>\s+(\d+)',source)
    if not match:raise ValueError('no '+tag)
    count=int(match.group(1));result=[];cur=None
    for ln in source[match.end():].splitlines():
        x=ln.strip()
        if x=='<ARRAYEND|'+tag+'>':break
        if x=='{':
            if cur is not None:raise ValueError('bad nesting')
            cur={}
        elif x=='}':
            if cur is None:raise ValueError('missing start')
            result.append(cur);cur=None
        elif x.startswith('<') and cur is not None:
            m=re.match(r'<([^|>]+)\|([^>]+)>\s*(.*)',x)
            if not m:raise ValueError('bad field')
            k=m.group(2)
            if k in cur:raise ValueError('duplicate field')
            cur[k]=m.group(3).strip('"')
    if len(result)!=count:raise ValueError('wrong count')
    return result

def analyze(part1, roster):
    with zipfile.ZipFile(part1) as z:
        a=next(n for n in z.namelist() if n.endswith('/Data/AnimationTable/WrestlerAT.sml'))
        anims=array(z.read(a).decode('utf-8-sig'),'SAnimInfo')
        if len(anims)!=269:raise ValueError('source original animation count changed')
        source_sml={}
        for n in z.namelist():
            m=re.search(r'/Data/Wrestler/([^/]+)/wrestlerData\.sml$',n)
            if m:source_sml[m.group(1)]=z.read(n).decode('utf-8-sig')
    source_ids=[]
    for a in anims:
        count=int(a['FrameCount'])
        ids=[int(v) for v in a['FrameArray'].split()]
        if count>len(ids):raise ValueError('animation declared frame count exceeds source array length: '+a['AnimName'])
        source_ids.append(ids[:count])
    frame_total=sum(len(v) for v in source_ids)
    report=[]
    for package in roster['packages']:
        name=package['source_character']
        data=array(source_sml[name],'Sprite')
        if len(data)!=1093:raise ValueError('source sprite alias count mismatch: '+name)
        ids={int(x['id']):x['name'] for x in data}
        if len(ids)!=1093:raise ValueError('duplicate source sprite id '+name)
        total=0;missing=0;complete=0;partial=0;never=0
        for anim in source_ids:
            n=sum(ids.get(s,'').lower() not in ('none_sprite.sst','') for s in anim)
            total+=n; missing+=len(anim)-n
            if n==len(anim):complete+=1
            elif n==0:never+=1
            else:partial+=1
        report.append({'source_character':name,'canonical_candidate_key':package['canonical_candidate_key'],
          'reconciliation_class':package['reconciliation_class'],
          'original_animation_definitions':269,'covered_source_sample_positions':total,
          'placeholder_source_sample_positions':missing,
          'complete_source_animations':complete,'partially_covered_animations':partial,
          'empty_animations':never,'native_move_bindings':0,'source_runtime_frame_timing_certified':False})
    aggregate={
      'source_animation_definitions':269,'original_frame_positions_per_actor':frame_total,
      'source_packages':len(report),'total_frame_positions':frame_total*len(report),
      'non_placeholder_positions':sum(x['covered_source_sample_positions'] for x in report),
      'placeholder_positions':sum(x['placeholder_source_sample_positions'] for x in report),
      'fully_covered_wrestler_animation_pairs':sum(x['complete_source_animations'] for x in report),
      'partial_wrestler_animation_pairs':sum(x['partially_covered_animations'] for x in report),
      'empty_wrestler_animation_pairs':sum(x['empty_animations'] for x in report),
      'inherited_eight':{'actors':8,'complete_source_animations':sum(x['complete_source_animations'] for x in report if x['reconciliation_class']=='inherit_existing'),
       'non_placeholder_positions':sum(x['covered_source_sample_positions'] for x in report if x['reconciliation_class']=='inherit_existing')},
      'new_thirty':{'actors':30,'complete_source_animations':sum(x['complete_source_animations'] for x in report if x['reconciliation_class']=='new_identity_candidate'),
       'non_placeholder_positions':sum(x['covered_source_sample_positions'] for x in report if x['reconciliation_class']=='new_identity_candidate')}
    }
    if (aggregate['total_frame_positions']!=101422 or aggregate['non_placeholder_positions']!=60667 or aggregate['placeholder_positions']!=40755 or aggregate['fully_covered_wrestler_animation_pairs']!=6607):
        raise ValueError('original CP443 SML animation coverage baseline changed; review required: '+repr(aggregate))
    return {'schema':'swf_cp464_original_2012_animation_coverage_v1','aggregate':aggregate,'per_actor':report,
       'actual_source_art_linked_to_gameplay':False,'source_frame_timing_recovered':False}

def main():
    p=argparse.ArgumentParser();p.add_argument('--part01',type=Path,required=True);p.add_argument('--roster',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    x=p.parse_args()
    if x.out.exists():raise SystemExit('refusing overwrite')
    report=analyze(x.part01,json.loads(x.roster.read_text()))
    x.out.write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report['aggregate'],indent=2))
if __name__=='__main__':main()
