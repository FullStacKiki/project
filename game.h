#include "team.h"
#include "types.h"
#include "utils.h"
/**
 *Declaring Constants for the gathering function
*/ 
#define GATHER_WOOD 2
#define GATHER_FOOD 2
#define GATHER_WATER 2
/**
 *Declaring functions in the game.c
*/ 
void clear_screen();
void cheat_menu(Gameplay *Settings, Team *head);
void game(Gameplay *Settings, Team *head);
void rest(Gameplay *Settings, Team *head);
void storehouse(Gameplay *Settings, Team *head);
void evening(Gameplay *Settings, Team *head);
