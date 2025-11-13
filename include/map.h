#ifndef MAP_H
#define MAP_H

#define TILE_SIZE 8    // Tiles de 8x8

typedef struct {
    int type;  // 0=herbe passable, 1=mur, 2=fleurs passables
} MapTile;

extern MapTile world_map[40][30];

int can_move_to(int x, int y);

#endif
