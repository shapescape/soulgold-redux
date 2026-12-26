# SoulGold Redux roadmap

## Baseline and delivery

- [x] Build unmodified commit `e0c44eab818f1e773f6013a1093ddf629da7cca4` with xPack ARM GCC 13.2.1 and libpng 1.6.48. ROM SHA-256: `45169f7a6917aef02f4d64e96e9ac5fbfce149fc166b61399bf5a1686db1f1c7`. Linker reports EWRAM 255,556/262,144 bytes and ROM 31,979,952/33,554,432 bytes; monitor both closely.
- [ ] Complete the existing battle tests and boot/smoke-test the baseline in an accurate emulator. On the baseline, `make -j8 check` stopped after shard 1: 1,794 passed, 1 failed (`test/magikarp_sale.c:152`, level-100 Magikarp sale), 5 known failing, 8 assumption failures, 194 TODO and 7 expected failing. Remaining shards did not run. Investigate the failure before asserting a green baseline.
- [ ] Confirm the GitHub-hosted build and tests. The first CI run failed because pre-existing unused-variable warnings were promoted to errors; CI now uses the project defaults.
- [ ] Provide a reproducible CI build and downloadable, round-trip verified BPS patch. The patch requires an exact user-supplied base ROM; do not distribute the ROM. The existing nightly workflow only publishes a previously committed patch and does not build one.
- [ ] Establish license/permission and attribution for each external source or asset before copying it.

## Architecture and implementation order

Reference: Elite Redux commit `5f730d8835f3c96d15195f2ac9f126981c3a331b` is a separate pokeemerald-derived engine. Its `src/data/pokemon/base_stats.h` supplies species stats, three selectable abilities and three innates. This project already has three innate slots (`include/constants/global.h`, `include/pokemon.h`), battle and AI trait handling (`src/battle_util.c`, `src/battle_ai_main.c`), and innate tests. Innates currently unlock at levels 75/85/95, with additional replay and postgame gates. Audit all paths before changing availability. Existing Mega support and custom starter Megas are documented in README. No top-level license was found in the reference checkout; do not assume code or sprites can be copied. The baseline leaves only 6,588 bytes of EWRAM and 1,574,480 bytes of ROM, so establish size budgets and check linker usage after each batch.

1. [ ] Inventory existing trait semantics, selectable abilities, suppression, transformation, switch-in ordering, AI knowledge, UI and save behavior. Add focused single and doubles regression tests, including duplicate abilities, suppression, fainting, switching and Mega evolution. Then enable three innates and one selectable ability from the intended point in progression.
2. [ ] Compare species and move data against the reference by stable species/form identifiers; produce a reviewed mapping and report unsupported forms, abilities and moves. Apply balancing in small validated batches, retaining existing assets unless reuse is explicitly permitted.
3. [ ] Port custom ability behaviors individually into existing battle hooks, with behavior, AI, UI and interaction tests. Audit Mega forms, item rules and art permissions; preserve existing Megas and story acquisition.
4. [ ] Design an optional doubles mode around existing double-battle support. Audit story and scripted battles, one-Pokémon parties, partner battles, AI targeting and save/options compatibility; convert trainers deliberately rather than globally rewriting every encounter.
5. [ ] Audit existing training and customization features. Offer free, accessible level, IV, EV, nature, ability, move and item customization while respecting progression and save safety; test constraints and rollback.
6. [ ] Build competitive trainer teams and encounter progression in batches, validated against available species, moves, abilities and cap. Preserve maps and scripts.
7. [ ] Reuse `src/caps.c` and `include/config/caps.h`: flag-driven Johto caps and selectable soft/hard caps already exist. Review values against redesigned bosses, all level sources and story branches; test every boundary and postgame transition.
8. [ ] Run automated battle tests plus emulator smoke tests of new game, save/load, progression, single/double battles, Mega evolution and patch application before each release.
