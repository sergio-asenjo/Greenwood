#!/usr/bin/env python3
import argparse
from itertools import chain
from pathlib import Path
import re
import sys

from report_diff import load as load_report, parse_address

ROOT = Path(__file__).resolve().parents[1]
GAME_CLASSES = {"GAME", "UNKNOWN"}


def load_classes(path):
    classes = {}
    with Path(path).open(encoding="utf-8") as lines:
        for line in lines:
            line = line.rstrip("\n")
            if not line:
                continue
            raw, _, cls, _ = line.split("\t")
            address = parse_address(raw)
            if address in classes:
                raise ValueError(f"duplicate inventory address: {address:#010x}")
            classes[address] = cls
    return classes


def binding_status(row):
    if row is None:
        return "unbound"
    if row.get("type") != 1 or row.get("library") is True:
        return "other"
    if row.get("stub"):
        return "stub"
    if row.get("effective"):
        return "effective"
    return "exact" if row.get("matching") == 1 else "partial"


def returns_at_entry(row):
    if row.get("recomp") is None:
        return False
    entry = parse_address(row["recomp"])
    for _, groups in row.get("diff") or ():
        for group in groups:
            shared = (
                (line[2], line[1]) for line in group.get("both") or () if len(line) > 2
            )
            for address, text in chain(group.get("recomp") or (), shared):
                if (
                    address not in (None, "")
                    and re.match(r"retn?(?:\s|$)", text, re.I)
                    and parse_address(address) == entry
                ):
                    return True
    return False


def game_progress(report, classified):
    metadata, rows = load_report(report)
    if metadata["file"].lower() != "game.exe":
        raise ValueError("expected a Windows Game.exe report")
    classes = load_classes(classified)
    unscored = {
        parse_address(entry["address"]) for entry in metadata.get("unscored", [])
    }
    counts = dict.fromkeys(
        ("exact", "stub", "partial", "effective", "other", "unscored", "unbound"), 0
    )
    missing = []
    unscored_addresses = []
    stubs = []
    return_only = []
    for address, cls in classes.items():
        if cls not in GAME_CLASSES:
            continue
        row = rows.get(address)
        status = binding_status(row)
        if status == "unbound" and address in unscored:
            status = "unscored"
        counts[status] += 1
        if status == "unbound":
            missing.append(f"{address:08x}")
        elif status == "unscored":
            unscored_addresses.append(f"{address:08x}")
        elif status == "stub":
            stubs.append(
                {
                    "address": f"{address:#010x}",
                    "name": row.get("name"),
                    "matching": row.get("matching", 0),
                }
            )
            if returns_at_entry(row):
                return_only.append(f"{address:08x}")

    total = sum(counts.values())
    return {
        **counts,
        "file": metadata["file"],
        "report_rows": len(rows),
        "report_exact": sum(binding_status(row) == "exact" for row in rows.values()),
        "total": total,
        "bound": total - len(missing) - len(unscored_addresses),
        "unbound_addresses": missing,
        "unscored_addresses": unscored_addresses,
        "stub_rows": stubs,
        "return_only_stubs": return_only,
        "library": sum(cls == "LIBRARY" for cls in classes.values()),
        "unresolved_entries": [
            f"{a:08x}" for a, cls in classes.items() if cls == "UNRESOLVED"
        ],
        "outside_functions": [
            {"address": f"{a:08x}", "class": classes.get(a, "UNLISTED")}
            for a, row in rows.items()
            if row.get("type") == 1 and classes.get(a) not in GAME_CLASSES
        ],
    }


BANDS = [
    (1.0, 1.01, "100% (matches, still a stub)"),
    (0.99, 1.0, "99-100%"),
    (0.95, 0.99, "95-99%"),
    (0.90, 0.95, "90-95%"),
    (0.75, 0.90, "75-90%"),
    (0.50, 0.75, "50-75%"),
    (0.25, 0.50, "25-50%"),
    (0.0, 0.25, "0-25%"),
]


def main(argv):
    parser = argparse.ArgumentParser(
        description="Summarize a classified Windows game report."
    )
    parser.add_argument("report", type=Path)
    parser.add_argument("--headline", action="store_true")
    parser.add_argument("--svg", type=Path)
    parser.add_argument("--svg-icon", type=Path)
    args = parser.parse_args(argv[1:])
    counts = game_progress(args.report, ROOT / "symbols/functions-classified.tsv")
    total = counts["total"]
    unresolved = counts["unresolved_entries"]
    if args.svg:
        from diagnostic_context import load_target
        from reccmp.utils import gen_svg

        icon = args.svg_icon or load_target().report_config.icon
        gen_svg(
            str(args.svg), counts["file"], icon, counts["exact"], total, counts["exact"]
        )
        if not args.headline:
            return 0
    if args.headline:
        hundredths = (counts["exact"] * 10000 + total // 2) // total if total else 0
        print(f"Game functions: {total}")
        print(f"Strict exact: {counts['exact']} / {total} ({hundredths / 100:g}%)")
        print(
            f"STUB: {counts['stub']} ({len(counts['return_only_stubs'])} show only a return at entry in the report)"
        )
        print(
            f"Other bindings: {counts['partial']} partial, {counts['effective']} effective, "
            f"{counts['other']} other; unscored compiled: {counts['unscored']}"
        )
        absent = f"Absent from report: {counts['unbound']}"
        if unresolved:
            absent += f"; unresolved entries excluded: {len(unresolved)}"
        print(absent)
        return 0

    scores = [row["matching"] for row in counts["stub_rows"]]
    print(f"report:              {args.report}")
    print(
        f"report-wide strict type-1 exacts: {counts['report_exact']} ({counts['report_rows']} rows)"
    )
    print(f"game functions:      {total}")
    print(f"with comparison rows: {counts['bound']}")
    print(
        f"return-only STUBs in report disassembly: {len(counts['return_only_stubs'])}"
    )
    print(
        f"absent from report:  {counts['unbound']}  {' '.join(counts['unbound_addresses'])}"
    )
    print(
        f"unscored compiled:   {counts['unscored']}  {' '.join(counts['unscored_addresses'])}"
    )
    if unresolved:
        print(f"unresolved entries (excluded): {' '.join(unresolved)}")
    print()
    for key in ("exact", "stub", "partial", "effective", "other"):
        value = counts[key]
        print(f"{key:20s} {value:5d}  ({100 * value / total if total else 0:.2f}%)")
    print()

    print("stub score distribution:")
    for lo, hi, label in BANDS:
        count = sum(lo <= score < hi for score in scores)
        print(f"  {label:28s} {count:5d}")

    print()
    for threshold in (0.90, 0.95, 0.98):
        print(
            f"stubs at >={threshold:.0%} (triage only): {sum(score >= threshold for score in scores)}"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
