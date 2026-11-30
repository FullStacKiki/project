#ifndef TEAM_H
#define TEAM_H
/**
 *Importing basic libraries for Struct
 */
#include "types.h"
#include "utils.h"
#include <stdio.h>

/**
 * Implementation of the Team using a Linked List,
 * since players can join (e.g Surivors in the beach)
 * or can leave iff they die
 */
typedef struct Team {
  i8 Castaway_Id;
  b8 Alive;
  i8 Castaway_health;
  struct Team *next;
} Team;

Team *InitializeTeam(Gameplay *Settings);
void RemoveCastaway(Gameplay *Settings, Team *head, i32 Expedition_Castaway);
void AddCastaway(Gameplay *Settings, Team *head);
#endif
