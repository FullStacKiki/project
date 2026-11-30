/* Workshop (Tabla 2). Usa los nombres de Gameplay y Team del equipo:
   al juntar todo se pega dentro de game.c como funcion static.
   Necesita: Gameplay (utils.h), Team (team.h) y RollingDice() (events). */
#include <stdio.h>
#include "workshop.h"

int RollingDice();   /* esta en events */



int Workshop(Gameplay *Settings, Team *head){
    int option;
    printf("=== Workshop ===\n");
    printf("1) Rope   - 2 Wood\n");
    printf("2) Herbal infusion - 2 Food\n");
    printf("3) Fishing Net - 2 Wood, 2 Rope\n");
    printf("4) Cistern - 4 Wood, 1 Rope\n");
    printf("Choose: ");
    scanf("%d", &option);

    if(option==1){
        if(Settings->Wood>=ROPE_WOOD){
            Settings->Wood-=ROPE_WOOD;
            Settings->Rope++;
            printf("You crafted a rope!\n");
            return 1;
        } else {
            printf("Not enough wood to craft a rope.\n");
            return 0;
        }
    }

    if(option==2){
        if(Settings->Food < INFUSION_FOOD){
            printf("Not enough resources.\n");
            return 0;
        } else {
            int id;
            printf("Which castaway (number)? ");
            scanf("%d", &id);

            /* buscar al naufrago vivo con ese numero */
            Team *t = head;
            while(t!=NULL && !(t->Castaway_Id==id && t->Alive)){
                t = t->next;
            }
            if(t==NULL){
                printf("That castaway doesn't exist.\n");
                return 0;
            }

            Settings->Food-=INFUSION_FOOD;
            int heal = RollingDice();   /* recupera hasta 6 (dado) */
            int antes = t->Castaway_health;
            t->Castaway_health += heal;
            if(t->Castaway_health > MAX_CASTAWAY_HEALTH){
                t->Castaway_health = MAX_CASTAWAY_HEALTH;   /* nunca pasa de 10 */
            }
            printf("You crafted a herbal infusion! Castaway %d: health %d -> %d.\n",
                   id, antes, t->Castaway_health);
            return 1;
        }
    }

    if(option==3){
        if(Settings->Fishing_rod){
            printf("Already built. \n");
            return 0;
        }
        if(Settings->Wood < NET_WOOD || Settings->Rope < NET_ROPE){
            printf("Not enough resources.\n");
            return 0;
        } else {
            Settings->Wood-=NET_WOOD;
            Settings->Rope-=NET_ROPE;
            Settings->Fishing_rod=1;
            printf("You crafted a fishing net!\n");
            return 1;
        }
    }


    if(option==4){
        if(Settings->Cistern){
            printf("Already built. \n");
            return 0;
        }
        if(Settings->Wood < CISTERN_WOOD || Settings->Rope < CISTERN_ROPE){
            printf("Not enough resources.\n");
            return 0;
        } else {
            Settings->Wood-=CISTERN_WOOD;
            Settings->Rope-=CISTERN_ROPE;
            Settings->Cistern=1;
            printf("You crafted a cistern!\n");
            return 1;
        }
    }

    return 0;
}
