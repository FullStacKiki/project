/* 
   Sirve para probar el mapa solo y es la base para escribir expedition.c.
   Compilar: gcc -Wall test_map.c map.c eventoprueba.c -o test_map && ./test_map */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "map.h"
#include "eventoprueba.h"

int main(void){
    char mapa[MAP_SIZE][MAP_SIZE];
    int visto[MAP_SIZE][MAP_SIZE];
    int fila=MAP_SIZE/2, col=MAP_SIZE/2;
    int dia=1;
    int naufrago=1;     
    int salud=10;        
    int pasos=0;
    int aceite=0, lente=0, llave=0;   /* objetos clave */
    int todo_avisado=0;  /* ya se mostro el mensaje de los 3 objetos */
    int agua=8;          /* almacen (solo para probar el Spring) */
    int spring_found=0;  /* 1 cuando se descubrio un Spring: la recoleccion da +2 Water */
    int muerto=0;
    char tecla;
    char *mensaje = "";

    srand(time(NULL));   /* mapa distinto en cada partida */

    generar_mapa(mapa, visto);

    mostrar_mapa(mapa, visto, fila, col, dia, pasos, naufrago, salud);

    while(pasos<MAX_STEPS){
        printf("Choose a direction to march (w/a/s/d, r = return to camp): ");
        scanf(" %c", &tecla);

        mensaje = "";
        if(tecla=='r') break;   /* volver al campamento inmediatamente */

        int nf=fila, nc=col;

        if(tecla=='w') nf--;
        else if(tecla=='s') nf++;
        else if(tecla=='a') nc--;
        else if(tecla=='d') nc++;
        else mensaje = "Invalid key";

        if(mensaje[0]=='\0'){
            if(nf<0 || nf>=MAP_SIZE || nc<0 || nc>=MAP_SIZE){
                mensaje = "You can't go that way";
            } else {
                fila=nf;
                col=nc;
                pasos++;

                if(visto[fila][col]!=VISITED){          /* evento sin resolver */
                    if(mapa[fila][col]==CAVE){
                        mostrar_mapa(mapa, visto, fila, col, dia, pasos, naufrago, salud);
                        if(evento_cueva()){
                            lente=1;
                            visto[fila][col]=VISITED;   /* resuelto */
                            mensaje = "Correct! You got the Lighthouse Lens.";
                        } else {
                            salud -= CAVE_DAMAGE;
                            visto[fila][col]=REVEALED;  /* reintentar en otra visita */
                            mensaje = "Wrong! The cave partially collapses: -3 health. Try again later.";
                        }
                    } else if(mapa[fila][col]==DEN){
                        visto[fila][col]=REVEALED;      /* pendiente: combate del compañero */
                        mensaje = "Jaguar's Den (combat not implemented yet)";
                    } else if(mapa[fila][col]==SHIPWRECK){
                        visto[fila][col]=REVEALED;      /* pendiente hasta que este el evento */
                        mensaje = "Shipwreck (event not implemented yet)";
                    } else if(mapa[fila][col]==LIGHTHOUSE){
                        visto[fila][col]=REVEALED;      /* pendiente: mision final */
                        mensaje = "Lighthouse (final mission not implemented yet)";
                    } else {
                        visto[fila][col]=VISITED;
                        if(mapa[fila][col]==PATH){
                            revelar_caminos(mapa, visto, fila, col);
                            mensaje = "You visited a path. The route is revealed to you.";
                        } else if(mapa[fila][col]==HILL){
                            revelar_colina(visto, fila, col);
                            mensaje = "From the top of the hill you can see the surroundings.";
                        } else if(mapa[fila][col]==SPRING){
                            agua += 4;
                            spring_found = 1;
                            mensaje = "You found a spring: +4 Water. From now on gathering yields +2 Water.";
                        }
                    }
                }
            }
        }

        mostrar_mapa(mapa, visto, fila, col, dia, pasos, naufrago, salud);
        printf("%s\n", mensaje);

        /* 4.6: aviso cuando se tienen los tres objetos */
        if(aceite && lente && llave && !todo_avisado){
            printf("You have everything you need to relight the lighthouse!\n");
            todo_avisado = 1;
        }

        /* 4.5: si el naufrago llega a 0 de salud muere y la expedicion termina */
        if(salud<=0){
            muerto = 1;
            break;
        }
    }

    if(muerto){
        printf("Castaway %d did not survive the expedition.\n", naufrago);
    } else {
        /* fin de la expedicion (r o sin pasos): vuelta automatica al campamento */
        fila = MAP_SIZE/2;
        col  = MAP_SIZE/2;
        mostrar_mapa(mapa, visto, -1, -1, dia, pasos, naufrago, salud);   /* -1: no dibuja el # */
        if(pasos>=MAX_STEPS){
            if(mensaje[0]!='\0') printf("%s\n", mensaje);   /* lo que paso en el ultimo paso */
            printf("No more steps left!\n");
        }
        printf("You return to the camp.\n");
    }

    printf("(prueba) Water: %d | Spring found: %s\n", agua, spring_found ? "yes" : "no");

    return 0;
}
