# Trait inventory: roadmap step 1

Source inspection at PR #1 plus the local baseline-test fixes, 2026-12-27.
This is an initial inventory, not a completed interaction audit or runtime
acceptance. Preserve the existing unlock rules until the baseline build/tests
and the interaction matrix below are verified.

| Area | Existing implementation | Verification still needed |
| --- | --- | --- |
| Slots and selection | `include/constants/global.h` enables three innates plus one main ability. `include/pokemon.h` stores `abilityNum` in the boxed record; `MON_DATA_INNATE1..3` in `src/pokemon.c` derive values from species data. | Ability Capsule/Patch selection, hidden ability, invalid slot and save/load behavior. Avoid adding saved innate fields. |
| Progression | `GetInnateUnlockLevel`, `IsInnateUnlockedByLevel`, `SpeciesHasInnateAtLevel` in `src/pokemon.c`: 75/85/95; all-unlocked flag bypasses levels. `AreReplayInnatesDisabled` takes precedence and includes the Battle Cafe restriction. | Each threshold at minus one/exact/plus one, boxed/party agreement, replay/Cafe precedence and reload. |
| Battle queries | `GetBattlerTrait` uses index 0 for main ability and 1..3 for innates. `BattlerHasTrait` returns slot 1 for main, 2..4 for innates, or 0 absent. `PokemonToBattleMon` populates species innates. | Document indexing at every consumer; compare species-derived and cached battle traits after changes of form. |
| Duplicate traits | `BattlerHasTrait` prefers a matching main ability; `SpeciesHasInnate` retains the last matching innate slot; `BattlerHasInnate` scans battle slots first. | Duplicate main/innate and duplicate innate slots must not double-trigger effects; differing lookup order needs explicit coverage. |
| Suppression | `GetBattlerTrait` checks `CanBreakThroughAbility` with Ability Shield. `BattlerHasInnate` separately calls it with shield argument FALSE. Older suppression-config checks there are commented out. | Investigate consistency of those query paths under Mold Breaker, Ability Shield, Gastro Acid and Neutralizing Gas. A source difference is not yet a demonstrated bug. |
| Ordering and fainting | Existing battle effect hooks in `src/battle_util.c` and `src/battle_script_commands.c`; `PushTraitStack`/`PullTraitStack*`/`PopTraitStack` queue displayed effects, with last-in-first-out consumption. Trace, Wandering Spirit and Receiver have explicit main-ability assumptions. | Switch-in order, simultaneous weather/intimidation, double KOs, ally fainting and stack cleanup across switches. Do not put main-ability replacement effects into innate data without reviewing them. |
| AI | `SetBattlerAiData` in `src/battle_ai_main.c` selects known main ability and caches individually unlocked innates. `AiCachedBattlerTraitSlot` supplies queries during AI calculation. | AI/live agreement for suppression, shield, form changes and fainted partners; preserve existing knowledge rules. |
| UI | `PrintMonTraits` and trait descriptions in `src/pokemon_summary_screen.c` use the unlock helper and display locked levels. Enemy battle summary in `src/battle_controller_player.c` is gated by postgame OR all-unlocked. | Player and enemy screens at the chosen progression point. Changing level constants alone does not remove the enemy-summary gate. |
| Transformation/Mega | Existing form-change and Mega infrastructure and tests; battle innate cache is populated separately from the species queries. | Trace each transformation update/revert path and prove which species supplies innates before/after Mega, Transform, switch-out and battle end. |
| Test configuration | `T_SHOULD_TEST_DEFAULT_INNATES` defaults FALSE. Forced test innates can bypass normal level checks in battle helpers and AI cache setup. `make check` skips duplicate trait tests; `make check-all` includes them. | Explicitly test natural species innates and progression gates; forced innate tests alone do not prove normal unlock behavior. |

Existing tests to extend include `test/battle/ability/adaptability.c`,
`mold_breaker.c`, `neutralizing_gas.c`, `trace.c`,
`test/battle/move_effect/gastro_acid.c`, `transform.c`,
`test/battle/form_change/mega_evolution.c`, `test/battle/ai/ai.c` and
`test/battle_cafe.c`. Their presence does not establish complete coverage or
that they all pass on this branch. New direct tests in `test/innate_unlock.c`
cover natural slot boundaries, boxed/party queries, all-unlocked bypass and
replay/Cafe precedence. All four pass in the actual emulator. The complete
three-shard baseline `check` run returns success with 5,111 passes and zero
unexpected failures; known failures, assumptions and TODOs are recorded in TASKS.md.

Next implementation batch, after baseline verification:

1. Natural unlock boundary, boxed/party and replay/Cafe precedence function tests
   are implemented and passing. Keep explicit global-state reset in fixtures.
2. Add focused single/doubles cases for duplicate effects, suppression/shield,
   switch-in ordering, fainting and Mega/Transform restoration; compare AI choices
   against actual battle outcomes for the same trait setup.
3. Run the focused tests, `make check` and `make check-all`; keep assumption,
   TODO, known-failure and unexpected-failure counts distinct.
4. The new-game initializer now sets the existing all-unlocked flag. The
   fresh-game test verifies all three populated slots at level 1. The existing
   enemy battle summary also becomes available earlier because its access check
   uses that flag. Existing saves retain their stored flag value.

The user selected all three innate slots from the start of new games on
2026-12-27. Use the existing all-unlocked flag for new-game initialization;
preserve stored flag state and level gates when loading older saves. Species
retain their existing innate data, including empty slots in some base forms.

The low-level single and doubles switch-in tests verify that duplicate
Intimidate only lowers each opponent's Attack once. The expanded suite also
exercises the existing suppression, switching, fainting, and Mega tests.
