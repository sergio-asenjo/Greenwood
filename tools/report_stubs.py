#!/usr/bin/env python3
import sys

from summary import ROOT, game_progress


def main(argv):
    if len(argv) < 2:
        print("usage: report_stubs.py <report.json> [min] [limit]", file=sys.stderr)
        return 2
    minimum = float(argv[2]) if len(argv) > 2 else 0.0
    limit = int(argv[3]) if len(argv) > 3 else 400
    data = game_progress(argv[1], ROOT / "symbols/functions-classified.tsv")
    rows = [e for e in data["stub_rows"] if e["matching"] >= minimum]
    rows.sort(key=lambda e: e.get("matching", 0.0), reverse=True)
    for entry in rows[:limit]:
        print(
            f"{entry.get('matching', 0.0):.12g} {entry['address']} {entry.get('name', '?')}"
        )
    print(f"stubs>={minimum}: {len(rows)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
