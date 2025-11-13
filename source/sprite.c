#include <gba_console.h>
#include <gba_video.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include <gba_input.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "sprite.h"
#include "map.h"
#include "background.h"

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

#include "mario_jump_R.h"
#include "mario_jump_L.h"
#include "mario_jump_U.h"
#include "mario_jump_D.h"
#include "mario_jump_RU.h"
#include "mario_jump_LU.h"
#include "mario_jump_RD.h"
#include "mario_jump_LD.h"

#include "luigi_jump_R.h"
#include "luigi_jump_L.h"
#include "luigi_jump_U.h"
#include "luigi_jump_D.h"
#include "luigi_jump_RU.h"
#include "luigi_jump_LU.h"
#include "luigi_jump_RD.h"
#include "luigi_jump_LD.h"

typedef struct
{
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 pad;
} OBJATTR;

#define NUM_SPRITES 128
#define MEM_OAM ((volatile OBJATTR *)0x07000000)
#define MEM_PALETTE ((u16 *)0x05000200)
#define SPRITE_TILE_MEM ((u16 *)0x06010000)

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 160
#define MAP_WIDTH (240)
#define MAP_HEIGHT (320)

#define DEADZONE_TOP 50
#define DEADZONE_BOTTOM 76

#define TRAIL_LENGTH 20
#define LUIGI_DISTANCE 10
#define LUIGI_Y_OFFSET -18

#define JUMP_FORCE -8
#define GRAVITY 1
#define MAX_FALL_SPEED 10

// Variables d'animation de saut Mario (2 frames)
static int mario_jump_frame = 0;
static int mario_jump_counter = 0;
static int mario_jump_speed = 5;
static int mario_is_jump_animating = 0;

// Variables d'animation de saut Luigi (2 frames)
static int luigi_jump_frame = 0;
static int luigi_jump_counter = 0;
static int luigi_jump_speed = 5;
static int luigi_is_jump_animating = 0;

typedef struct
{
    int x;
    int y;
} Position;

// --- Variables ---
static Animation *anims = 0;
static int current_anim = DIR_NONE;
static Animation *current = 0;
static int frame = 0;
static int anim_counter = 0;
static int anim_speed = 3;
static int is_moving = 0;
static int move_counter = 0;
static int x = 120;
static int y = 100;
static int prev_luigi_x = 120;
static int prev_luigi_y = 100;

static Position trail[TRAIL_LENGTH];
static int trail_index = 0;
static int trail_count = 0;

static int luigi_x = 120;
static int luigi_y = 100;
static int luigi_anim = DIR_R;
static int luigi_frame = 0;

static Animation *luigi_anims = 0;
static int luigi_anim_counter = 0;
static int luigi_anim_speed = 3;

// Variables de saut pour Mario
static int mario_velocity_y = 0;
static int mario_is_jumping = 0;
static int mario_ground_y = 0;

// Variables de saut pour Luigi
static int luigi_velocity_y = 0;
static int luigi_is_jumping = 0;
static int luigi_ground_y = 0;

void sprite_set_luigi_anims(Animation *anims_ptr)
{
    luigi_anims = anims_ptr;
}

void sprite_init(void)
{
    for (int i = 1; i < NUM_SPRITES; i++)
    {
        MEM_OAM[i].attr0 = 160;
        MEM_OAM[i].attr1 = 240;
        MEM_OAM[i].attr2 = 0;
    }

    // Mario
    if (anims)
    {
        current_anim = DIR_R;
        current = &anims[DIR_R];
        memcpy(MEM_PALETTE, current->pal, current->pal_len);
        memcpy(SPRITE_TILE_MEM, current->tiles, current->tiles_len);
    }

    // Luigi - Copier les tiles à un offset différent (tile 512)
    if (luigi_anims)
    {
        Animation *luigi_anim_data = &luigi_anims[DIR_R];
        memcpy(SPRITE_TILE_MEM + (512 * 16), luigi_anim_data->tiles, luigi_anim_data->tiles_len);
    }

    // Initialiser le trail avec la position de départ de Luigi
    luigi_x = x;
    luigi_y = y + LUIGI_Y_OFFSET;
    for (int i = 0; i < TRAIL_LENGTH; i++)
    {
        trail[i].x = x;
        trail[i].y = y;
    }
    trail_count = 0;
}

void sprite_set_anims(Animation *anims_ptr)
{
    anims = anims_ptr;
}

int sprite_get_x(void) { return x; }
int sprite_get_y(void) { return y; }

int get_ground_y(int x, int current_y)
{
    int tile_x = x / TILE_SIZE;
    int tile_y = current_y / TILE_SIZE;

    // Chercher vers le bas jusqu'à trouver un sol solide
    for (int ty = tile_y; ty < 40; ty++)
    {
        if (world_map[ty][tile_x].type == 1)
        {
            return ty * TILE_SIZE;
        }
    }
    return current_y;
}

void sprite_update(void)
{
    scanKeys();
    u16 keys = keysHeld();
    u16 keys_down = keysDown();

    int new_anim = DIR_NONE;
    is_moving = 0;
    move_counter++;
    if (move_counter > 2)
        move_counter = 0;

    int next_x = x, next_y = y;

    // Au début du fichier, après les includes
    typedef struct
    {
        const unsigned int *tiles;
        unsigned int tiles_len;
    } JumpAnimation;

    // Tableau des animations de saut pour chaque direction
    static JumpAnimation mario_jump_anims[8] = {
        {mario_jump_RTiles, mario_jump_RTilesLen},   // DIR_R
        {mario_jump_LTiles, mario_jump_LTilesLen},   // DIR_L
        {mario_jump_UTiles, mario_jump_UTilesLen},   // DIR_U
        {mario_jump_DTiles, mario_jump_DTilesLen},   // DIR_D
        {mario_jump_RUTiles, mario_jump_RUTilesLen}, // DIR_RU
        {mario_jump_LUTiles, mario_jump_LUTilesLen}, // DIR_LU
        {mario_jump_RDTiles, mario_jump_RDTilesLen}, // DIR_RD
        {mario_jump_LDTiles, mario_jump_LDTilesLen}  // DIR_LD
    };

    static JumpAnimation luigi_jump_anims[8] = {
        {luigi_jump_RTiles, luigi_jump_RTilesLen},   // DIR_R
        {luigi_jump_LTiles, luigi_jump_LTilesLen},   // DIR_L
        {luigi_jump_UTiles, luigi_jump_UTilesLen},   // DIR_U
        {luigi_jump_DTiles, luigi_jump_DTilesLen},   // DIR_D
        {luigi_jump_RUTiles, luigi_jump_RUTilesLen}, // DIR_RU
        {luigi_jump_LUTiles, luigi_jump_LUTilesLen}, // DIR_LU
        {luigi_jump_RDTiles, luigi_jump_RDTilesLen}, // DIR_RD
        {luigi_jump_LDTiles, luigi_jump_LDTilesLen}  // DIR_LD
    };

    // ***** GESTION DU SAUT MARIO (Touche A) *****
    if ((keys_down & KEY_A) && !mario_is_jumping)
    {
        mario_velocity_y = JUMP_FORCE;
        mario_is_jumping = 1;
        mario_ground_y = y;

        // Démarrer l'animation de saut
        mario_is_jump_animating = 1;
        mario_jump_frame = 0;
        mario_jump_counter = 0;

        // animation manuellement
        // memcpy(SPRITE_TILE_MEM, mario_jump_RTiles, mario_jump_RTilesLen);

        // Charger les tiles de saut selon la direction ACTUELLE
        JumpAnimation *jump = &mario_jump_anims[current_anim];
        memcpy(SPRITE_TILE_MEM, jump->tiles, jump->tiles_len);
    }

    // ***** GESTION DU SAUT LUIGI (Touche B) *****
    if ((keys_down & KEY_B) && !luigi_is_jumping)
    {
        luigi_velocity_y = JUMP_FORCE;
        luigi_is_jumping = 1;
        luigi_ground_y = luigi_y;

        // Démarrer l'animation de saut
        luigi_is_jump_animating = 1;
        luigi_jump_frame = 0;
        luigi_jump_counter = 0;

        // animation manuellement
        //memcpy(SPRITE_TILE_MEM + (512 * 16), luigi_jump_RTiles, luigi_jump_RTilesLen);

        // Charger les tiles de saut selon la direction ACTUELLE
        JumpAnimation *luigi_jump = &luigi_jump_anims[luigi_anim];
        memcpy(SPRITE_TILE_MEM + (512 * 16), luigi_jump->tiles, luigi_jump->tiles_len);
    }

    // ***** PHYSIQUE DU SAUT MARIO *****
    if (mario_is_jumping)
    {
        mario_velocity_y += GRAVITY;
        if (mario_velocity_y > MAX_FALL_SPEED)
            mario_velocity_y = MAX_FALL_SPEED;

        y += mario_velocity_y;

        // Vérifier si Mario retombe au sol
        if (y >= mario_ground_y)
        {
            y = mario_ground_y;
            mario_is_jumping = 0;
            mario_velocity_y = 0;
        }
    }

    // ***** PHYSIQUE DU SAUT LUIGI *****
    if (luigi_is_jumping)
    {
        luigi_velocity_y += GRAVITY;
        if (luigi_velocity_y > MAX_FALL_SPEED)
            luigi_velocity_y = MAX_FALL_SPEED;

        luigi_y += luigi_velocity_y;

        // Vérifier si Luigi retombe au sol
        if (luigi_y >= luigi_ground_y)
        {
            luigi_y = luigi_ground_y;
            luigi_is_jumping = 0;
            luigi_velocity_y = 0;
        }
    }

    // Gestion des déplacements et animation Mario
    if ((keys & KEY_RIGHT) && (keys & KEY_UP))
    {
        new_anim = DIR_RU;
        is_moving = 1;
        int dx = (move_counter == 0) ? 2 : 1;
        int dy = (move_counter == 0) ? 2 : 1;
        next_x = x + dx;
        next_y = y - dy;
        if (can_move_to(next_x, next_y))
        {
            x = next_x;
            y = next_y;
        }
    }
    else if ((keys & KEY_LEFT) && (keys & KEY_UP))
    {
        new_anim = DIR_LU;
        is_moving = 1;
        int dx = (move_counter == 0) ? 2 : 1;
        int dy = (move_counter == 0) ? 2 : 1;
        next_x = x - dx;
        next_y = y - dy;
        if (can_move_to(next_x, next_y))
        {
            x = next_x;
            y = next_y;
        }
    }
    else if ((keys & KEY_RIGHT) && (keys & KEY_DOWN))
    {
        new_anim = DIR_RD;
        is_moving = 1;
        int dx = (move_counter == 0) ? 2 : 1;
        int dy = (move_counter == 0) ? 2 : 1;
        next_x = x + dx;
        next_y = y + dy;
        if (can_move_to(next_x, next_y))
        {
            x = next_x;
            y = next_y;
        }
    }
    else if ((keys & KEY_LEFT) && (keys & KEY_DOWN))
    {
        new_anim = DIR_LD;
        is_moving = 1;
        int dx = (move_counter == 0) ? 2 : 1;
        int dy = (move_counter == 0) ? 2 : 1;
        next_x = x - dx;
        next_y = y + dy;
        if (can_move_to(next_x, next_y))
        {
            x = next_x;
            y = next_y;
        }
    }
    else if (keys & KEY_RIGHT)
    {
        new_anim = DIR_R;
        is_moving = 1;
        next_x = x + 2;
        if (can_move_to(next_x, y))
            x = next_x;
    }
    else if (keys & KEY_LEFT)
    {
        new_anim = DIR_L;
        is_moving = 1;
        next_x = x - 2;
        if (can_move_to(next_x, y))
            x = next_x;
    }
    else if (keys & KEY_UP)
    {
        new_anim = DIR_U;
        is_moving = 1;
        next_y = y - 2;
        if (can_move_to(x, next_y))
            y = next_y;
    }
    else if (keys & KEY_DOWN)
    {
        new_anim = DIR_D;
        is_moving = 1;
        next_y = y + 2;
        if (can_move_to(x, next_y))
            y = next_y;
    }

    // Empêche Mario de sortir de la map
    if (x < 0)
        x = 0;
    if (x > MAP_WIDTH - 32)
        x = MAP_WIDTH - 32;
    if (y < 0)
        y = 0;
    if (y > MAP_HEIGHT - 32)
        y = MAP_HEIGHT - 32;

    // Animation Mario
    if (new_anim != current_anim && new_anim != DIR_NONE && !mario_is_jump_animating)
    {
        current_anim = new_anim;
        current = &anims[new_anim];
        frame = 0;
        memcpy(SPRITE_TILE_MEM, current->tiles, current->tiles_len);
    }

    if (is_moving)
    {
        anim_counter++;
        if (anim_counter >= anim_speed)
        {
            anim_counter = 0;
            frame++;
            if (frame >= 8)
                frame = 0;
        }
    }
    else
    {
        frame = 0;
        anim_counter = 0;
        move_counter = 0;
    }

    // Enregistrer la position de Mario dans le trail
    if (is_moving)
    {
        trail[trail_index].x = x;

        if (mario_is_jumping)
        {
            // Enregistrer la position au sol pour Y pendant le saut
            trail[trail_index].y = mario_ground_y;
        }
        else
        {
            trail[trail_index].y = y;
        }

        trail_index = (trail_index + 1) % TRAIL_LENGTH;
        if (trail_count < TRAIL_LENGTH)
            trail_count++;
    }

    // Mise à jour position Luigi selon trail et physique de saut
    if (trail_count >= LUIGI_DISTANCE)
    {
        int luigi_trail_pos = (trail_index - LUIGI_DISTANCE + TRAIL_LENGTH) % TRAIL_LENGTH;

        int old_luigi_x = luigi_x;
        int old_luigi_y = luigi_y;

        // Mise à jour horizontale Luigi
        luigi_x = trail[luigi_trail_pos].x;

        // Mise à jour verticale uniquement si pas en saut
        if (!luigi_is_jumping)
        {
            luigi_y = trail[luigi_trail_pos].y + LUIGI_Y_OFFSET;
        }

        int dx = luigi_x - old_luigi_x;
        int dy = luigi_y - old_luigi_y;

        // Appliquer la physique du saut si Luigi saute
        if (luigi_is_jumping)
        {
            luigi_velocity_y += GRAVITY;
            if (luigi_velocity_y > MAX_FALL_SPEED)
                luigi_velocity_y = MAX_FALL_SPEED;
            luigi_y += luigi_velocity_y;

            dy = luigi_y - old_luigi_y;

            if (luigi_y >= luigi_ground_y)
            {
                luigi_y = luigi_ground_y;
                luigi_is_jumping = 0;
                luigi_velocity_y = 0;
            }
        }

        // Gestion d’animation Luigi
        if (luigi_is_jumping)
        {
            // Conserver l'animation saut (par exemple la dernière horizontale)
        }
        else
        {
            if (dy < 0 && dx == 0)
                luigi_anim = DIR_U;
            else if (dy > 0 && dx == 0)
                luigi_anim = DIR_D;
            else if (dy < 0 && dx > 0)
                luigi_anim = DIR_RU;
            else if (dy < 0 && dx < 0)
                luigi_anim = DIR_LU;
            else if (dy > 0 && dx > 0)
                luigi_anim = DIR_RD;
            else if (dy > 0 && dx < 0)
                luigi_anim = DIR_LD;
            else if (dx > 0)
                luigi_anim = DIR_R;
            else if (dx < 0)
                luigi_anim = DIR_L;
        }

        // Mise à jour des tiles de Luigi
        if (!luigi_is_jump_animating) {
            Animation *luigi_current = &luigi_anims[luigi_anim];
            memcpy(SPRITE_TILE_MEM + (512 * 16), luigi_current->tiles, luigi_current->tiles_len);
        }

        // Animation frames Luigi
        if (dx != 0 || dy != 0)
        {
            luigi_anim_counter++;
            if (luigi_anim_counter >= luigi_anim_speed)
            {
                luigi_anim_counter = 0;
                luigi_frame++;
                if (luigi_frame >= 8)
                    luigi_frame = 0;
            }
        }
        else
        {
            luigi_frame = 0;
            luigi_anim_counter = 0;
        }
    }

    if (mario_is_jump_animating)
    {
        mario_jump_counter++;
        if (mario_jump_counter >= mario_jump_speed)
        {
            mario_jump_counter = 0;
            mario_jump_frame++;
            if (mario_jump_frame >= 2)
            {
                mario_jump_frame = 0; // Boucle l'animation
            }
        }

        // Arrêter l'animation quand Mario retombe au sol
        if (!mario_is_jumping)
        {
            mario_is_jump_animating = 0;
            mario_jump_frame = 0;

            // RECHARGER les tiles de marche après l'atterrissage
            current = &anims[current_anim];
            memcpy(SPRITE_TILE_MEM, current->tiles, current->tiles_len);

            frame = 0;
            anim_counter = 0;
        }
    }

    if (luigi_is_jump_animating)
    {
        luigi_jump_counter++;
        if (luigi_jump_counter >= luigi_jump_speed)
        {
            luigi_jump_counter = 0;
            luigi_jump_frame++;
            if (luigi_jump_frame >= 2)
            {
                luigi_jump_frame = 0; // Boucle l'animation
            }
        }

        // Arrêter l'animation quand Luigi retombe au sol
        if (!luigi_is_jumping)
        {
            luigi_is_jump_animating = 0;
            luigi_jump_frame = 0;

            // RECHARGER les tiles de marche après l'atterrissage
            Animation *luigi_current = &luigi_anims[luigi_anim];
            memcpy(SPRITE_TILE_MEM + (512 * 16), luigi_current->tiles, luigi_current->tiles_len);
        }
    }

    // --- CAMERA AVEC ZONE MORTE ET SCROLL PROGRESSIF ---
    static int camera_y = 0;

    int mario_screen_y = y - camera_y;
    int target_camera_y = camera_y;

    if (mario_screen_y < DEADZONE_TOP)
    {
        target_camera_y = y - DEADZONE_TOP;
    }
    else if (mario_screen_y > DEADZONE_BOTTOM)
    {
        target_camera_y = y - DEADZONE_BOTTOM;
    }

    if (target_camera_y < 0)
    {
        target_camera_y = 0;
    }
    if (target_camera_y > MAP_HEIGHT - SCREEN_HEIGHT)
    {
        target_camera_y = MAP_HEIGHT - SCREEN_HEIGHT;
    }

    if (camera_y < target_camera_y)
    {
        camera_y += 2;
        if (camera_y > target_camera_y)
            camera_y = target_camera_y;
    }
    else if (camera_y > target_camera_y)
    {
        camera_y -= 2;
        if (camera_y < target_camera_y)
            camera_y = target_camera_y;
    }

    REG_BG2VOFS = camera_y;
    REG_BG1VOFS = camera_y;

    mario_screen_y = y - camera_y;
    int luigi_screen_y = luigi_y - camera_y;

    if (y < luigi_y - LUIGI_Y_OFFSET)
    {
        // ===== MARIO =====
        if (mario_is_jump_animating)
        {
            MEM_OAM[7].attr0 = (mario_screen_y - 18) | 0xA000;
            MEM_OAM[7].attr1 = x | 0xC000;
            MEM_OAM[7].attr2 = (mario_jump_frame * 64) | (2 << 10);
        }
        else
        {
            MEM_OAM[7].attr0 = mario_screen_y | 0x2000;
            MEM_OAM[7].attr1 = x | 0x8000;
            MEM_OAM[7].attr2 = (frame * 32) | (2 << 10);
        }

        // ===== LUIGI =====
        if (luigi_is_jump_animating)
        {
            MEM_OAM[6].attr0 = luigi_screen_y | 0xA000;
            MEM_OAM[6].attr1 = luigi_x | 0xC000;
            MEM_OAM[6].attr2 = ((luigi_jump_frame * 64) + 512) | (2 << 10);
        }
        else
        {
            MEM_OAM[6].attr0 = luigi_screen_y | 0xA000;
            MEM_OAM[6].attr1 = luigi_x | 0xC000;
            MEM_OAM[6].attr2 = ((luigi_frame * 64) + 512) | (2 << 10);
        }
    }
    else
    {
        // Même chose inversé avec les corrections
        if (mario_is_jump_animating)
        {
            MEM_OAM[6].attr0 = (mario_screen_y - 18) | 0xA000;
            MEM_OAM[6].attr1 = x | 0xC000;
            MEM_OAM[6].attr2 = (mario_jump_frame * 64) | (2 << 10);
        }
        else
        {
            MEM_OAM[6].attr0 = mario_screen_y | 0x2000;
            MEM_OAM[6].attr1 = x | 0x8000;
            MEM_OAM[6].attr2 = (frame * 32) | (2 << 10);
        }

        if (luigi_is_jump_animating)
        {
            MEM_OAM[7].attr0 = luigi_screen_y | 0xA000;
            MEM_OAM[7].attr1 = luigi_x | 0xC000;
            MEM_OAM[7].attr2 = ((luigi_jump_frame * 64) + 512) | (2 << 10);
        }
        else
        {
            MEM_OAM[7].attr0 = luigi_screen_y | 0xA000;
            MEM_OAM[7].attr1 = luigi_x | 0xC000;
            MEM_OAM[7].attr2 = ((luigi_frame * 64) + 512) | (2 << 10);
        }
    }
}
