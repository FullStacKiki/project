#ifndef GAME_H
#define GAME_H
#include "team.h"
#include "types.h"
#include "utils.h"
#include <stdio.h>

void clear_screen() { printf("\033[2J\033[H"); }
void cheat_menu(Gameplay *Settings) {
  b8 menu = true;
  while (menu) {
    i32 option = 0;
    clear_screen();
    printf("Cheat Menu\n");
    printf(">>CASTAWAY SETTINGS\n");
    printf("[1] Castaway health: %d\n", Settings->Default_castaway_health);
    printf("[2] Castaway number: %d\n\n", Settings->Default_castaway_number);
    printf(">>RESOURCES\n");
    printf("[3] Food : %d\n", Settings->Food);
    printf("[4] Water : %d\n", Settings->Water);
    printf("[5] Wood : %d\n", Settings->Wood);
    printf("[6] Rope : %d\n\n", Settings->Rope);
    printf(">>GAME SETTINGS\n");
    if (Settings->Reveal_map == 0) {
      printf("[7] Reveal Map: false\n");
    } else {
      printf("[7] Reveal Map : true\n");
    }
    if (Settings->Reveal_final == 0) {
      printf("[8] Reveal Final: false\n");
    } else {
      printf("[8] Reveal Final: true\n");
    }
    printf("[9] Back to main menu\n");
    printf("\n");
    printf("Select one of the options above: ");
    scanf("%d", &option);
    switch (option) {
    case 1: {
      clear_screen();
      printf("Insert new health stat: ");
      scanf("%d", &Settings->Default_castaway_health);
      break;
    }
    case 2: {
      clear_screen();
      printf("Insert amount of castways: ");
      scanf("%d", &Settings->Default_castaway_number);
      break;
    }
    case 3: {
      clear_screen();
      printf("Insert amount of food: ");
      scanf("%d", &Settings->Food);
      break;
    }
    case 4: {
      clear_screen();
      printf("Insert amount of water");
      scanf("%d", &Settings->Water);
      break;
    }
    case 5: {
      clear_screen();
      printf("Insert amount of wood: ");
      scanf("%d", &Settings->Wood);
      break;
    }
    case 6: {
      clear_screen();
      printf("Insert amount of rope: ");
      scanf("%d", &Settings->Rope);
      break;
    }
    case 7: {
      i32 temp = 0;
      clear_screen();
      printf("Press [1] to enable or [0] to "
             "disable: ");
      if (scanf("%d", &temp) == 1) {
        Settings->Reveal_map = temp;
      }
      break;
    }
    case 8: {
      i32 temp = 0;
      clear_screen();
      printf("Press [1] to enable or [0] to "
             "disable: ");
      if (scanf("%d", &temp) == 1) {
        Settings->Reveal_final = temp;
      }
      break;
    }
    case 9: {
      menu = false;
    }
    }
  }
}

void game(Gameplay *Settings) {
  b8 game = true;
  i32 choice = 0;
  i32 steps = 0;
  i32 selected_castaway = 0;
  while (game) {
    clear_screen();
    printf("Day %d of 30 | ", Settings->days);
    printf("Castways Alive: %d | ", Settings->Default_castaway_number);
    printf("Food %d | ", Settings->Food);
    printf("Water %d | ", Settings->Water);
    printf("Wood %d | ", Settings->Wood);
    printf("Rope %d \n", Settings->Rope);
    printf("Key items found: ");
    if (Settings->Lighthouse_oil) {
      printf(" Lighthouse Oil ");
    } else if (Settings->Lighthouse_lens) {
      printf(" Lighthouse Lens ");
    } else if (Settings->Lighthouse_key) {
      printf(" Lighthouse Key ");
    }
    printf("\nCamp Menu \n");
    printf("[1] Go on an expedition \n");
    printf("[2] Gather nearby resources \n");
    printf("[3] Rest \n");
    printf("[4] Storehouse and Team \n");
    printf("[5] Workshop \n");
    printf("[6] Quit \n");
    printf("Select one of the menu options: ");
    scanf("%d", &choice);
  }
}
#endif
