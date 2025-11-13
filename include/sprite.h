#ifndef SPRITE_H
#define SPRITE_H

#include <gba_types.h>

#define DIR_NONE  -1
#define DIR_R      0
#define DIR_L      1
#define DIR_U      2
#define DIR_D      3
#define DIR_RU     4
#define DIR_LU     5
#define DIR_RD     6
#define DIR_LD     7

typedef struct {
    const unsigned short* pal;
    unsigned int pal_len;
    const unsigned int* tiles;
    unsigned int tiles_len;
} Animation;

void sprite_init(void);
void sprite_update(void);
int sprite_get_x(void);
int sprite_get_y(void);
void sprite_set_anims(Animation* anims);
void sprite_set_luigi_anims(Animation* anims);

#endif // SPRITE_H
