#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "map.h"

/* funciones internas del mapa (static: no se ven desde otros archivos) */

static void limpiar_pantalla(void) { printf("\033[H\033[2J\033[3J"); }


static int tirar_dado(void){
    return rand()%6 + 1;
}

/* terreno interior segun la Tabla 3 */
static char terreno_por_dado(int dado){
    if(dado<=2) return FOREST;   /* 1-2 */
    if(dado==3) return SWAMP;
    if(dado==4) return HILL;
    if(dado==5) return SPRING;
    return PATH;                 /* 6 */
}

/* letra de una casilla visitada*/
static char letra_visitada(char terreno){
    if(terreno==PATH) return '=';
    return toupper(terreno);
}

void generar_mapa(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE]){
    int i,j;
    int centro = MAP_SIZE/2;

    for(i=0;i<MAP_SIZE;i++){
        for(j=0;j<MAP_SIZE;j++){
            if(i==0 || i==MAP_SIZE-1 || j==0 || j==MAP_SIZE-1){
                mapa[i][j]=BEACH;                          /* bordes = playa */
            } else {
                mapa[i][j]=terreno_por_dado(tirar_dado()); /* interior = dado */
            }
            visto[i][j]=HIDDEN;
        }
    }

    mapa[centro][centro]=CAMP;   /* el campamento siempre en el centro */

    /* Coral Cave: casilla interior a 3 pasos o mas del campamento */
    int f, c;
    do{
        f = rand()%(MAP_SIZE-2) + 1;
        c = rand()%(MAP_SIZE-2) + 1;
    } while(abs(f-centro) + abs(c-centro) < 3);
    mapa[f][c]=CAVE;

    /* Jaguar's Den: casilla interior a 3 pasos o mas del campamento, sin pisar la cueva */
    do{
        f = rand()%(MAP_SIZE-2) + 1;
        c = rand()%(MAP_SIZE-2) + 1;
    } while(abs(f-centro) + abs(c-centro) < 3 || mapa[f][c]==CAVE);
    mapa[f][c]=DEN;

    /* Shipwreck y Lighthouse: dos casillas del borde, distintas entre si */
    do{
        f = rand()%MAP_SIZE;
        c = rand()%MAP_SIZE;
    } while(mapa[f][c]!=BEACH);          /* solo el borde es playa */
    mapa[f][c]=SHIPWRECK;

    do{
        f = rand()%MAP_SIZE;
        c = rand()%MAP_SIZE;
    } while(mapa[f][c]!=BEACH);          /* playa libre: no pisa el naufragio */
    mapa[f][c]=LIGHTHOUSE;

    /* Garantizar al menos un Spring */
    int hay_spring = 0;
    for(i=1;i<MAP_SIZE-1;i++){
        for(j=1;j<MAP_SIZE-1;j++){
            if(mapa[i][j]==SPRING) hay_spring = 1;
        }
    }
    if(!hay_spring){
        do{
            f = rand()%(MAP_SIZE-2) + 1;   /* interior */
            c = rand()%(MAP_SIZE-2) + 1;
        } while(mapa[f][c]==CAMP || mapa[f][c]==CAVE || mapa[f][c]==DEN);
        mapa[f][c]=SPRING;
    }

    visto[centro][centro]=VISITED;   /* el campamento ya esta visitado */
}

/* Hill: revela las 8 casillas de alrededor (las que estaban ocultas) */
void revelar_colina(int visto[MAP_SIZE][MAP_SIZE], int fila, int col){
    int f, c;
    for(f=fila-1; f<=fila+1; f++){
        for(c=col-1; c<=col+1; c++){
            if(f<0 || f>=MAP_SIZE || c<0 || c>=MAP_SIZE) continue;   /* fuera del mapa */
            if(visto[f][c]==HIDDEN){
                visto[f][c]=REVEALED;
            }
        }
    }
}

/* revela (en cadena) todos los caminos */
void revelar_caminos(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE], int fila, int col){
    int df[4] = {-1, 1, 0, 0};   /* arriba, abajo, -, - */
    int dc[4] = { 0, 0,-1, 1};   /* -, -, izquierda, derecha */
    int k;

    for(k=0;k<4;k++){
        int f = fila + df[k];
        int c = col  + dc[k];

        if(f<0 || f>=MAP_SIZE || c<0 || c>=MAP_SIZE) continue;   /* fuera del mapa */

        if(mapa[f][c]==PATH && visto[f][c]==HIDDEN){
            visto[f][c]=REVEALED;                 /* se ve, pero no se visita */
            revelar_caminos(mapa, visto, f, c);   /* seguir la cadena desde ahi */
        }
    }
}

/* Cheats: revela todas las casillas que siguen ocultas */
void revelar_todo(int visto[MAP_SIZE][MAP_SIZE]){
    int i,j;
    for(i=0;i<MAP_SIZE;i++){
        for(j=0;j<MAP_SIZE;j++){
            if(visto[i][j]==HIDDEN){
                visto[i][j]=REVEALED;
            }
        }
    }
}

/* Cheats (mision final): revela donde esta el faro */
void revelar_faro(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE]){
    int i,j;
    for(i=0;i<MAP_SIZE;i++){
        for(j=0;j<MAP_SIZE;j++){
            if(mapa[i][j]==LIGHTHOUSE && visto[i][j]==HIDDEN){
                visto[i][j]=REVEALED;
            }
        }
    }
}

void mostrar_mapa(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE],
                  int fila, int col, int dia, int pasos, int naufrago, int salud){
    int i,j;
    limpiar_pantalla();

    /* cabecera del enunciado: Island map - Day 1 | 3 steps | Castaway 1 (10 health) */
    printf("Island map - Day %d | %d %s | Castaway %d (%d health)\n",
           dia, pasos, pasos==1 ? "step" : "steps", naufrago, salud);

    printf("    ");
    for(j=0;j<MAP_SIZE;j++){
        printf("%d ",j);
    }
    printf("\n");

    for(i=0;i<MAP_SIZE;i++){
        printf("%d   ",i);
        for(j=0;j<MAP_SIZE;j++){
            if(i==fila && j==col){
                printf("%c ",CASTAWAY);
            } else if(visto[i][j]==VISITED){
                printf("%c ",letra_visitada(mapa[i][j]));
            } else if(visto[i][j]==REVEALED){
                printf("%c ",mapa[i][j]);
            } else {
                printf("? ");
            }
        }
        printf("\n");
    }

    printf("\nLegend: # castaway  @ Camp  b/B Beach  f/F Forest  p/P Swamp  c/C Hill\n");
    printf("o/O Spring  -/= Path  r/R Shipwreck  g/G Cave  t/T Den  l/L Lighthouse  ? hidden\n\n");
}
