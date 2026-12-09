// Modified: include guard moved to game.h, game.c now includes game.h
#include "game.h"
#include "team.h"
#include "types.h"
#include "utils.h"
#include <stdio.h>

void clear_screen() { printf("\033[2J\033[H"); }
// Modified: discards invalid input so scanf("%d") doesn't loop forever
void clear_input() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF) {
  }
}
// Modified: added Team *head so it matches the declaration in game.h
void cheat_menu(Gameplay *Settings, Team *head) {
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
    if (scanf("%d", &option) != 1) { // Modified: invalid input check
      clear_input();
      continue;
    }
    switch (option) {
    case 1: {
      clear_screen();
      printf("Insert new health stat: ");
      if (scanf("%d", &Settings->Default_castaway_health) != 1) { // Modified: invalid input check
        clear_input();
      }
      break;
    }
    case 2: {
      clear_screen();
      printf("Insert amount of castways: ");
      if (scanf("%d", &Settings->Default_castaway_number) != 1) { // Modified: invalid input check
        clear_input();
      }
      break;
    }
    case 3: {
      clear_screen();
      printf("Insert amount of food: ");
      if (scanf("%d", &Settings->Food) != 1) { // Modified: invalid input check
        clear_input();
      }
      break;
    }
    case 4: {
      clear_screen();
      printf("Insert amount of water");
      if (scanf("%d", &Settings->Water) != 1) { // Modified: invalid input check
        clear_input();
      }
      break;
    }
    case 5: {
      clear_screen();
      printf("Insert amount of wood: ");
      if (scanf("%d", &Settings->Wood) != 1) { // Modified: invalid input check
        clear_input();
      }
      break;
    }
    case 6: {
      clear_screen();
      printf("Insert amount of rope: ");
      if (scanf("%d", &Settings->Rope) != 1) { // Modified: invalid input check
        clear_input();
      }
      break;
    }
    case 7: {
      i32 temp = 0;
      clear_screen();
      printf("Press [1] to enable or [0] to "
             "disable: ");
      if (scanf("%d", &temp) == 1) {
        Settings->Reveal_map = temp;
      } else { // Modified: invalid input check
        clear_input();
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
      } else { // Modified: invalid input check
        clear_input();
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
  printf("========== EVENING ==========\n");
  printf("The sun set on Day %d \n", Settings->days);
  i32 i = 1;
  printf("\n");
  for (Team *curr = head; curr != NULL; curr = curr->next) {
    if (curr->Castaway_health > 0) {
      if (Settings->Food == 0 && Settings->Water == 0) {
        curr->Castaway_health = curr->Castaway_health - 4;
        if (curr->Castaway_health <= 0) { // Modified: <= 0, health can go negative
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
        Settings->Food = Settings->Food - 1;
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
        Settings->Water = Settings->Water - 1;
        if (curr->Castaway_health <= 0) { // Modified: <= 0, health can go negative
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
        Settings->Food = Settings->Food - 1;
        Settings->Water = Settings->Water - 1;
        printf("  Castaway %d eats and drinks \n", curr->Castaway_Id);
      }
      // Modified: mark the castaway as dead
      if (curr->Castaway_health <= 0) {
        curr->Castaway_health = 0;
        curr->Alive = false;
      }
    }
  }
  printf("\n");
  if (Settings->Fishing_rod == 1) {
    Settings->Food = Settings->Food + 1;
    printf("Fishing Net: +1 food \n");
  } else if (Settings->Fishing_rod == 0) {
    printf("Fishing Net not achieved yet! \n");
  }
  if (Settings->Cistern == 1) {
    Settings->Water = Settings->Water + 1;
    printf("Cistern: +1 water \n");
  } else if (Settings->Cistern == 0) {
    printf("Cistern not achieved yet! \n");
  }
  printf("\n");
  printf("Storehouse: %d Food | %d Water \n", Settings->Food, Settings->Water);
  printf("Press any key to enter Day %d ...", Settings->days + 1);
  scanf(" %c", &option);
  Settings->days = Settings->days + 1;
  clear_screen();
}

void rest(Gameplay *Settings, Team *head) {
  clear_screen();
  u8 option = 0;
  printf("======== REST ========= \n");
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

void gathering(Gameplay *Settings, Team *head) {
  i32 tempfood = Settings->Food;
  i32 tempwater = Settings->Water;
  i32 tempwood = Settings->Wood;
  u8 option = 0;
  printf("============ GATHERING ============\n");
  printf("The team searches around the camp... \n\n");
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
          Settings->Wood = Settings->Wood + 2;
          printf("  Castaway %d, rolled %d: +2 wood \n", curr->Castaway_Id,
                 diceRolled);
        } else if (diceRolled == 3) {
          Settings->Food = Settings->Food + 2;
          printf("  Castaway %d, rolled %d: +2 food \n", curr->Castaway_Id,
                 diceRolled);
        } else if (diceRolled == 4) {
          Settings->Water = Settings->Water + 2;
          printf("  Castaway %d, rolled %d: +2 water \n", curr->Castaway_Id,
                 diceRolled);
        } else if (diceRolled == 5) {
          Settings->Food = Settings->Food + 1;
          Settings->Water = Settings->Water + 1;
          printf("  Castaway %d, rolled %d: +1 water, +1 food \n",
                 curr->Castaway_Id, diceRolled);
        } else if (diceRolled == 6) {
          Settings->Food = Settings->Food + 2;
          Settings->Water = Settings->Water + 2;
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

void game(Gameplay *Settings, Team *head) {
  b8 game = true;
  i32 choice = 0;
  i32 steps = 0;
  i32 selected_castaway = 0;
  head = InitializeTeam(Settings);
  // Modified: island map generated once per game
  char mapa[MAP_SIZE][MAP_SIZE];
  int visto[MAP_SIZE][MAP_SIZE];
  generar_mapa(mapa, visto);
  // Modified: apply the reveal cheats
  if (Settings->Reveal_map) {
    revelar_todo(visto);
  }
  if (Settings->Reveal_final) {
    revelar_faro(mapa, visto);
  }
  while (game) {
    clear_screen();
    printf("Day %d of 30 | ", Settings->days);
    // Modified: count the castaways that are still alive
    i32 alive = 0;
    for (Team *curr = head; curr != NULL; curr = curr->next) {
      if (curr->Alive) {
        alive++;
      }
    }
    printf("Castways Alive: %d | ", alive);
    printf("Food %d | ", Settings->Food);
    printf("Water %d | ", Settings->Water);
    printf("Wood %d | ", Settings->Wood);
    printf("Rope %d \n", Settings->Rope);
    printf("Key items found: ");
    // Modified: separate ifs so all found items are shown, with a tick
    if (Settings->Lighthouse_oil) {
      printf(" [✔] Lighthouse Oil ");
    }
    if (Settings->Lighthouse_lens) {
      printf(" [✔] Lighthouse Lens ");
    }
    if (Settings->Lighthouse_key) {
      printf(" [✔] Lighthouse Key ");
    }
    printf("\nCamp Menu \n");
    printf("[1] Go on an expedition \n");
    printf("[2] Gather nearby resources \n");
    printf("[3] Rest \n");
    printf("[4] Storehouse and Team \n");
    printf("[5] Workshop \n");
    printf("[6] Quit \n");
    printf("Select one of the menu options: ");
    if (scanf("%d", &choice) != 1) { // Modified: invalid input check
      clear_input();
      continue;
    }
    if (choice == 1) {
      clear_screen();
      expedition(Settings, head, mapa, visto); // Modified: connected the expedition
    } else if (choice == 2) {
      clear_screen();
      gathering(Settings, head);
    } else if (choice == 3) {
      clear_screen();
      rest(Settings, head);
    } else if (choice == 4) {
      clear_screen();
      storehouse(Settings, head);
    } else if (choice == 5) { // Modified: connected the Workshop option
      clear_screen();
      Workshop(Settings, head);
    } else if (choice == 6) {
      game = false;
    }
  }
}

// Modified: added Workshop
/**
 * Workshop: craft items using the team's resources.
 * Returns 1 if something was crafted, 0 otherwise.
 */
i32 Workshop(Gameplay *Settings, Team *head) {
  i32 option;
  printf("========= WORKSHOP ==========\n");
  printf("[1] Rope   - 2 Wood\n");
  printf("[2] Herbal infusion - 2 Food\n");
  printf("[3] Fishing Net - 2 Wood, 2 Rope\n");
  printf("[4] Cistern - 4 Wood, 1 Rope\n");
  printf("Select one of the options above: ");
  if (scanf("%d", &option) != 1) { // Modified: invalid input check
    clear_input();
    return 0;
  }

  if (option == 1) {
    if (Settings->Wood >= ROPE_WOOD) {
      Settings->Wood -= ROPE_WOOD;
      Settings->Rope++;
      printf("You crafted a rope!\n");
      return 1;
    }
    printf("Not enough wood to craft a rope.\n");
    return 0;
  }

  if (option == 2) {
    if (Settings->Food < INFUSION_FOOD) {
      printf("Not enough resources.\n");
      return 0;
    }
    i32 id;
    printf("Which castaway (number)? ");
    if (scanf("%d", &id) != 1) { // Modified: invalid input check
      clear_input();
      return 0;
    }

    Team *t = head;
    while (t != NULL && !(t->Castaway_Id == id && t->Alive)) {
      t = t->next;
    }
    if (t == NULL) {
      printf("That castaway doesn't exist.\n");
      return 0;
    }

    Settings->Food -= INFUSION_FOOD;
    i32 heal = RollingDice();
    i32 before = t->Castaway_health;
    t->Castaway_health += heal;
    if (t->Castaway_health > MAX_CASTAWAY_HEALTH) {
      t->Castaway_health = MAX_CASTAWAY_HEALTH;
    }
    printf("You crafted a herbal infusion! Castaway %d: health %d -> %d.\n",
           id, before, t->Castaway_health);
    return 1;
  }

  if (option == 3) {
    if (Settings->Fishing_rod) {
      printf("Already built.\n");
      return 0;
    }
    if (Settings->Wood < NET_WOOD || Settings->Rope < NET_ROPE) {
      printf("Not enough resources.\n");
      return 0;
    }
    Settings->Wood -= NET_WOOD;
    Settings->Rope -= NET_ROPE;
    Settings->Fishing_rod = 1;
    printf("You crafted a fishing net!\n");
    return 1;
  }

  if (option == 4) {
    if (Settings->Cistern) {
      printf("Already built.\n");
      return 0;
    }
    if (Settings->Wood < CISTERN_WOOD || Settings->Rope < CISTERN_ROPE) {
      printf("Not enough resources.\n");
      return 0;
    }
    Settings->Wood -= CISTERN_WOOD;
    Settings->Rope -= CISTERN_ROPE;
    Settings->Cistern = 1;
    printf("You crafted a cistern!\n");
    return 1;
  }

  return 0;
}

// Modified: added expedition (map + events)
static void press_key() {
  char key;
  printf("Press any key to continue ");
  scanf(" %c", &key);
}

void expedition(Gameplay *Settings, Team *head, char mapa[MAP_SIZE][MAP_SIZE],
                int visto[MAP_SIZE][MAP_SIZE]) {
  clear_screen();
  i32 id;
  for(Team *curr = head; curr != NULL; curr = curr->next){
    if(curr->Castaway_health > 0){
      printf("Castaway %d: health (%d)\n", curr->Castaway_Id, curr->Castaway_health);
    }
  }
  printf("Which castaway goes on the expedition? ");
  if (scanf("%d", &id) != 1) { // Modified: invalid input check
    clear_input();
    id = 0;
  }
  Team *castaway = head;
  while (castaway != NULL && !(castaway->Castaway_Id == id && castaway->Alive)) {
    castaway = castaway->next;
  }
  if (castaway == NULL) {
    printf("That castaway doesn't exist.\n");
    press_key();
    return;
  }

  i32 fila = MAP_SIZE / 2;
  i32 col = MAP_SIZE / 2;
  i32 pasos = MAX_STEPS;
  b8 on_expedition = true;
  b8 redraw = true; // false: keep the last message on screen, no pause

  while (pasos > 0 && on_expedition) {
    if (redraw) {
      mostrar_mapa(mapa, visto, fila, col, Settings->days, pasos,
                   castaway->Castaway_Id, castaway->Castaway_health);
    }
    redraw = true;
    char dir;
    printf("Move: [w] up [s] down [a] left [d] right [q] back to camp: ");
    if (scanf(" %c", &dir) != 1) {
      break;
    }

    i32 nf = fila;
    i32 nc = col;
    if (dir == 'w') {
      nf--;
    } else if (dir == 's') {
      nf++;
    } else if (dir == 'a') {
      nc--;
    } else if (dir == 'd') {
      nc++;
    } else if (dir == 'q') {
      break;
    } else {
      redraw = false;
      continue;
    }
    if (nf < 0 || nf >= MAP_SIZE || nc < 0 || nc >= MAP_SIZE) {
      printf("You can't go outside the island.\n");
      redraw = false;
      continue;
    }

    fila = nf;
    col = nc;
    pasos--;
    if (visto[fila][col] == VISITED) {
      continue;
    }

    visto[fila][col] = REVEALED;
    mostrar_mapa(mapa, visto, fila, col, Settings->days, pasos,
                 castaway->Castaway_Id, castaway->Castaway_health);
    switch (mapa[fila][col]) {
    case BEACH:
      beach(Settings, head, castaway, &on_expedition);
      break;
    case FOREST:
      forest(Settings, head, castaway, &on_expedition);
      break;
    case SWAMP:
      swamp(Settings, head, castaway, &on_expedition);
      break;
    case SHIPWRECK:
      shiprwreck(Settings, head, castaway, &on_expedition);
      break;
    case CAVE:
      Coral_Cave(Settings, head, castaway, &on_expedition);
      break;
    case DEN:
      Jaguar_Den(Settings, head, castaway, &on_expedition);
      break;
    case HILL:
      revelar_colina(visto, fila, col);
      printf("From the top of the hill you can see the surroundings.\n");
      break;
    case PATH:
      revelar_caminos(mapa, visto, fila, col);
      printf("You follow the path and discover where it leads.\n");
      break;
    case SPRING:
      printf("You found a spring.\n");
      break;
    case LIGHTHOUSE:
      printf("You found the lighthouse.\n");
      break;
    }
    visto[fila][col] = VISITED;
    // Cave, Den and Shipwreck stay open until the item is found
    if ((mapa[fila][col] == CAVE && !Settings->Lighthouse_lens) ||
        (mapa[fila][col] == DEN && !Settings->Lighthouse_key) ||
        (mapa[fila][col] == SHIPWRECK && !Settings->Lighthouse_oil)) {
      visto[fila][col] = REVEALED;
    }
    if (on_expedition) {
      printf("Health %d | %d steps left\n", castaway->Castaway_health, pasos);
    }
    redraw = false;
  }

  if (on_expedition) {
    printf("Castaway %d returns to the camp.\n", castaway->Castaway_Id);
  }
  press_key();
  evening(Settings, head);
}
