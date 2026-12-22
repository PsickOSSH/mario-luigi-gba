#include "map.h"
#include "zone.h"

static int tile_is_wall(int px, int py)
{
    int col = px / TILE_SIZE;
    int row = py / TILE_SIZE;

    if (px < 0 || py < 0 || col >= current_zone->cols || row >= current_zone->rows)
        return 1;

    return current_zone->walls[row * current_zone->cols + col] == '#';
}

int map_feet_walkable(int x, int y)
{
    int left = x + HITBOX_X;
    int top = y + HITBOX_Y;
    int right = left + HITBOX_W - 1;
    int bottom = top + HITBOX_H - 1;

    /* on teste chaque tuile touchée par la boîte */
    for (int py = top; py <= bottom + TILE_SIZE - 1; py += TILE_SIZE) {
        int row_y = py > bottom ? bottom : py;
        for (int px = left; px <= right + TILE_SIZE - 1; px += TILE_SIZE) {
            int col_x = px > right ? right : px;
            if (tile_is_wall(col_x, row_y))
                return 0;
        }
    }
    return 1;
}
