#include <gba_video.h>
#include "level.h"

#define MODE0 0x0000
#define BG2_ENABLE 0x0400
#define BG_COLOR_256 0x80
#define CHARBLOCK(n) ((volatile unsigned short *)(0x6000000 + (n) * 0x4000))
#define SCREENBLOCK(n) ((volatile unsigned short *)(0x6000000 + (n) * 0x800))
#define BG_PAL_MEM ((volatile unsigned short *)0x5000000)

/* Mémoire vidéo :
   - BG2 (décor)  : tuiles en bloc 0, carte 64x64 en blocs d'écran 28 à 31
   - BG1 (calque) : tuiles en bloc 3, carte 32x64 en blocs d'écran 26 et 27
   Le décor peut être plus large que 64 tuiles : on ne garde en mémoire que
   les colonnes autour de l'écran (anneau de 64 colonnes). */
#define BG2_MAP 28
#define BG1_MAP 26
#define VISIBLE_COLS 31 /* 240 px, plus une colonne partielle */

static const Zone *zone;
static int loaded_min, loaded_max;

/* La mémoire vidéo n'accepte pas les écritures d'un seul octet :
   on copie toujours par mots de 16 bits. */
static void vram_copy(volatile void *dst, const void *src, unsigned int len)
{
    volatile unsigned short *d = dst;
    const unsigned short *s = src;

    for (unsigned int i = 0; i < len / 2; i++)
        d[i] = s[i];
}

static void vram_clear(volatile unsigned short *dst, unsigned int halfwords)
{
    for (unsigned int i = 0; i < halfwords; i++)
        dst[i] = 0;
}

static void load_column(int col)
{
    for (int row = 0; row < zone->rows; row++) {
        /* carte 64x64 : 4 blocs d'écran de 32x32 */
        int block = BG2_MAP + ((row >> 5) << 1) + ((col & 63) >> 5);
        SCREENBLOCK(block)[(row & 31) * 32 + (col & 31)] = zone->map[row * zone->cols + col];
    }
}

void level_stream(int camera_x)
{
    int need_min = camera_x >> 3;
    int need_max = need_min + VISIBLE_COLS - 1;

    if (need_max > zone->cols - 1)
        need_max = zone->cols - 1;
    if (need_min > need_max)
        need_min = need_max;

    /* rien en commun avec ce qui est chargé : on repart de zéro */
    if (loaded_max < loaded_min || need_max < loaded_min || need_min > loaded_max) {
        loaded_min = need_min;
        loaded_max = need_min - 1;
    }

    while (loaded_max < need_max) {
        load_column(++loaded_max);
        if (loaded_max - loaded_min >= 64)
            loaded_min = loaded_max - 63;
    }
    while (loaded_min > need_min) {
        load_column(--loaded_min);
        if (loaded_max - loaded_min >= 64)
            loaded_max = loaded_min + 63;
    }
}

static void load_overlay(void)
{
    for (int row = 0; row < zone->rows; row++) {
        int block = BG1_MAP + (row >> 5);
        vram_copy(SCREENBLOCK(block) + (row & 31) * 32,
                  zone->overlay_map + row * zone->cols, zone->cols * 2);
    }
}

void level_load(const Zone *z, int camera_x)
{
    zone = z;

    REG_DISPCNT = MODE0 | BG2_ENABLE | OBJ_ENABLE | OBJ_1D_MAP |
                  (z->overlay_map ? BG1_ENABLE : 0);
    /* priorité 1 pour le calque (devant les sprites), 2 pour le décor */
    REG_BG1CNT = (1 << 0) | (3 << 2) | (BG1_MAP << 8) | BG_COLOR_256 | (2 << 14);
    REG_BG2CNT = (2 << 0) | (0 << 2) | (BG2_MAP << 8) | BG_COLOR_256 | (3 << 14);

    vram_copy(BG_PAL_MEM, z->palette, 512);
    vram_copy(CHARBLOCK(0), z->tiles, z->tiles_len);
    vram_clear(SCREENBLOCK(BG2_MAP), 4 * 1024);

    vram_clear(SCREENBLOCK(BG1_MAP), 2 * 1024);
    if (z->overlay_map) {
        vram_copy(CHARBLOCK(3), z->overlay_tiles, z->overlay_tiles_len);
        load_overlay();
    }

    loaded_min = 0;
    loaded_max = -1;
    level_stream(camera_x);
}
