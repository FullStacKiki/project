/**
 *Importing necessary libraries
 */
#include "game.h"
#include "team.h"
#include "types.h"
#include "utils.h"
#include <stdio.h>
#include <time.h>
#include <unistd.h>
/**
 * Defining the constant of the cheat menu
 */
const u8 sos[] = "...---...";
/**
 * Clearing buff terminal function
 */
void credit() { printf("Hello\n"); }
/**
 *Implementation of the menu
 */
i32 menu() {
  /**
   * Defining a bool type variable called cheats, if cheats is true then
   * I can access the cheat menu;
   * I create a counter that increment if the option[0] match sos[t],
   * if the they match then I move the index of the Sos sequence to be the next
   * digit
   */
  b8 cheats = false;
  i32 counts = 0;
  i32 t = 0;
  i32 gamecount = 0;
  srand(time(NULL));
  /**
   * Creating the an array that contains all the chars [max 32 char]
   */
  u8 option[32];
  while (1) {
    clear_screen();
    /**
     * Main Menu with scanf of the option
     */
    printf("Main Menu\n");
    if (gamecount == 1) {
      printf("[1] Continue Game\n");
      printf("[2] New Game\n");
      printf("[3] Credits");
    } else {
      printf("[1] New Game\n");
      printf("[2] Credits\n");
    }
    if (cheats && gamecount == 0) {
      printf("[3] Cheat Menu\n");
      printf("[4] Quit\n");
    } else if (cheats && gamecount == 1) {
      printf("[4] Cheat Menu\n");
      printf("[5] Quit\n");
    } else {
      printf("[3] Quit\n");
    }
    printf("Select one option: ");
    scanf("%31s", option);
    /**
     * Condition to increase the counter and move the index of sos
     * In case they are not equal we reset the counter and the index
     */
    if (option[0] == sos[t]) {
      counts++;
      t++;
    }
    /**
     * If there is a mismatch then the counter resets to zero as well as the
     * index
     */
    else {
      counts = 0;
      t = 0;
    }
    if (counts == 9) {
      cheats = true;
    }
    if (gamecount == 0) {
      if (option[0] == '1') {
        clear_screen();
        Gameplay *Settings = InitializeGameplay();
        Team *head = NULL;
        game(Settings, head, &gamecount);
      } else if (option[0] == '2') {
        clear_screen();
        credit();
      }
      if (cheats) {
        if (option[0] == '3') {
          Gameplay *Settings = InitializeGameplay();
          Team *head = NULL;
          clear_screen();
          cheat_menu(Settings, head);
        } else if (option[0] == '4') {
          clear_screen();
          return 0;
        }
      } else {
        if (option[0] == '3') {
          clear_screen();
          cheat_menu();
          return 0;
        }
      }
    } else if (gamecount == 1) {
      if (option[0] == '1') {
        clear_screen();
        game(Settings, head, gamecount);
      } else if (option[0] == '2') {
        clear_screen();
        Gameplay *Settings = InitializeGameplay();
        Team *head = NULL;
        game(Settings, head, &gamecount);
      } else if (option[0] == '3') {
        clear_screen();
        credit();
      }
      if (cheats) {
        if (option[0] == '4') {
          Gameplay *Settings = InitializeGameplay();
          Team *head = NULL;
          clear_screen();
          cheat_menu(Settings, head);
        } else if (option[0] == '5') {
          clear_screen();
          return 0;
        }
      } else {
        if (option[0] == '4') {
          clear_screen();
          cheat_menu();
          return 0;
        }
      }
    }
    /**
     * Checking whether the cheats ar enabled
     */
  }
}
int main() {
  /**
   * Initializing Settings value and head in the linked list
   */
  menu();
  return 0;
}
