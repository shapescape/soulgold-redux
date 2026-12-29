#include "global.h"
#include "caps.h"
#include "event_data.h"
#include "move_relearner.h"
#include "pokemon_summary_screen.h"
#include "pokemon_training.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/species.h"

TEST("Training: apply EVs and effective nature without changing identity or level")
{
    struct Pokemon mon;
    struct PokemonTraining training;
    CreateMonWithIVs(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PLAYER_ID, 0);
    u32 personality = GetMonData(&mon, MON_DATA_PERSONALITY);
    u32 attack = GetMonData(&mon, MON_DATA_ATK);
    u32 originalNature = GetNature(&mon);
    ReadPokemonTraining(&mon, &training);
    training.evs[STAT_ATK] = min(100, GetCurrentEVCap());
    training.nature = NATURE_ADAMANT;

    EXPECT(ApplyPokemonTraining(&mon, &training));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_EV), training.evs[STAT_ATK]);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HIDDEN_NATURE), NATURE_ADAMANT);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_PERSONALITY), personality);
    EXPECT_EQ(GetNature(&mon), originalNature);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_LEVEL), 50);
    EXPECT(GetMonData(&mon, MON_DATA_ATK) > attack);
}

TEST("Training: invalid nature, stat and total EV values leave the original mon intact")
{
    struct Pokemon mon;
    struct PokemonTraining training;
    CreateMonWithIVs(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PLAYER_ID, 0);
    struct Pokemon before = mon;
    ReadPokemonTraining(&mon, &training);

    training.nature = NUM_NATURES;
    EXPECT(!ApplyPokemonTraining(&mon, &training));
    training.nature = NATURE_JOLLY;
    training.evs[STAT_HP] = MAX_PER_STAT_EVS;
    training.evs[STAT_ATK] = MAX_PER_STAT_EVS;
    training.evs[STAT_DEF] = MAX_PER_STAT_EVS;
    EXPECT(!ApplyPokemonTraining(&mon, &training));
    if (MAX_PER_STAT_EVS < 255)
    {
        training.evs[STAT_ATK] = 0;
        training.evs[STAT_DEF] = 0;
        training.evs[STAT_HP] = 255;
        EXPECT(!ApplyPokemonTraining(&mon, &training));
    }
    EXPECT_EQ(memcmp(&mon, &before, sizeof(mon)), 0);
}

TEST("Training: edit all IVs and recalculate stats using the persisted values")
{
    struct Pokemon mon, restored;
    struct PokemonTraining training;
    const u8 ivs[NUM_STATS] = {31, 1, 7, 0, 24, 13};
    CreateMonWithIVs(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PLAYER_ID, MAX_PER_STAT_IVS);
    u32 speed = GetMonData(&mon, MON_DATA_SPEED);
    ReadPokemonTraining(&mon, &training);
    memcpy(training.ivs, ivs, sizeof(ivs));

    EXPECT(ApplyPokemonTraining(&mon, &training));
    EXPECT(GetMonData(&mon, MON_DATA_SPEED) < speed);
    BoxMonToMon(&mon.box, &restored);
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        EXPECT_EQ(GetMonData(&restored, MON_DATA_HP_IV + stat), ivs[stat]);
    EXPECT_EQ(GetMonData(&restored, MON_DATA_SPEED), GetMonData(&mon, MON_DATA_SPEED));
}

TEST("Training: preserve existing Hyper Training until its IV is changed")
{
    struct Pokemon mon;
    struct PokemonTraining training;
    const u8 hyperTrained = TRUE;
    CreateMonWithIVs(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PLAYER_ID, 0);
    SetMonData(&mon, MON_DATA_HYPER_TRAINED_ATK, &hyperTrained);
    SetMonData(&mon, MON_DATA_HYPER_TRAINED_SPEED, &hyperTrained);
    ReadPokemonTraining(&mon, &training);
    EXPECT_EQ(training.ivs[STAT_ATK], MAX_PER_STAT_IVS);
    EXPECT_EQ(training.ivs[STAT_SPEED], MAX_PER_STAT_IVS);
    training.ivs[STAT_SPEED] = 4;

    EXPECT(ApplyPokemonTraining(&mon, &training));
    EXPECT(GetMonData(&mon, MON_DATA_HYPER_TRAINED_ATK));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_ATK_IV), 0);
    EXPECT(!GetMonData(&mon, MON_DATA_HYPER_TRAINED_SPEED));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_SPEED_IV), 4);
}

TEST("Training: reject out-of-range IVs before applying any edits")
{
    struct Pokemon mon;
    struct PokemonTraining training;
    CreateMonWithIVs(&mon, SPECIES_PIKACHU, 50, 0, OTID_STRUCT_PLAYER_ID, 0);
    struct Pokemon before = mon;
    ReadPokemonTraining(&mon, &training);
    training.ivs[STAT_HP] = MAX_PER_STAT_IVS;
    training.ivs[STAT_SPDEF] = MAX_PER_STAT_IVS + 1;
    training.nature = NATURE_JOLLY;

    EXPECT(!ApplyPokemonTraining(&mon, &training));
    EXPECT_EQ(memcmp(&mon, &before, sizeof(mon)), 0);
}

TEST("Training: empty slots and Eggs cannot be edited")
{
    struct Pokemon mon = {0};
    struct PokemonTraining training = {0};
    bool8 egg = TRUE;
    EXPECT(!ApplyPokemonTraining(&mon, &training));
    CreateMonWithIVs(&mon, SPECIES_PIKACHU, 5, 0, OTID_STRUCT_PLAYER_ID, 0);
    SetMonData(&mon, MON_DATA_IS_EGG, &egg);
    EXPECT(!ApplyPokemonTraining(&mon, &training));
}

TEST("Training: compatible tutor moves are available without the old unlock")
{
    struct Pokemon mon;
    CreateMonWithIVs(&mon, SPECIES_PIKACHU, 5, 0, OTID_STRUCT_PLAYER_ID, 0);
    FlagClear(FLAG_TUTOR_MOVES_UNLOCKED);
    FlagClear(FLAG_EGG_MOVES_UNLOCKED);
    EXPECT(CheckRelearnerStateFlag(MOVE_RELEARNER_TUTOR_MOVES));
    EXPECT(CanBoxMonRelearnMoves(&mon.box, MOVE_RELEARNER_TUTOR_MOVES));
    EXPECT(!CheckRelearnerStateFlag(MOVE_RELEARNER_EGG_MOVES));
}
