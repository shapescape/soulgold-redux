# Elite Redux reference inventory

The first comparison uses the pinned [Elite Redux revision](https://github.com/Elite-Redux/eliteredux/tree/5f730d8835f3c96d15195f2ac9f126981c3a331b).
It compares species/form and move table keys and ability declarations by exact
C identifier. Numeric IDs can differ between the two engines.

| Table | Exact identifiers | SoulGold only | Reference only |
| --- | ---: | ---: | ---: |
| Species and forms | 1,064 | 513 | 215 |
| Moves | 756 | 179 | 12 |
| Abilities | 274 | 244 | 173 |

Give `tools/audit_reference_ids.py` a directory containing the reference
`src/data/pokemon/base_stats.h`, `src/data/battle_moves.h`, and
`include/constants/abilities.h`. It writes one CSV row per identifier:

```sh
python3 tools/audit_reference_ids.py build/local-checks/elite-reference build/local-checks/reference-id-audit.csv
```

These counts include entries guarded by source conditionals. A table key
present on one side can use an alias or a different form name on the other.
For example, SoulGold's `SPECIES_AEGISLASH` resolves to
`SPECIES_AEGISLASH_SHIELD`, and reference `SPECIES_ARCANINE_HISUIAN`
corresponds to SoulGold's `SPECIES_ARCANINE_HISUI`. Alcremie needs separate
form review because its identifiers also encode decoration. Treat shared move
and ability names as candidates for behavior comparison.

Review unmatched form IDs and ability behavior before proposing the first
balance batch. Keep all reference code and assets outside the working changes.
