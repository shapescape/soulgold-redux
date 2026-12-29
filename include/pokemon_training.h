#ifndef GUARD_POKEMON_TRAINING_H
#define GUARD_POKEMON_TRAINING_H

#include "pokemon.h"

struct PokemonTraining
{
    u8 evs[NUM_STATS];
    u8 ivs[NUM_STATS];
    u8 nature;
};

bool32 CanEditPokemonTraining(struct Pokemon *mon);
void ReadPokemonTraining(struct Pokemon *mon, struct PokemonTraining *training);
u32 GetPokemonTrainingEVTotal(const struct PokemonTraining *training);
bool32 ApplyPokemonTraining(struct Pokemon *mon, const struct PokemonTraining *training);
bool32 TryTrainPokemonLevel(struct Pokemon *mon);

#endif
