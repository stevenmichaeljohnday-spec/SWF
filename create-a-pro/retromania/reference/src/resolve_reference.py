#!/usr/bin/env python3
"""Wrestler Factory RetroMania *reference-asset* resolver.
No gameplay modes, no matched wrestlers, no imagined timing.
"""
import json
from pathlib import Path, PurePosixPath

class RetroReferenceLibrary:
    def __init__(self, reference_root):
        self.root=Path(reference_root)
        source=self.root/'Metadata'/'retro_wrestler_factory_import_index.json'
        if not source.is_file(): raise FileNotFoundError(source)
        payload=json.loads(source.read_text(encoding='utf8'))
        if payload.get('reference_only') is not True:raise ValueError('donor library must be reference-only')
        if payload.get('actor_groups')!=25 or payload.get('source_candidates')!=846 or payload.get('source_lanes')!=1692:
            raise ValueError('source manifest coverage mismatch')
        self._clips={}
        for entry in payload['clips']:
            key=(entry['actor_group'],entry['move_source_stem'])
            if key in self._clips:raise ValueError('duplicate source clip')
            if entry['role_authentication']!='source_names_only_NOT_verified' or entry['effective_runtime_timing']!='unknown':
                raise ValueError('unexpected invented runtime semantics')
            if len(entry['lane_records'])!=2 or [x['lane'] for x in entry['lane_records']]!=[0,1]:
                raise ValueError('invalid clip lanes')
            for name in ('original_source_sheet','approved_geometry_sheet'):
                path=entry[name]; parts=PurePosixPath(path)
                if parts.is_absolute() or '..' in parts.parts or not path.endswith('.png'):
                    raise ValueError('unsafe asset path')
            self._clips[key]=entry
        if len(self._clips)!=846:raise ValueError('missing clips')

    def find(self, actor_group, source_stem, lane, *, require_effective_runtime_sync=False, verify_files=False):
        if require_effective_runtime_sync:
            raise ValueError('Original runtime synchronisation has NOT been authenticated')
        if lane not in (0,1):raise ValueError('lane must be original ordinal lane 0 or 1')
        entry=self._clips[(actor_group,source_stem)]
        original=self.root/entry['original_source_sheet']
        approved=self.root/entry['approved_geometry_sheet']
        if verify_files and (not original.is_file() or not approved.is_file()):
            raise FileNotFoundError('original/approved animation sheet missing')
        return {'actor_group':actor_group,'source_stem':source_stem,'lane':lane,
                'source_animation_sheet':original,'approved_geometry_sheet':approved,
                'source_rate':entry['lane_records'][lane],
                'runtime_role_authenticated':False,
                'live_timing_authenticated':False}
