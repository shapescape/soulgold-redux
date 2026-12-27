#!/usr/bin/env python3
"""Compare exact C identifiers in SoulGold and the pinned Elite Redux tables."""

import argparse
import csv
import re
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]


def table_ids(paths, prefix):
    pattern = re.compile(r"\[(" + prefix + r"_[A-Z0-9_]+)\]\s*=")
    return {name for path in paths for name in pattern.findall(path.read_text(encoding="utf-8"))}


def ability_ids(path):
    pattern = re.compile(r"^\s*(?:#define\s+)?(ABILITY_[A-Z0-9_]+)\s*(?:=|\s)", re.M)
    return set(pattern.findall(path.read_text(encoding="utf-8")))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("reference", type=Path, help="Directory with base_stats.h, battle_moves.h and abilities.h")
    parser.add_argument("output", type=Path, help="Path for the comparison CSV")
    args = parser.parse_args()
    families = ROOT / "src/data/pokemon/species_info"
    groups = (
        ("species", table_ids(families.glob("*.h"), "SPECIES"),
         table_ids([args.reference / "base_stats.h"], "SPECIES")),
        ("move", table_ids([ROOT / "src/data/moves_info.h"], "MOVE"),
         table_ids([args.reference / "battle_moves.h"], "MOVE")),
        ("ability", ability_ids(ROOT / "include/constants/abilities.h"),
         ability_ids(args.reference / "abilities.h")),
    )
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", encoding="utf-8", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow(("kind", "identifier", "status"))
        for kind, local, reference in groups:
            local.discard(f"{kind.upper()}_NONE")
            reference.discard(f"{kind.upper()}_NONE")
            if not local or not reference:
                parser.error(f"no {kind} identifiers found in one input")
            for identifier in sorted(local | reference):
                status = "exact" if identifier in local and identifier in reference else (
                    "soulgold_only" if identifier in local else "reference_only"
                )
                writer.writerow((kind, identifier, status))
            print(f"{kind}: {len(local & reference)} exact, "
                  f"{len(local - reference)} SoulGold only, {len(reference - local)} reference only")


if __name__ == "__main__":
    main()
