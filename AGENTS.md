# SoulGold Redux development

- Preserve the existing Johto maps, story, save compatibility and working features. Make small, reviewable changes and avoid replacing the engine.
- Establish a successful baseline build before gameplay changes. Run `make -j$(nproc)` and targeted tests for changes; record failures and emulator coverage honestly.
- This is a GBA pokeemerald-expansion project, not the DS HeartGold engine. Use its existing species, battle, innate, Mega, level-cap and test infrastructure where possible.
- Never commit or upload commercial ROMs, saves, or generated ROM artifacts. Patches must identify and verify their exact source ROM, and must be round-trip tested.
- Treat external code and art as reference until reuse rights and attribution are verified per file. Preserve existing credits.
- Update TASKS.md with verified progress, blockers and acceptance tests. Keep mechanics changes separate from build infrastructure.
