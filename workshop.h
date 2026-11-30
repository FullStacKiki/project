#ifndef WORKSHOP_H
#define WORKSHOP_H



/* Define the resources needed to craft each item */
#define ROPE_WOOD 2
#define INFUSION_FOOD 2
#define NET_WOOD 2
#define NET_ROPE 2
#define CISTERN_WOOD 4
#define CISTERN_ROPE 1
#define MAX_CASTAWAY_HEALTH 10   /* salud maxima de un naufrago (4.1) */

/* Antes de incluir este .h tienen que estar definidos Gameplay (utils.h) y Team (team.h) */
int Workshop(Gameplay *Settings, Team *head);

#endif
