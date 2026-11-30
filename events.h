#ifndef EVENTS_H
#define EVENTS_H
/**
 * Including libraries needed for the
 * development of other functions
 */
#include "team.h"
#include "types.h"
#include "utils.h"
#include <stdbool.h>
#include <time.h>
/**
 *Declaring all functions of the other file
 */
i32 RollingDice();
void beach(Gameplay *Settings, Team *head, Team *Expedition_Castaway,
           b8 *expedition);
void forest(Gameplay *Settings, Team *head, Team *Expedition_Castaway,
            b8 *expedition);
void swamp(Gameplay *Settings, Team *head, Team *Expedition_Castaway,
           b8 *expedition);
void shiprwreck(Gameplay *Settings, Team *head, Team *Expedition_Castaway,
                b8 *expedition);
b8 tribonacci_sequence(i32 FibonacciInt);
void Jaguar_Den(Gameplay *Settings, Team *head, Team *Expedition_Castaway,
                b8 *expedition);
void Coral_Cave(Gameplay *Settings, Team *head, Team *Expedition_Castaway,
                b8 *expedition);
#endif