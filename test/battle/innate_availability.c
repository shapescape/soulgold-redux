#include "global.h"
#include "event_data.h"
#include "test/battle.h"
#include "constants/flags.h"

SINGLE_BATTLE_TEST("Early innates: duplicate Intimidate triggers only once at level 5")
{
    bool32 duplicateMain = FALSE;
    PARAMETRIZE { duplicateMain = TRUE; }
    PARAMETRIZE { duplicateMain = FALSE; }

    GIVEN {
        FlagSet(FLAG_ALL_INNATES_UNLOCKED);
        PLAYER(SPECIES_ARBOK) {
            Level(5);
            Ability(duplicateMain ? ABILITY_INTIMIDATE : ABILITY_SHED_SKIN);
            Innates(ABILITY_INTIMIDATE, duplicateMain ? ABILITY_NONE : ABILITY_INTIMIDATE);
        }
        OPPONENT(SPECIES_WOBBUFFET) { Level(5); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_INTIMIDATE);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        NONE_OF { ABILITY_POPUP(player, ABILITY_INTIMIDATE); }
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
    }
}

DOUBLE_BATTLE_TEST("Early innates: duplicate Intimidate lowers each foe once and leaves its ally unchanged")
{
    GIVEN {
        FlagSet(FLAG_ALL_INNATES_UNLOCKED);
        PLAYER(SPECIES_ARBOK) { Level(5); Ability(ABILITY_INTIMIDATE); Innates(ABILITY_INTIMIDATE); }
        PLAYER(SPECIES_WOBBUFFET) { Level(5); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(5); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(5); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_CELEBRATE);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_CELEBRATE);
            MOVE(opponentRight, MOVE_CELEBRATE);
        }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_INTIMIDATE);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponentLeft);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponentRight);
        NONE_OF { ABILITY_POPUP(playerLeft, ABILITY_INTIMIDATE); }
    } THEN {
        EXPECT_EQ(opponentLeft->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(opponentRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ(playerRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}
