#include <gba_console.h>
#include <gba_video.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <string.h>
#include "background.h"
#include "sprite.h"
#include "mario_walk_R.h"
#include "mario_walk_L.h"
#include "mario_walk_U.h"
#include "mario_walk_D.h"
#include "mario_walk_RU.h"
#include "mario_walk_LU.h"
#include "mario_walk_RD.h"
#include "mario_walk_LD.h"
#include "luigi_walk_R.h"
#include "luigi_walk_L.h"
#include "luigi_walk_U.h"
#include "luigi_walk_D.h"
#include "luigi_walk_RU.h"
#include "luigi_walk_LU.h"
#include "luigi_walk_RD.h"
#include "luigi_walk_LD.h"
#include "buissons.h"
#include "hud.h"

#define MODE0 0x0000
#define BG2_ENABLE 0x0400
#define BG_COLOR_256 0x80
#define CHARBLOCK(n) ((volatile unsigned short*)(0x6000000 + (n)*0x4000))
#define SCREENBLOCK(n) ((volatile unsigned short*)(0x6000000 + (n)*0x800))

void setup_background(void) {
    REG_DISPCNT = MODE0 | BG1_ENABLE | BG2_ENABLE | OBJ_ENABLE | OBJ_1D_MAP;
    
    // Les DEUX en 8bpp avec la MÊME configuration
    REG_BG1CNT = (1<<0) | (1<<2) | (26<<8) | BG_COLOR_256 | (2<<14);
    REG_BG2CNT = (2<<0) | (0<<2) | (28<<8) | BG_COLOR_256 | (2<<14);
    
    // UNE SEULE palette (8bpp obligé)
    memcpy((void*)0x5000000, backgroundPal, backgroundPalLen);
    
    // Tiles séparées
    memcpy((void*)CHARBLOCK(0), backgroundTiles, backgroundTilesLen);
    memcpy((void*)CHARBLOCK(1), buissonsTiles, buissonsTilesLen);
    
    // BG2
    for(int row = 0; row < 32; row++) {
        memcpy(SCREENBLOCK(28)+row*32, backgroundMap+row*30, 60);
    }
    for(int row = 0; row < 8; row++) {
        memcpy(SCREENBLOCK(29)+row*32, backgroundMap+(32+row)*30, 60);
    }
    
    // BG1 - EXACTEMENT la même structure
    for(int row = 0; row < 32; row++) {
        memcpy(SCREENBLOCK(26)+row*32, buissonsMap+row*30, 60);
    }
    for(int row = 0; row < 8; row++) {
        memcpy(SCREENBLOCK(27)+row*32, buissonsMap+(32+row)*30, 60);
    }
}

void sprite_flush(void);

int main(void) {
    irqInit();
    irqEnable(IRQ_VBLANK);
    setup_background();
    Animation anims[] = {
        {mario_walk_RPal, mario_walk_RPalLen, mario_walk_RTiles, mario_walk_RTilesLen},
        {mario_walk_LPal, mario_walk_LPalLen, mario_walk_LTiles, mario_walk_LTilesLen},
        {mario_walk_UPal, mario_walk_UPalLen, mario_walk_UTiles, mario_walk_UTilesLen},
        {mario_walk_DPal, mario_walk_DPalLen, mario_walk_DTiles, mario_walk_DTilesLen},
        {mario_walk_RUPal, mario_walk_RUPalLen, mario_walk_RUTiles, mario_walk_RUTilesLen},
        {mario_walk_LUPal, mario_walk_LUPalLen, mario_walk_LUTiles, mario_walk_LUTilesLen},
        {mario_walk_RDPal, mario_walk_RDPalLen, mario_walk_RDTiles, mario_walk_RDTilesLen},
        {mario_walk_LDPal, mario_walk_LDPalLen, mario_walk_LDTiles, mario_walk_LDTilesLen}
    };
    Animation luigi_animations[9] = {
        {luigi_walk_RPal, luigi_walk_RPalLen, luigi_walk_RTiles, luigi_walk_RTilesLen},
        {luigi_walk_LPal, luigi_walk_LPalLen, luigi_walk_LTiles, luigi_walk_LTilesLen},
        {luigi_walk_UPal, luigi_walk_UPalLen, luigi_walk_UTiles, luigi_walk_UTilesLen},
        {luigi_walk_DPal, luigi_walk_DPalLen, luigi_walk_DTiles, luigi_walk_DTilesLen},
        {luigi_walk_RUPal, luigi_walk_RUPalLen, luigi_walk_RUTiles, luigi_walk_RUTilesLen},
        {luigi_walk_LUPal, luigi_walk_LUPalLen, luigi_walk_LUTiles, luigi_walk_LUTilesLen},
        {luigi_walk_RDPal, luigi_walk_RDPalLen, luigi_walk_RDTiles, luigi_walk_RDTilesLen},
        {luigi_walk_LDPal, luigi_walk_LDPalLen, luigi_walk_LDTiles, luigi_walk_LDTilesLen},
        {0, 0, 0, 0}
    };
    sprite_set_anims(anims);
    sprite_set_luigi_anims(luigi_animations);
    sprite_init();
    hud_init();
    while(1) {
        VBlankIntrWait();
        sprite_flush();
        sprite_update();
        hud_update();
    }
    return 0;
}
