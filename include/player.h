#ifndef PLAYER_H
#define PLAYER_H

#include <gba_types.h>

enum { DIR_R, DIR_L, DIR_U, DIR_D, DIR_RU, DIR_LU, DIR_RD, DIR_LD, DIR_COUNT };

typedef struct {
    int x, y;                   /* position au sol */
    int z, vz;                  /* hauteur du saut (x256) */
    int jumping;
    int dir;                    /* direction du sprite */
    int frame, timer;           /* animation de marche */
    int jump_frame, jump_timer; /* animation de saut */
} Brother;

extern Brother mario, luigi;

void player_init(void);                 /* au point de départ de la zone courante */
void player_place(int x, int y);        /* après un changement de zone */
void player_update(u16 held, u16 pressed);

#endif
