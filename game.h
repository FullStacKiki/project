// Modified: include guard moved here from game.c
#ifndef GAME_H
#define GAME_H
#include "team.h"
#include "types.h"
#include "utils.h"
// Modified: events.h needed by Workshop (RollingDice)
#include "events.h"
// Modified: map.h needed by the expedition
#include "map.h"

// Modified: Workshop constants and declaration
#define ROPE_WOOD 2
#define INFUSION_FOOD 2
#define NET_WOOD 2
#define NET_ROPE 2
#define CISTERN_WOOD 4
#define CISTERN_ROPE 1
#define MAX_CASTAWAY_HEALTH 10

void clear_screen();
void clear_input(); // Modified: used by game.c and events.c
void cheat_menu(Gameplay *Settings, Team *head);
void game(Gameplay *Settings, Team *head);
i32 Workshop(Gameplay *Settings, Team *head);
void expedition(Gameplay *Settings, Team *head, char mapa[MAP_SIZE][MAP_SIZE],
                int visto[MAP_SIZE][MAP_SIZE]);
#endif
