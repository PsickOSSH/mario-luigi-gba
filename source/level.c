#include <gba_video.h>
#include "level.h"

#include "background.h"
#include "buissons.h"

#define MODE0 0x0000
#define BG2_ENABLE 0x0400
#define BG_COLOR_256 0x80
#define CHARBLOCK(n) ((volatile unsigned short*)(0x6000000 + (n)*0x4000))
#define SCREENBLOCK(n) ((volatile unsigned short*)(0x6000000 + (n)*0x800))

/* La mémoire vidéo n'accepte pas les écritures d'un seul octet :
   on copie toujours par mots de 16 bits. */
static void vram_copy(volatile void *dst, const void *src, unsigned int len)
{
    volatile unsigned short *d = dst;
    const unsigned short *s = src;

    for (unsigned int i = 0; i < len / 2; i++)
        d[i] = s[i];
}

void level_init(void) {
    REG_DISPCNT = MODE0 | BG1_ENABLE | BG2_ENABLE | OBJ_ENABLE | OBJ_1D_MAP;
    
    // Les DEUX en 8bpp avec la MÊME configuration
    REG_BG1CNT = (1<<0) | (1<<2) | (26<<8) | BG_COLOR_256 | (2<<14);
    REG_BG2CNT = (2<<0) | (0<<2) | (28<<8) | BG_COLOR_256 | (2<<14);
    
    // UNE SEULE palette (8bpp obligé)
    vram_copy((void*)0x5000000, backgroundPal, backgroundPalLen);
    
    // Tiles séparées
    vram_copy((void*)CHARBLOCK(0), backgroundTiles, backgroundTilesLen);
    vram_copy((void*)CHARBLOCK(1), buissonsTiles, buissonsTilesLen);
    
    // BG2
    for(int row = 0; row < 32; row++) {
        vram_copy(SCREENBLOCK(28)+row*32, backgroundMap+row*30, 60);
    }
    for(int row = 0; row < 8; row++) {
        vram_copy(SCREENBLOCK(29)+row*32, backgroundMap+(32+row)*30, 60);
    }
    
    // BG1 - EXACTEMENT la même structure
    for(int row = 0; row < 32; row++) {
        vram_copy(SCREENBLOCK(26)+row*32, buissonsMap+row*30, 60);
    }
    for(int row = 0; row < 8; row++) {
        vram_copy(SCREENBLOCK(27)+row*32, buissonsMap+(32+row)*30, 60);
    }
}
