#ifndef ZONE_H
#define ZONE_H

/* Rectangle en pixels, x1 et y1 exclus */
typedef struct { short x0, y0, x1, y1; } Rect;

typedef struct {
    Rect area;
    unsigned char dest_zone;
    short dest_x, dest_y; /* position du sprite à l'arrivée */
} Exit;

typedef struct {
    int cols, rows;                     /* taille en tuiles de 8x8 */
    const unsigned char *tiles;         /* décor (grit) */
    unsigned int tiles_len;
    const unsigned short *map;
    const unsigned short *palette;
    const char *walls;                  /* cols*rows : '#' = mur */
    const unsigned char *overlay_tiles; /* calque devant les personnages (facultatif) */
    unsigned int overlay_tiles_len;
    const unsigned short *overlay_map;
    const Exit *exits;
    int exit_count;
    int start_x, start_y;
} Zone;

enum { ZONE_KINGDOM_1, ZONE_KINGDOM_2, ZONE_COUNT };

extern const Zone zones[ZONE_COUNT];
extern const Zone *current_zone;

void zone_set(int id);
int zone_width(void);
int zone_height(void);
/* Sortie touchée par la boîte (left, top)-(right, bottom), ou 0 */
const Exit *zone_exit_at(int left, int top, int right, int bottom);

#endif
