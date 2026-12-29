#include "global.h"
#include "achievements.h"
#include "caps.h"
#include "pokemon_training.h"

bool32 CanEditPokemonTraining(struct Pokemon *mon)
{
    return GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
        && !GetMonData(mon, MON_DATA_IS_EGG)
        && !GetMonData(mon, MON_DATA_SANITY_IS_BAD_EGG);
}

void ReadPokemonTraining(struct Pokemon *mon, struct PokemonTraining *training)
{
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        training->evs[stat] = GetMonData(mon, MON_DATA_HP_EV + stat);
        training->ivs[stat] = GetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat)
            ? MAX_PER_STAT_IVS : GetMonData(mon, MON_DATA_HP_IV + stat);
    }
    training->nature = GetMonData(mon, MON_DATA_HIDDEN_NATURE);
}

u32 GetPokemonTrainingEVTotal(const struct PokemonTraining *training)
{
    u32 total = 0;
    for (u32 stat = 0; stat < NUM_STATS; stat++)
        total += training->evs[stat];
    return total;
}

bool32 ApplyPokemonTraining(struct Pokemon *mon, const struct PokemonTraining *training)
{
    struct PokemonTraining old;
    bool32 increased = FALSE;
    const u32 cap = min(GetCurrentEVCap(), MAX_TOTAL_EVS);

    if (!CanEditPokemonTraining(mon) || training->nature >= NUM_NATURES)
        return FALSE;

    ReadPokemonTraining(mon, &old);
    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        if (training->ivs[stat] > MAX_PER_STAT_IVS)
            return FALSE;
        if (training->evs[stat] <= old.evs[stat])
            continue;
        if (training->evs[stat] > MAX_PER_STAT_EVS)
            return FALSE;
        increased = TRUE;
    }

    // A legacy spread above the current cap can be kept or reduced.
    if (increased && GetPokemonTrainingEVTotal(training) > cap)
        return FALSE;

    for (u32 stat = 0; stat < NUM_STATS; stat++)
    {
        SetMonData(mon, MON_DATA_HP_EV + stat, &training->evs[stat]);
        if (training->ivs[stat] != old.ivs[stat])
        {
            const u8 hyperTrained = FALSE;
            SetMonData(mon, MON_DATA_HP_IV + stat, &training->ivs[stat]);
            SetMonData(mon, MON_DATA_HYPER_TRAINED_HP + stat, &hyperTrained);
        }
    }
    SetMonData(mon, MON_DATA_HIDDEN_NATURE, &training->nature);
    CalculateMonStats(mon);
    return TRUE;
}

bool32 TryTrainPokemonLevel(struct Pokemon *mon)
{
    if (!CanEditPokemonTraining(mon))
        return FALSE;

    u32 exp = GetRareCandyTargetExp(mon, 1);
    if (exp == 0)
        return FALSE;

    SetMonData(mon, MON_DATA_EXP, &exp);
    CalculateMonStats(mon);
    if (GetMonData(mon, MON_DATA_LEVEL) == MAX_LEVEL)
        Achievement_Unlock(ACH_PEAK_OF_POWER);
    return TRUE;
}
