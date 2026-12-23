#!/usr/bin/env python3
"""CP502: source-name *candidate* relationships only. Does not infer combat timing."""
import argparse
import collections
import csv
import hashlib
import json
from pathlib import Path

SUFFIXES = ('Foreground','Fore','FG')

def csvrows(path):
    with open(path, newline='', encoding='utf-8') as fp:
        return list(csv.DictReader(fp))

def write_csv(path, headers, rows):
    with open(path, 'w', newline='', encoding='utf-8') as fp:
        wr=csv.DictWriter(fp, fieldnames=headers)
        wr.writeheader()
        wr.writerows(rows)

def recover(input_dir, outdir):
    input_dir=Path(input_dir);outdir=Path(outdir);outdir.mkdir(parents=True,exist_ok=True)
    sequence_path=input_dir/'retro_move_factory_source_sequences.csv'
    original=csvrows(sequence_path)
    assert len(original)==15944, 'Donor version mismatch: inspect before updating expected count'
    grouped=collections.defaultdict(dict)
    seen_ids=set()
    for r in original:
        sid=int(r['source_sprite_id'])
        assert 0<=sid<18893 and sid not in seen_ids
        seen_ids.add(sid)
        key=r['source_sprite_name'];group=r['original_actor_group']
        assert key not in grouped[group]
        grouped[group][key]=r
    matches=[]
    for actor_group in sorted(grouped):
        names=grouped[actor_group]
        for name in sorted(names):
            if name.endswith(SUFFIXES):continue
            sr=names[name]
            # A candidate must have an EXACT same-actor source name after replacing
            # one internal In segment with either nothing or Perform.
            possible=[]
            for pos in range(4,len(name)-3):
                if name[pos:pos+2]!='In':continue
                move=name[pos+2:]
                if not move or not move[0].isupper():continue
                for template,kind in ((name[:pos]+move,'in_to_plain'),(name[:pos]+'Perform'+move,'in_to_perform')):
                    if template in names and not template.endswith(SUFFIXES):
                        possible.append((template,kind,move))
            # Do not silently promote a multiple-match candidate.
            for other,kind,move in sorted(set(possible)):
                counterpart=names[other]
                matches.append({'actor_group':actor_group,'move_stem':move,
                    'recipient_name_candidate':name,'recipient_sprite_id':sr['source_sprite_id'],
                    'recipient_frames':sr['source_frames'],
                    'performer_name_candidate':other,'performer_sprite_id':counterpart['source_sprite_id'],
                    'performer_frames':counterpart['source_frames'],'name_rule':kind,
                    'frame_counts_equal':str(sr['source_frames']==counterpart['source_frames']).lower(),
                    'role_confirmed_from_animation': 'false',
                    'frame_timing_synchronised':'false',
                    'cross_wrestler_pair_confirmed':'false'})
    matches.sort(key=lambda r:(r['actor_group'],r['move_stem'],int(r['recipient_sprite_id'])))
    for i,r in enumerate(matches):r['candidate_index']=str(i)
    assert len({(r['actor_group'],r['recipient_sprite_id']) for r in matches})==len(matches)
    fields=['candidate_index','actor_group','move_stem','recipient_name_candidate','recipient_sprite_id',
      'recipient_frames','performer_name_candidate','performer_sprite_id','performer_frames',
      'name_rule','frame_counts_equal','role_confirmed_from_animation',
      'frame_timing_synchronised','cross_wrestler_pair_confirmed']
    write_csv(outdir/'role_counterpart_candidates.csv',fields,matches)
    bystem=collections.defaultdict(list)
    for r in matches:bystem[r['move_stem']].append(r)
    stems=[]
    for stem,rr in sorted(bystem.items()):
        actors=sorted({r['actor_group'] for r in rr})
        stems.append({'move_stem':stem,'actor_groups_with_name_candidate':len(actors),
             'actor_group_ids':'|'.join(actors),'candidate_count':len(rr),
             'frame_counts_equal_count':sum(r['frame_counts_equal']=='true' for r in rr),
             'cross_actor_sync_verified':'false'})
    write_csv(outdir/'move_stem_coverage.csv',list(stems[0]),stems)
    # Resolve CP501 orphan overlay categories without fabricating missing bases.
    orphan_path=Path(input_dir)/'overlay_without_exact_base.csv'
    orphan_rows=csvrows(orphan_path)
    normalized_by_group={g:collections.defaultdict(list) for g in grouped}
    normalized_global=collections.defaultdict(list)
    for gr,entries in grouped.items():
        for name,r in entries.items():
            normalized_by_group[gr][name.casefold()].append(r)
            normalized_global[name.casefold()].append((gr,r))
    unmatched=[]
    for orphan in orphan_rows:
        gr=orphan['actor_group'];expected=orphan['proposed_base_name']
        same=normalized_by_group[gr].get(expected.casefold(),[])
        globalhits=normalized_global.get(expected.casefold(),[])
        if same:status='casefold_same_group_name_candidate'
        elif globalhits:status='casefold_other_group_name_only'
        else:status='absent_exact_or_casefold_base'
        unmatched.append({**orphan,'resolution_status':status,
            'candidate_same_group_base_sprite_ids':'|'.join(x['source_sprite_id'] for x in same),
            'global_actor_group_matches':'|'.join(sorted(set(g for g,_ in globalhits))),
            'artwork_role_verified':'false'})
    write_csv(outdir/'overlay_orphan_audit.csv',list(unmatched[0]),unmatched)
    # Machine-checked minimal schema excludes names to avoid CSV quoting differences.
    machine=outdir/'role_counterparts_native.tsv'
    with machine.open('w',encoding='utf-8') as fp:
        for r in matches:
            fp.write('\t'.join([r['candidate_index'],r['recipient_sprite_id'],r['performer_sprite_id'],
                r['recipient_frames'],r['performer_frames'],
                '1' if r['name_rule']=='in_to_perform' else '0',
                '1' if r['frame_counts_equal']=='true' else '0'])+'\n')
    orphan_counts=dict(collections.Counter(r['resolution_status'] for r in unmatched))
    report={'status':'source_name_candidates_unverified',
        'source_sha256':hashlib.sha256(sequence_path.read_bytes()).hexdigest(),
        'source_sequences':len(original),'actor_groups':len(grouped),
        'role_name_candidate_pairs':len(matches),
        'distinct_move_name_stems':len(stems),
        'in_to_plain':sum(r['name_rule']=='in_to_plain' for r in matches),
        'in_to_perform':sum(r['name_rule']=='in_to_perform' for r in matches),
        'equal_frame_count_candidates':sum(r['frame_counts_equal']=='true' for r in matches),
        'non_equal_frame_count_candidates':sum(r['frame_counts_equal']=='false' for r in matches),
        'cp501_orphans':len(unmatched),'orphan_classification':orphan_counts,
        'role_confirmation':False,'effective_timing_verified':False,'cross_wrestler_sync_verified':False}
    (outdir/'recovery_report.json').write_text(json.dumps(report,indent=2,sort_keys=True)+'\n')
    print(json.dumps(report,sort_keys=True))
    return report

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('input_dir',type=Path)
    ap.add_argument('output_dir',type=Path)
    a=ap.parse_args();recover(a.input_dir,a.output_dir)
