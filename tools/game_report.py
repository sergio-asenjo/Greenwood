import html
import json
import logging
from pathlib import Path

from reccmp.compare import Compare
from reccmp.project.detect import RecCmpProjectException, argparse_parse_project_target
from reccmp.report import deserialize_reccmp_report, serialize_reccmp_report
from reccmp.tools import asmcmp
from reccmp.types import EntityType, ImageId
from reccmp.utils import diff_json, write_html_report

from span_identity import load_original_sizes
from summary import GAME_CLASSES, ROOT, load_classes


PARTITION_ADDRESS = 0x004E72A0
PARTITION_NAME = "std::_Unguarded_partition"
PARTITION_SYMBOLS = {
    "?_Unguarded_partition@std@@YAPAPAXPAPAX0PAXP6A_N11@Z@Z",
    "?_Unguarded_partition@std@@YAPAPAXPAPAX0PAXP6A_NPBX2@Z@Z",
    "?_Unguarded_partition@std@@YAPAPAVRHSaveGame@@PAPAV2@0PAV2@P6A_NPBV2@2@Z@Z",
}


def partition_evidence(compare, size):
    native = compare.orig_bin.read(PARTITION_ADDRESS, size)
    copies = []
    for entity in compare.get_all():
        symbol = entity.get("symbol")
        if symbol not in PARTITION_SYMBOLS or entity.entity_type != EntityType.FUNCTION:
            continue
        address = entity.recomp_addr
        if (
            address is None
            or entity.orig_addr is not None
            or entity.size(ImageId.RECOMP) != size
            or compare.recomp_bin.read(address, size) != native
        ):
            continue
        copies.append({"address": hex(address), "symbol": symbol})

    if (
        len(copies) != len(PARTITION_SYMBOLS)
        or {copy["symbol"] for copy in copies} != PARTITION_SYMBOLS
    ):
        return []

    return [
        {
            "address": hex(PARTITION_ADDRESS),
            "name": PARTITION_NAME,
            "original_size": size,
            "compiled_copies": copies,
            "reason": "The compiled copies match the native bytes; reccmp has no shared binding.",
        }
    ]


def main():
    args = asmcmp.parse_args()
    logging.basicConfig(level=args.loglevel, format="[%(levelname)s] %(message)s")
    try:
        target = argparse_parse_project_target(args)
    except RecCmpProjectException as error:
        logging.error("%s", error)
        return 1

    classified = ROOT / "symbols/functions-classified.tsv"
    classes = load_classes(classified)
    ignored = set(target.report_config.ignore_functions)
    compare = Compare.from_target(target)

    def include_library(address):
        return not args.nolib and classes.get(address) in GAME_CLASSES

    def include_entity(entity):
        if entity.entity_type == EntityType.FUNCTION and entity.name in ignored:
            return False
        return not entity.get("library") or include_library(entity.orig_addr)

    report = compare.to_report(
        filename=target.original_path.name, filter_fn=include_entity
    )
    if args.total:
        report.function_count = max(report.function_count, args.total)

    unscored = []
    if (
        PARTITION_ADDRESS not in report.entities
        and classes.get(PARTITION_ADDRESS) in GAME_CLASSES
        and PARTITION_NAME not in ignored
    ):
        size = load_original_sizes(classified)[PARTITION_ADDRESS]
        unscored = partition_evidence(compare, size)

    if args.dump:
        asmcmp.dump_all_matched_functions(report)
    if args.diff:
        try:
            saved = deserialize_reccmp_report(
                Path(args.diff).read_text(encoding="utf-8")
            )
        except FileNotFoundError:
            logging.error("Could not open JSON report file '%s' for diff", args.diff)
        else:
            saved.filter_entities(
                lambda entity: (
                    not (entity.is_function() and entity.name in ignored)
                    and (not entity.is_library or include_library(entity.orig_addr))
                )
            )
            diff_json(saved, report, show_both_addrs=args.print_rec_addr)
    elif not args.silent:
        for entity in report.entities.values():
            if entity.is_matched():
                asmcmp.print_match_oneline(entity, show_both_addrs=args.print_rec_addr)

    if args.json:
        payload = serialize_reccmp_report(report, diff_included=not args.json_diet)
        if unscored:
            document = json.loads(payload)
            document["unscored"] = unscored
            payload = json.dumps(document, separators=(",", ":"))
        Path(args.json).write_text(payload, encoding="utf-8")
    if args.html:
        write_html_report(args.html, report, args.svg_icon or target.report_config.icon)
        if unscored:
            items = "".join(
                f"<li><code>{entry['address']}</code> {html.escape(entry['name'])}: "
                f"{html.escape(entry['reason'])}</li>"
                for entry in unscored
            )
            path = Path(args.html)
            page, end_tag, tail = path.read_text(encoding="utf-8").rpartition("</body>")
            details = f"<section><h2>Unscored compiled functions</h2><ul>{items}</ul></section>"
            path.write_text(f"{page}{details}\n{end_tag}{tail}", encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
