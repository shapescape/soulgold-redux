#include "global.h"
#include "battle_tower.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/abilities.h"
#include "constants/battle_frontier.h"
#include "constants/flags.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "constants/vars.h"

static void ResetInnateOptions(void)
{
    BattleCafe_EndChallenge();
    FlagClear(FLAG_ALL_INNATES_UNLOCKED);
    FlagClear(FLAG_REPLAY_NO_INNATES);
    FlagClear(FLAG_BATTLE_CAFE_NO_INNATES);
}

TEST("Innate unlock: natural slots agree in boxed and party queries at each level boundary")
{
    struct Pokemon mon;
    u32 slot = 1;
    s32 offset = -1;

    for (u32 i = 1; i <= MAX_MON_INNATES; i++)
        for (s32 j = -1; j <= 1; j++)
            PARAMETRIZE { slot = i; offset = j; }

    ResetInnateOptions();
    u32 unlockLevel = GetInnateUnlockLevel(slot);
    enum Ability innate = GetSpeciesInnate(SPECIES_VENUSAUR, slot);
    ASSUME(unlockLevel > 1 && unlockLevel < MAX_LEVEL);
    ASSUME(innate != ABILITY_NONE);
    u32 level = unlockLevel + offset;
    bool32 unlocked = offset >= 0;

    CreateMonWithIVs(&mon, SPECIES_VENUSAUR, level, 0, OTID_STRUCT_PLAYER_ID, 0);

    EXPECT_EQ(IsInnateUnlockedByLevel(slot, level), unlocked);
    EXPECT_EQ(SpeciesHasInnateAtLevel(SPECIES_VENUSAUR, innate, level), unlocked ? slot + 1 : 0);
    EXPECT_EQ(!!BoxMonHasInnate(&mon.box, innate), unlocked);
    EXPECT_EQ(!!MonHasTrait(&mon, innate), unlocked);
}

TEST("Innate unlock: all-unlocked enables natural slots below their level gates")
{
    struct Pokemon mon;

    ResetInnateOptions();
    FlagSet(FLAG_ALL_INNATES_UNLOCKED);
    CreateMonWithIVs(&mon, SPECIES_VENUSAUR, 5, 0, OTID_STRUCT_PLAYER_ID, 0);

    for (u32 slot = 1; slot <= MAX_MON_INNATES; slot++)
    {
        enum Ability innate = GetSpeciesInnate(SPECIES_VENUSAUR, slot);
        ASSUME(innate != ABILITY_NONE);
        EXPECT(IsInnateUnlockedByLevel(slot, 5));
        EXPECT(BoxMonHasInnate(&mon.box, innate));
        EXPECT(MonHasTrait(&mon, innate));
    }
}

TEST("Innate unlock: replay disable overrides all-unlocked without removing the main ability")
{
    struct Pokemon mon;

    ResetInnateOptions();
    FlagSet(FLAG_ALL_INNATES_UNLOCKED);
    FlagSet(FLAG_REPLAY_NO_INNATES);
    CreateMonWithIVs(&mon, SPECIES_VENUSAUR, MAX_LEVEL, 0, OTID_STRUCT_PLAYER_ID, 0);

    for (u32 slot = 1; slot <= MAX_MON_INNATES; slot++)
    {
        enum Ability innate = GetSpeciesInnate(SPECIES_VENUSAUR, slot);
        EXPECT(!IsInnateUnlockedByLevel(slot, MAX_LEVEL));
        EXPECT_EQ(SpeciesHasInnateAtLevel(SPECIES_VENUSAUR, innate, MAX_LEVEL), 0);
        EXPECT(!BoxMonHasInnate(&mon.box, innate));
        EXPECT(!MonHasTrait(&mon, innate));
    }
    EXPECT(MonHasTrait(&mon, GetMonAbility(&mon)));
}

TEST("Innate unlock: active Cafe disable overrides all-unlocked and restores on exit")
{
    bool32 allDisabled = TRUE;

    ResetInnateOptions();
    ZeroPlayerPartyMons();
    CalculatePlayerPartyCount();
    FlagSet(FLAG_ALL_INNATES_UNLOCKED);
    FlagSet(FLAG_BATTLE_CAFE_NO_INNATES);

    EXPECT(IsInnateUnlockedByLevel(1, 5));
    VarSet(VAR_TEMP_8, BATTLE_CAFE_MODE_DAILY);
    BattleCafe_InitChallenge();
    for (u32 slot = 1; slot <= MAX_MON_INNATES; slot++)
        allDisabled &= !IsInnateUnlockedByLevel(slot, MAX_LEVEL);

    BattleCafe_EndChallenge();
    EXPECT(allDisabled);
    for (u32 slot = 1; slot <= MAX_MON_INNATES; slot++)
        EXPECT(IsInnateUnlockedByLevel(slot, 5));
}
