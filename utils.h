#ifndef UTILS_H
#define UTILS_H
/**
 *Importing main libraries
 */
#include "types.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * Structure containing all the Gameplay elements
 * Gameplay conditions are initialized in the utils.c
 */
typedef struct Gameplay {
  i32 Default_castaway_number;
  i32 Default_castaway_health;
  i32 days;
  i32 Food;
  i32 Water;
  i32 Wood;
  i32 Rope;
  b8 Cistern;
  b8 Fishing_rod;
  b8 Spring;
  b8 Lighthouse_key;
  b8 Lighthouse_oil;
  b8 Lighthouse_lens;
  b8 Reveal_final;
  b8 Reveal_map;
} Gameplay;

Gameplay *InitializeGameplay(void);
#endif
