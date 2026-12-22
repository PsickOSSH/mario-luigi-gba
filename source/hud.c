#include <string.h>
#include "hw.h"
#include "hud.h"

#include "A.h"
#include "B.h"
#include "arrow_up.h"
#include "bulle_luigi.h"
#include "bulle_mario.h"

/* Numéros de tuiles, les uns à la suite des autres */
#define TILE_BUBBLE_MARIO 256
#define TILE_BUBBLE_LUIGI (TILE_BUBBLE_MARIO + bulle_marioTilesLen / 32)
#define TILE_A            (TILE_BUBBLE_LUIGI + bulle_luigiTilesLen / 32)
#define TILE_B            (TILE_A + ATilesLen / 32)
#define TILE_ARROW_MARIO  (TILE_B + BTilesLen / 32)
#define TILE_ARROW_LUIGI  (TILE_ARROW_MARIO + arrow_upTilesLen / 32)

static void set_icon(int slot, int x, int y, int shape, int size, int tile)
{
    OAM[slot].attr0 = y | 0x2000 | shape;
    OAM[slot].attr1 = x | size;
    OAM[slot].attr2 = tile;
}

/* Le HUD ne bouge pas : il suffit de le dessiner une fois */
void hud_init(void)
{
    /* La palette des sprites est commune : la dernière copiée gagne */
    memcpy(OBJ_PALETTE, bulle_marioPal, bulle_marioPalLen);
    memcpy(OBJ_PALETTE, bulle_luigiPal, bulle_luigiPalLen);

    memcpy(OBJ_TILE(TILE_BUBBLE_MARIO), bulle_marioTiles, bulle_marioTilesLen);
    memcpy(OBJ_TILE(TILE_BUBBLE_LUIGI), bulle_luigiTiles, bulle_luigiTilesLen);
    memcpy(OBJ_TILE(TILE_A), ATiles, ATilesLen);
    memcpy(OBJ_TILE(TILE_B), BTiles, BTilesLen);
    memcpy(OBJ_TILE(TILE_ARROW_MARIO), arrow_upTiles, arrow_upTilesLen);
    memcpy(OBJ_TILE(TILE_ARROW_LUIGI), arrow_upTiles, arrow_upTilesLen);

    set_icon(0, 214, 2, 0x8000, 0x8000, TILE_ARROW_MARIO);
    set_icon(1, 206, 18, 0, 0x4000, TILE_A);
    set_icon(2, 206, 2, 0, 0x8000, TILE_BUBBLE_MARIO);
    set_icon(3, 190, 2, 0x8000, 0x8000, TILE_ARROW_LUIGI);
    set_icon(4, 182, 18, 0, 0x4000, TILE_B);
    set_icon(5, 182, 2, 0, 0x8000, TILE_BUBBLE_LUIGI);
}
