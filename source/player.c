#include <gba_input.h>
#include "config.h"
#include "map.h"
#include "player.h"
#include "zone.h"

#define TRAIL_LENGTH (LUIGI_DELAY * 2)

Brother mario, luigi;

/* Dernières positions de Mario, que Luigi rejoue avec un retard */
static struct { int x, y; } trail[TRAIL_LENGTH];
static int trail_index, trail_count;
static int diagonal_step;

void player_place(int x, int y)
{
    mario.x = x;
    mario.y = y;
    mario.z = mario.vz = mario.jumping = 0;
    luigi.x = x;
    luigi.y = y + LUIGI_Y_OFFSET;
    luigi.z = luigi.vz = luigi.jumping = 0;
    trail_index = trail_count = diagonal_step = 0;
}

void player_init(void)
{
    mario = (Brother){ .dir = DIR_R };
    luigi = (Brother){ .dir = DIR_R };
    player_place(current_zone->start_x, current_zone->start_y);
}

/* Renvoie -1 si on ne bouge pas. */
static int direction_from(int dx, int dy)
{
    if (dx > 0) return dy < 0 ? DIR_RU : dy > 0 ? DIR_RD : DIR_R;
    if (dx < 0) return dy < 0 ? DIR_LU : dy > 0 ? DIR_LD : DIR_L;
    return dy < 0 ? DIR_U : dy > 0 ? DIR_D : -1;
}

static void start_jump(Brother *b)
{
    if (b->jumping)
        return;
    b->jumping = 1;
    b->vz = JUMP_FORCE;
    b->jump_frame = b->jump_timer = 0;
}

/* Vrai pendant les premières images du saut : les deux touches d'une
   diagonale n'arrivent pas toujours ensemble. */
static int in_turn_window(const Brother *b)
{
    return b->vz > JUMP_FORCE - JUMP_TURN_WINDOW * GRAVITY;
}

/* Renvoie la direction des touches, ou -1. */
static int held_direction(u16 held)
{
    int h = (held & KEY_RIGHT) ? 1 : (held & KEY_LEFT) ? -1 : 0;
    int v = (held & KEY_UP) ? -1 : (held & KEY_DOWN) ? 1 : 0;
    return direction_from(h, v);
}

/* Renvoie 1 à l'image où le personnage atterrit. */
static int update_jump(Brother *b)
{
    if (!b->jumping)
        return 0;

    b->vz -= GRAVITY;
    b->z += b->vz;
    if (b->z <= 0) {
        b->z = b->vz = b->jumping = 0;
        return 1;
    }

    if (++b->jump_timer >= JUMP_DELAY) {
        b->jump_timer = 0;
        b->jump_frame = (b->jump_frame + 1) % JUMP_FRAMES;
    }
    return 0;
}

static void animate_walk(Brother *b, int moving)
{
    if (!moving) {
        b->frame = b->timer = 0;
    } else if (++b->timer >= WALK_DELAY) {
        b->timer = 0;
        b->frame = (b->frame + 1) % WALK_FRAMES;
    }
}

static int clamp(int value, int max)
{
    return value < 0 ? 0 : value > max ? max : value;
}

/* Déplace Mario et renvoie 1 si une direction est appuyée. */
static int move_mario(u16 held, int can_turn)
{
    int h = (held & KEY_RIGHT) ? 1 : (held & KEY_LEFT) ? -1 : 0;
    int v = (held & KEY_UP) ? -1 : (held & KEY_DOWN) ? 1 : 0;
    int dir = direction_from(h, v);
    int step = 2;

    if (dir < 0) {
        diagonal_step = 0;
        return 0;
    }

    diagonal_step = (diagonal_step + 1) % 3;
    if (h && v && diagonal_step != 0)
        step = 1; /* en diagonale : 1, 1, puis 2 pixels */

    /* Un axe après l'autre : Mario glisse le long des murs */
    if (map_feet_walkable(mario.x + h * step, mario.y))
        mario.x += h * step;
    if (map_feet_walkable(mario.x, mario.y + v * step))
        mario.y += v * step;
    mario.x = clamp(mario.x, zone_width() - SPRITE_SIZE);
    mario.y = clamp(mario.y, zone_height() - SPRITE_SIZE);

    if (can_turn && dir != mario.dir) {
        mario.dir = dir;
        mario.frame = 0;
    }
    return 1;
}

static void follow_mario(void)
{
    if (trail_count < LUIGI_DELAY)
        return;

    int i = (trail_index - LUIGI_DELAY + TRAIL_LENGTH) % TRAIL_LENGTH;
    int dx = trail[i].x - luigi.x;
    int dy = trail[i].y + LUIGI_Y_OFFSET - luigi.y;
    int dir = direction_from(dx, dy);

    luigi.x += dx;
    luigi.y += dy;
    /* En l'air, Luigi suit son vrai déplacement (sauf au décollage) */
    if (dir >= 0 && (!luigi.jumping || !in_turn_window(&luigi)))
        luigi.dir = dir;

    animate_walk(&luigi, dir >= 0);
}

void player_update(u16 held, u16 pressed)
{
    if (pressed & KEY_A) start_jump(&mario);
    if (pressed & KEY_B) start_jump(&luigi);

    int aim = held_direction(held);
    if (aim >= 0) {
        /* Mario tourne librement en l'air, Luigi seulement au décollage */
        if (mario.jumping)
            mario.dir = aim;
        if (luigi.jumping && in_turn_window(&luigi))
            luigi.dir = aim;
    }

    int was_jumping = mario.jumping;
    int landed = update_jump(&mario);
    update_jump(&luigi);

    /* Mario ne tourne pas en l'air, ni à l'image de l'atterrissage */
    int moving = move_mario(held, !was_jumping);

    animate_walk(&mario, moving);
    if (landed)
        mario.frame = mario.timer = 0;

    if (moving) {
        trail[trail_index].x = mario.x;
        trail[trail_index].y = mario.y;
        trail_index = (trail_index + 1) % TRAIL_LENGTH;
        if (trail_count < TRAIL_LENGTH)
            trail_count++;
    }

    follow_mario();
}
