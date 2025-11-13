#include <gba_video.h>
#include <gba_sprites.h>
#include <string.h>
#include "bulle_mario.h"
#include "bulle_luigi.h"
#include "arrow_up.h"
#include "A.h"
#include "B.h"

#define MEM_OAM ((volatile OBJATTR*)0x07000000)
#define MEM_PALETTE ((u16*)0x05000200)
#define SPRITE_TILE_MEM ((u16*)0x06010000)
#define HUD_TILE_OFFSET 256

void hud_init(void) {
    // Copier palettes à des endroits distincts
    memcpy(MEM_PALETTE, bulle_marioPal, bulle_marioPalLen);
    memcpy(MEM_PALETTE, bulle_luigiPal, bulle_luigiPalLen);

    // Copier tiles à des offsets distincts
    memcpy(SPRITE_TILE_MEM + (HUD_TILE_OFFSET * 16), bulle_marioTiles, bulle_marioTilesLen);

    int bulle_luigi_offset = HUD_TILE_OFFSET + (bulle_marioTilesLen / 32); // calcul espacement tile
    memcpy(SPRITE_TILE_MEM + (bulle_luigi_offset * 16), bulle_luigiTiles, bulle_luigiTilesLen);

    int A_offset = bulle_luigi_offset + (bulle_luigiTilesLen / 32);
    memcpy(SPRITE_TILE_MEM + (A_offset * 16), ATiles, ATilesLen);

    int B_offset = A_offset + (ATilesLen / 32);
    memcpy(SPRITE_TILE_MEM + (B_offset * 16), BTiles, BTilesLen);

    int arrow_offset = B_offset + (BTilesLen / 32);
    memcpy(SPRITE_TILE_MEM + (arrow_offset * 16), arrow_upTiles, arrow_upTilesLen);

    int arrow_offset2 = arrow_offset + (arrow_upTilesLen / 32);
    memcpy(SPRITE_TILE_MEM + (arrow_offset2 * 16), arrow_upTiles, arrow_upTilesLen);
}

void hud_update(void) {
    MEM_OAM[2].attr0 = 2 | (0 << 8) | (0 << 14) | (1 << 13);
    MEM_OAM[2].attr1 = 206 | (2 << 14);
    MEM_OAM[2].attr2 = HUD_TILE_OFFSET | (0 << 10); // bulle mario

    MEM_OAM[5].attr0 = 2 | (0 << 8) | (0 << 14) | (1 << 13);
    MEM_OAM[5].attr1 = 182 | (2 << 14);
    MEM_OAM[5].attr2 = HUD_TILE_OFFSET + (bulle_marioTilesLen / 32) | (0 << 10); // bulle luigi

    int A_offset = HUD_TILE_OFFSET + (bulle_marioTilesLen / 32) + (bulle_luigiTilesLen / 32);
    MEM_OAM[1].attr0 = 18 | (0 << 8) | (0 << 14) | (1 << 13);
    MEM_OAM[1].attr1 = 206 | (1 << 14);
    MEM_OAM[1].attr2 = A_offset | (0 << 10); // bouton A

    int B_offset = A_offset + (ATilesLen / 32);
    MEM_OAM[4].attr0 = 18 | (0 << 8) | (0 << 14) | (1 << 13);
    MEM_OAM[4].attr1 = 182 | (1 << 14);
    MEM_OAM[4].attr2 = B_offset | (0 << 10); // bouton B

    int arrow_offset = B_offset + (BTilesLen / 32);
    MEM_OAM[0].attr0 = 2 | (0 << 8) | (2 << 14) | (1 << 13);
    MEM_OAM[0].attr1 = 214 | (2 << 14);
    MEM_OAM[0].attr2 = arrow_offset | (0 << 10); // première arrow_up

    int arrow_offset2 = arrow_offset + (arrow_upTilesLen / 32);
    MEM_OAM[3].attr0 = 2 | (0 << 8) | (2 << 14) | (1 << 13);
    MEM_OAM[3].attr1 = 190 | (2 << 14);
    MEM_OAM[3].attr2 = arrow_offset2 | (0 << 10); // deuxième arrow_up
}
