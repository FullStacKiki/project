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

void gathering(Gameplay *Settings, Team *head) {
  u8 exit = 0;
  b8 storehouse = true;
  while (storehouse) {
    printf("=== STOREHOUSE & TEAM ===\n");
    printf("\nTeam: \n");
    for (Team *curr = head; curr != NULL; curr = curr->next) {
      printf("  Castaway %d: %d/%d \n", curr->Castaway_Id,
             curr->Castaway_health, Settings->Default_castaway_health);
    }
    printf("\nRESOURCES: Food %d | Water %d | Wood "
           "%d | Rope %d  \n",
           Settings->Food, Settings->Water, Settings->Wood, Settings->Rope);
    printf("Key Items: ");
    if (Settings->Lighthouse_oil == 0) {
      printf("[] Oil, ");
    } else if (Settings->Lighthouse_oil == 1) {
      printf("[\u2714] Oil, ");
    }
    if (Settings->Lighthouse_lens == 0) {
      printf("[] Lens, ");
    } else if (Settings->Lighthouse_lens == 1) {
      printf("[\u2714] Lens, ");
    }
    if (Settings->Lighthouse_key == 0) {
      printf("[] Key ");
    } else if (Settings->Lighthouse_key == 1) {
      printf("[\u2714] Key");
    }
    printf("\n");
    printf("Tools: ");
    if (Settings->Fishing_rod == 0) {
      printf("[] Fishing Net, ");
    } else if (Settings->Fishing_rod == 1) {
      printf("[\u2714] Fishing Net, ");
    }
    if (Settings->Cistern == 0) {
      printf("[] Cistern ");
    } else if (Settings->Cistern == 1) {
      printf("[\u2714] Cistern ");
    }
    printf("\n");
    printf("Press any key to go back... ");
    scanf(" %c", &exit);
    storehouse = false;
    clear_screen();
  }
}

void game(Gameplay *Settings, Team *head) {
  b8 game = true;
  i32 choice = 0;
  i32 steps = 0;
  i32 selected_castaway = 0;
  head = InitializeTeam(Settings);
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
    if (choice == 1) {
      clear_screen();
    } else if (choice == 4) {
      clear_screen();
      gathering(Settings, head);
    }
  }
}
#endif
