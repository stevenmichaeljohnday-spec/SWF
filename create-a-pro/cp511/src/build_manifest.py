#!/usr/bin/env python3
"""Export immutable CP510 reference metadata into a native-sidecar TSV."""
import argparse
import json
from pathlib import Path

def build(source: Path, destination: Path) -> tuple[int,int]:
    data=json.loads(source.read_text(encoding="utf-8-sig"))
    if data["schema_version"] != 1 or not data["reference_only"]:
        raise ValueError("Expected CP510 reference-only index")
    if data["source_candidates"] != 846 or data["source_lanes"] != 1692:
        raise ValueError("CP510 source counts changed")
    lines,keys=[],set()
    for clip in data["clips"]:
        if clip["role_authentication"] != "source_names_only_NOT_verified" or clip["effective_runtime_timing"] != "unknown":
            raise ValueError("Unexpected authentication field")
        if not clip["source_original_frame_order"] or not clip["source_default_rates_authentic"]:
            raise ValueError("Missing immutable source provenance")
        for lane in clip["lane_records"]:
            if lane["runtime_role"] != "UNVERIFIED" or lane["effective_runtime_speed"] != "UNVERIFIED":
                raise ValueError("Unexpected runtime authority")
            if lane["authored_source_speed_unit"] not in ("frames_per_second","frames_per_game_frame"):
                raise ValueError("Unknown source rate unit")
            key=(clip["actor_group"],clip["move_source_stem"],lane["lane"])
            if key in keys: raise ValueError("Duplicate lane")
            keys.add(key)
            fields=["1",str(clip["candidate_index"]),*key[:2],str(key[2]),
                str(lane["original_sprite_id"]),str(lane["source_frame_count"]),
                format(lane["authored_source_speed"],".17g"),
                "0" if lane["authored_source_speed_unit"]=="frames_per_second" else "1",
                clip["original_source_sheet"],clip["approved_geometry_sheet"]]
            if any("\t" in s or "\n" in s for s in fields): raise ValueError("Invalid field")
            lines.append("\t".join(fields))
    if len(lines)!=1692: raise ValueError("Incomplete CP510 lanes")
    destination.parent.mkdir(parents=True,exist_ok=True)
    destination.write_text("\n".join(lines)+"\n",encoding="utf-8")
    return len(data["clips"]),len(lines)

if __name__=="__main__":
    p=argparse.ArgumentParser()
    p.add_argument("--source",type=Path,required=True)
    p.add_argument("--out",type=Path,required=True)
    a=p.parse_args()
    print("CP511 candidate/lane counts:",*build(a.source,a.out))
