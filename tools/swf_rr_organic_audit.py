#!/usr/bin/env python3
"""Audit native Rumble logs. Controlled probes never count as organic AI."""
import argparse
import json
import re
from pathlib import Path

START = re.compile(r"swf-rr: (?:frame=(\d+) )?2 starter event, (\d+) queued, (\d+) total distinct")
ENTRY = re.compile(r"swf-rr: (?:frame=(\d+) )?entrant (\d+)/(\d+) wrestler=(\d+)")
LANDING = re.compile(r"swf-rr: (?:frame=(\d+) )?organic outside landing -> elimination w(\d+)")
LAUNCH = re.compile(r"swf-rr: (?:frame=(\d+) )?slam rope attempt launched o(\d+)")
WIN = re.compile(r"rumble: (?:frame=(\d+) )?w(\d+) wins -> ceremony")
CONTROLLED = re.compile(r"controlled backdrop START|SWF_RR_EDGE_PROBE|controlled attack-start probe")

def audit(log):
    games = []
    controlled = bool(CONTROLLED.search(log))
    for line in log.splitlines():
        if m := START.search(line):
            games.append({"start_frame": int(m[1]) if m[1] else None,
                          "queue": int(m[2]), "declared_distinct": int(m[3]),
                          "entrants": [], "launches": [], "landings": [], "winner": None})
        if not games:
            continue
        game = games[-1]
        if m := ENTRY.search(line):
            game["entrants"].append({"ordinal": int(m[2]), "wrestler": int(m[4])})
        if m := LAUNCH.search(line):
            game["launches"].append({"frame": int(m[1]) if m[1] else None, "slot": int(m[2])})
        if m := LANDING.search(line):
            game["landings"].append({"frame": int(m[1]) if m[1] else None, "wrestler": int(m[2])})
        if m := WIN.search(line):
            game["winner"] = int(m[2])
    verified = len(games) == 1 and games[0]["winner"] is not None and not controlled
    return {"controlled_fixture": controlled, "game_count": len(games),
            "restarted_or_multiple_games": len(games) > 1,
            "organic_eliminations": sum(len(g["landings"]) for g in games) if not controlled else 0,
            "winner_verified": verified,
            "complete_finite_match_verified": verified and len(games[0]["entrants"]) == games[0]["queue"],
            "games": games}

def main():
    p = argparse.ArgumentParser()
    p.add_argument("trace", type=Path)
    p.add_argument("--output", type=Path)
    a = p.parse_args()
    result = audit(a.trace.read_text(errors="replace"))
    output = json.dumps(result, indent=2) + "\n"
    if a.output:
        a.output.write_text(output)
    print(output)
    return 0 if result["game_count"] else 2

if __name__ == "__main__":
    raise SystemExit(main())
