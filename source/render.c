#include <gba_video.h>
#include <string.h>
#include "config.h"
#include "hw.h"
#include "level.h"
#include "player.h"
#include "render.h"
#include "zone.h"

#include "mario_walk_R.h"
#include "mario_walk_L.h"
#include "mario_walk_U.h"
#include "mario_walk_D.h"
#include "mario_walk_RU.h"
#include "mario_walk_LU.h"
#include "mario_walk_RD.h"
#include "mario_walk_LD.h"
#include "mario_jump_R.h"
#include "mario_jump_L.h"
#include "mario_jump_U.h"
#include "mario_jump_D.h"
#include "mario_jump_RU.h"
#include "mario_jump_LU.h"
#include "mario_jump_RD.h"
#include "mario_jump_LD.h"
#include "luigi_walk_R.h"
#include "luigi_walk_L.h"
#include "luigi_walk_U.h"
#include "luigi_walk_D.h"
#include "luigi_walk_RU.h"
#include "luigi_walk_LU.h"
#include "luigi_walk_RD.h"
#include "luigi_walk_LD.h"
#include "luigi_jump_R.h"
#include "luigi_jump_L.h"
#include "luigi_jump_U.h"
#include "luigi_jump_D.h"
#include "luigi_jump_RU.h"
#include "luigi_jump_LU.h"
#include "luigi_jump_RD.h"
#include "luigi_jump_LD.h"

typedef struct {
    const void *tiles;
    unsigned int len;
} Sheet;

#define SHEET(name) { name##Tiles, name##TilesLen }

static const Sheet mario_walk[DIR_COUNT] = {
    SHEET(mario_walk_R),
    SHEET(mario_walk_L),
    SHEET(mario_walk_U),
    SHEET(mario_walk_D),
    SHEET(mario_walk_RU),
    SHEET(mario_walk_LU),
    SHEET(mario_walk_RD),
    SHEET(mario_walk_LD),
};
static const Sheet mario_jump[DIR_COUNT] = {
    SHEET(mario_jump_R),
    SHEET(mario_jump_L),
    SHEET(mario_jump_U),
    SHEET(mario_jump_D),
    SHEET(mario_jump_RU),
    SHEET(mario_jump_LU),
    SHEET(mario_jump_RD),
    SHEET(mario_jump_LD),
};
static const Sheet luigi_walk[DIR_COUNT] = {
    SHEET(luigi_walk_R),
    SHEET(luigi_walk_L),
    SHEET(luigi_walk_U),
    SHEET(luigi_walk_D),
    SHEET(luigi_walk_RU),
    SHEET(luigi_walk_LU),
    SHEET(luigi_walk_RD),
    SHEET(luigi_walk_LD),
};
static const Sheet luigi_jump[DIR_COUNT] = {
    SHEET(luigi_jump_R),
    SHEET(luigi_jump_L),
    SHEET(luigi_jump_U),
    SHEET(luigi_jump_D),
    SHEET(luigi_jump_RU),
    SHEET(luigi_jump_LU),
    SHEET(luigi_jump_RD),
    SHEET(luigi_jump_LD),
};

enum { MARIO, LUIGI };
#define LUIGI_TILE 512
#define OAM_FIRST 6 /* le plus petit numéro est dessiné devant */

/* Image préparée, envoyée à l'écran pendant le VBlank */
static ObjAttr shadow[2];
static const Sheet *wanted[2], *loaded[2];
static int camera_x, camera_y, ready;

static void load_sheet(int who)
{
    if (wanted[who] == loaded[who])
        return;
    memcpy(OBJ_TILE(who == MARIO ? 0 : LUIGI_TILE), wanted[who]->tiles, wanted[who]->len);
    loaded[who] = wanted[who];
}

void render_init(void)
{
    /* cache les sprites inutilisés (le 0 appartient au HUD) */
    for (int i = 1; i < 128; i++) {
        OAM[i].attr0 = 160;
        OAM[i].attr1 = 240;
        OAM[i].attr2 = 0;
    }

    memcpy(OBJ_PALETTE, mario_walk_RPal, mario_walk_RPalLen);
    wanted[MARIO] = &mario_walk[DIR_R];
    wanted[LUIGI] = &luigi_walk[DIR_R];
    load_sheet(MARIO);
    load_sheet(LUIGI);
}

static int clamp(int value, int max)
{
    return value < 0 ? 0 : value > max ? max : value;
}

/* Position de caméra qui garde le sprite entre `low` et `high` à l'écran */
static int camera_target(int camera, int pos, int low, int high, int max)
{
    int target = camera;

    if (pos - camera < low)
        target = pos - low;
    else if (pos - camera > high)
        target = pos - high;

    return clamp(target, max);
}

static int approach(int camera, int target)
{
    if (camera < target) {
        camera += CAMERA_SPEED;
        return camera > target ? target : camera;
    }
    camera -= CAMERA_SPEED;
    return camera < target ? target : camera;
}

static void update_camera(void)
{
    camera_x = approach(camera_x, camera_target(camera_x, mario.x,
        DEADZONE_LEFT, DEADZONE_RIGHT, zone_width() - SCREEN_WIDTH));
    camera_y = approach(camera_y, camera_target(camera_y, mario.y,
        DEADZONE_TOP, DEADZONE_BOTTOM, zone_height() - SCREEN_HEIGHT));
}

/* Nouvelle zone : caméra placée tout de suite, décor chargé */
void render_enter_zone(void)
{
    camera_x = camera_target(0, mario.x, DEADZONE_LEFT, DEADZONE_RIGHT,
                             zone_width() - SCREEN_WIDTH);
    camera_y = camera_target(0, mario.y, DEADZONE_TOP, DEADZONE_BOTTOM,
                             zone_height() - SCREEN_HEIGHT);
    level_load(current_zone, camera_x);
    render_prepare();
    render_flush();
}

/* shape : forme (attr0), size : taille (attr1) */
static ObjAttr make_obj(int x, int y, int shape, int size, int tile)
{
    ObjAttr obj = {
        .attr0 = (y & 0xFF) | 0x2000 | shape, /* 0x2000 = 256 couleurs */
        .attr1 = (x & 0x1FF) | size,
        .attr2 = tile | (2 << 10),            /* priorité 2 */
    };
    return obj;
}

void render_prepare(void)
{
    update_camera();

    wanted[MARIO] = mario.jumping ? &mario_jump[mario.dir] : &mario_walk[mario.dir];
    wanted[LUIGI] = luigi.jumping ? &luigi_jump[luigi.dir] : &luigi_walk[luigi.dir];

    /* La hauteur du saut ne change que l'affichage */
    int mario_x = mario.x - camera_x;
    int luigi_x = luigi.x - camera_x;
    int mario_y = mario.y - camera_y - (mario.z >> 8);
    int luigi_y = luigi.y - camera_y - (luigi.z >> 8);

    /* Mario : 32x32 en marche, 32x64 en saut. Luigi : toujours 32x64. */
    ObjAttr m = mario.jumping
        ? make_obj(mario_x, mario_y - 18, 0x8000, 0xC000, mario.jump_frame * 64)
        : make_obj(mario_x, mario_y, 0, 0x8000, mario.frame * 32);
    ObjAttr l = make_obj(luigi_x, luigi_y, 0x8000, 0xC000,
        LUIGI_TILE + (luigi.jumping ? luigi.jump_frame : luigi.frame) * 64);

    /* Celui qui est le plus bas à l'écran passe devant */
    int mario_behind = mario.y < luigi.y - LUIGI_Y_OFFSET;
    shadow[0] = mario_behind ? l : m;
    shadow[1] = mario_behind ? m : l;
    ready = 1;
}

void render_flush(void)
{
    if (!ready)
        return;

    for (int i = 0; i < 2; i++) {
        OAM[OAM_FIRST + i].attr0 = shadow[i].attr0;
        OAM[OAM_FIRST + i].attr1 = shadow[i].attr1;
        OAM[OAM_FIRST + i].attr2 = shadow[i].attr2;
    }
    level_stream(camera_x);
    REG_BG1HOFS = camera_x;
    REG_BG1VOFS = camera_y;
    REG_BG2HOFS = camera_x;
    REG_BG2VOFS = camera_y;

    load_sheet(MARIO);
    load_sheet(LUIGI);
}
