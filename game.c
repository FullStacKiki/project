#ifndef GAME_H
#define GAME_H
#include "game.h"
#include "team.h"
#include "types.h"
#include "utils.h"
#include <stdio.h>

void clear_screen() { printf("\033[2J\033[H"); }
/**
 * Implementation of the cheat menu
 */
void cheat_menu(Gameplay *Settings, Team *head) {
  b8 menu = true;
  while (menu) {
    i32 option = 0;
    clear_screen();
    printf("========== CHEATS MENU ===========");
    printf("In this settings page you're allowed to change some game "
           "settings.\n Once you start the game they'll be applied. \n\n");
    printf("CASTAWAY SETTINGS\n");
    printf(" [1] Castaway health: %d\n", Settings->Default_castaway_health);
    printf(" [2] Castaway number: %d\n\n", Settings->Default_castaway_number);
    printf("RESOURCES\n");
    printf(" [3] Food : %d\n", Settings->Food);
    printf(" [4] Water : %d\n", Settings->Water);
    printf(" [5] Wood : %d\n", Settings->Wood);
    printf(" [6] Rope : %d\n\n", Settings->Rope);
    printf("GAME SETTINGS\n");
    if (Settings->Reveal_map == 0) {
      printf(" [7] Reveal Map: false\n");
    } else {
      printf(" [7] Reveal Map : true\n");
    }
    if (Settings->Reveal_final == 0) {
      printf(" [8] Reveal Final: false\n");
    } else {
      printf(" [8] Reveal Final: true\n");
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
void evening(Gameplay *Settings, Team *head) {
  u8 option = 0;
  clear_screen();
  printf("============ EVENING ============\n");
  printf("The sun set on Day %d \n", Settings->days);
  i32 i = 1;
  printf("\n");
  for (Team *curr = head; curr != NULL; curr = curr->next) {
    if (curr->Castaway_health > 0) {
      if (Settings->Food == 0 && Settings->Water == 0) {
        curr->Castaway_health = curr->Castaway_health - 4;
        if (curr->Castaway_health == 0) {
          curr->Castaway_health = 0;
          printf("  Castaway %d did not survived the night \n",
                 curr->Castaway_Id);
        } else {
          printf("  Castaway %d has nothing to eat and to drink, health "
                 "(%d -> "
                 "%d) \n",
                 curr->Castaway_Id, curr->Castaway_health + 4,
                 curr->Castaway_health);
        }

      } else if (Settings->Water == 0) {
        curr->Castaway_health = curr->Castaway_health - 2;
        Settings->Food--;
        if (Settings->Food < 0) {
          Settings->Food = 0;
        }
        if (curr->Castaway_health <= 0) {
          printf("  Castaway %d did not survived the night \n",
                 curr->Castaway_Id);
        } else {
          printf("  Castaway %d eats, but there's no water, health (%d -> "
                 "%d)\n",
                 curr->Castaway_Id, curr->Castaway_health + 2,
                 curr->Castaway_health);
        }
      } else if (Settings->Food == 0) {
        curr->Castaway_health = curr->Castaway_health - 2;
        Settings->Water--;
        if (curr->Castaway_health == 0) {
          printf("  Castaway %d did not survived the night\n",
                 curr->Castaway_Id);
        } else {
          printf("  Castaway %d drinks, but there's no more food, health "
                 "(%d -> "
                 "%d)\n",
                 curr->Castaway_Id, curr->Castaway_health + 2,
                 curr->Castaway_health);
        }
      } else {
        Settings->Food--;
        Settings->Water--;
        printf("  Castaway %d eats and drinks \n", curr->Castaway_Id);
      }
    }
  }
  printf("\n");
  if (Settings->Fishing_rod == 1) {
    Settings->Food++;
    printf("Fishing Net: +1 food \n");
  } else if (Settings->Fishing_rod == 0) {
    printf("Fishing Net not achieved yet! \n");
  }
  if (Settings->Cistern == 1) {
    Settings->Water++;
    printf("Cistern: +1 water \n");
  } else if (Settings->Cistern == 0) {
    printf("Cistern not achieved yet! \n");
  }
  printf("\n");
  printf("Storehouse: %d Food | %d Water \n", Settings->Food, Settings->Water);
  printf("Press any key to enter Day %d ...", Settings->days + 1);
  scanf(" %c", &option);
  Settings->days++;
  clear_screen();
}

void rest(Gameplay *Settings, Team *head) {
  clear_screen();
  u8 option = 0;
  printf("=========== REST ============ \n");
  printf("\n");
  for (Team *curr = head; curr != NULL; curr = curr->next) {
    if (curr->Castaway_health == 10) {
      printf("Castaway %d: %d -> 10 (already full)\n", curr->Castaway_Id,
             curr->Castaway_health);
    } else if (curr->Castaway_health < 10) {
      if ((curr->Castaway_health + 3) >= 10) {
        printf("Castaway %d: %d -> 10 \n", curr->Castaway_Id,
               curr->Castaway_health);
        curr->Castaway_health = 10;
      } else if (curr->Castaway_health > 0) {
        printf("Castaway %d: %d -> %d \n", curr->Castaway_Id,
               curr->Castaway_health, curr->Castaway_health + 3);
        curr->Castaway_health = curr->Castaway_health + 3;
      }
    } else if (curr->Castaway_health == 0) {
      printf("Castaway %d is dead, he cannot be rianimated! \n",
             curr->Castaway_Id);
    }
  }
  printf("\n");
  printf("Press any key to go to the evening...");
  scanf(" %c", &option);
  evening(Settings, head);
}

void storehouse(Gameplay *Settings, Team *head) {
  u8 exit = 0;
  b8 storehouse = true;
  while (storehouse) {
    printf("=========== STOREHOUSE & TEAM ===========\n");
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

void gathering(Gameplay *Settings, Team *head) {
  i32 tempfood = Settings->Food;
  i32 tempwater = Settings->Water;
  i32 tempwood = Settings->Wood;
  u8 option = 0;
  printf("============ GATHERING ============\n");
  printf("The team searches around the camp... \n\n");
  if (Settings->Spring) {
    Settings->Water += 2;
  }
  for (Team *curr = head; curr != NULL; curr = curr->next) {
    if (curr->Castaway_health > 0) {
      i32 diceRolled = (rand() % 6) + 1;
      if (curr->Castaway_health > 3) {
        if (diceRolled == 1) {
          curr->Castaway_health = curr->Castaway_health - 2;
          printf("  Castaway %d, rolled %d: gets hurt, -2 health (%d -> "
                 "%d) \n",
                 curr->Castaway_Id, diceRolled, curr->Castaway_health + 2,
                 curr->Castaway_health);
        } else if (diceRolled == 2) {
          Settings->Wood += GATHER_WOOD;
          printf("  Castaway %d, rolled %d: +2 wood \n", curr->Castaway_Id,
                 diceRolled);
        } else if (diceRolled == 3) {
          Settings->Food += GATHER_FOOD;
          printf("  Castaway %d, rolled %d: +2 food \n", curr->Castaway_Id,
                 diceRolled);
        } else if (diceRolled == 4) {
          Settings->Water += GATHER_WATER;
          printf("  Castaway %d, rolled %d: +2 water \n", curr->Castaway_Id,
                 diceRolled);
        } else if (diceRolled == 5) {
          Settings->Food++;
          Settings->Water++;
          printf("  Castaway %d, rolled %d: +1 water, +1 food \n",
                 curr->Castaway_Id, diceRolled);
        } else if (diceRolled == 6) {
          Settings->Food += GATHER_FOOD;
          Settings->Water += GATHER_WATER;
          printf("  Castaway %d, rolled %d: +2 water, +2 food \n",
                 curr->Castaway_Id, diceRolled);
        }
      } else {
        printf("  Castaway %d is too weak to gather (%d health) \n",
               curr->Castaway_Id, curr->Castaway_health);
      }
    }
  }
  printf("\nTotal: Food +%d | Water +%d | Wood +%d \n",
         Settings->Food - tempfood, Settings->Water - tempwater,
         Settings->Wood - tempwood);
  printf("Press any key to move to the evening ");
  scanf(" %c", &option);
  evening(Settings, head);
}

void game(Gameplay *Settings, Team *head, i32 *gamecount) {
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
    } else if (choice == 2) {
      clear_screen();
      gathering(Settings, head);
    } else if (choice == 3) {
      clear_screen();
      rest(Settings, head);
    } else if (choice == 4) {
      clear_screen();
      storehouse(Settings, head);
    } else if (choice == 6) {
      u8 quit = 0;
      u8 save = 0;
      do {
        printf("Are you sure you want to quit the game [Y/N]: ");
        scanf("%c", &quit);
      } while (quit != 'Y' || quit != 'y' || quit != 'N' || quit != 'n');
      if (quit == 'Y' || quit == 'y') {
        do {
          printf("Do you want to save the game [Y/N]: ");
          scanf("%c", &save);
        } while (save != 'y' || save != 'Y' || save != 'n' || save != 'N');
      }
      if (save == 'N' || save == 'n') {
        free(Team);
        free(Settings);
        game = false;
      } else {
        gamecount++;
        game = false;
      }
    }
  }
}
#endif
