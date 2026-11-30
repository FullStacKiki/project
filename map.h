#ifndef MAP_H
#define MAP_H

#define MAP_SIZE 9
#define MAX_STEPS 8

#define CASTAWAY '#'

#define CAMP       '@'
#define BEACH      'b'
#define FOREST     'f'
#define SWAMP      'p'
#define HILL       'c'
#define SPRING     'o'
#define PATH       '-'
#define SHIPWRECK  'r'
#define CAVE       'g'
#define DEN        't'
#define LIGHTHOUSE 'l'

/* estados de cada casilla (matriz visto) */
#define HIDDEN   0   /* se muestra ? */
#define REVEALED 1   /* terreno en minuscula, no visitado */
#define VISITED  2   /* terreno en mayuscula, evento ya resuelto */

/* genera la isla: bordes de playa, interior con dado (Tabla 3), campamento,
   lugares especiales y al menos un Spring. Todo empieza oculto. */
void generar_mapa(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE]);

/* dibuja el mapa con la cabecera del enunciado.
   fila/col = -1 para no dibujar el # (naufrago en el campamento) */
void mostrar_mapa(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE],
                  int fila, int col, int dia, int pasos, int naufrago, int salud);

/* Path: revela en cadena los caminos conectados a (fila,col) */
void revelar_caminos(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE], int fila, int col);

/* Hill: revela las 8 casillas de alrededor de (fila,col) */
void revelar_colina(int visto[MAP_SIZE][MAP_SIZE], int fila, int col);

/* Cheats: revela todas las casillas ocultas */
void revelar_todo(int visto[MAP_SIZE][MAP_SIZE]);

/* Cheats (mision final): revela la posicion del faro */
void revelar_faro(char mapa[MAP_SIZE][MAP_SIZE], int visto[MAP_SIZE][MAP_SIZE]);

#endif
