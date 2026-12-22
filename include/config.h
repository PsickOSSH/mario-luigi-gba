#ifndef CONFIG_H
#define CONFIG_H

#define SCREEN_WIDTH 240
#define SCREEN_HEIGHT 160

#define TILE_SIZE 8

/* Déplacement */
#define SPRITE_SIZE 32

/* Collisions : seuls les pieds de Mario comptent (relatif au sprite) */
#define HITBOX_X 8
#define HITBOX_Y 24
#define HITBOX_W 16
#define HITBOX_H 8
#define LUIGI_DELAY 10      /* retard de Luigi, en pas de Mario */
#define LUIGI_Y_OFFSET (-18)

/* Saut : valeurs x256 (virgule fixe) */
#define JUMP_FORCE 1152 /* 4,5 px par image */
#define GRAVITY 96      /* 0,375 px par image */
#define JUMP_TURN_WINDOW 5 /* images où Luigi prend la direction appuyée */

/* Animations : durée d'une pose, en images */
#define WALK_DELAY 3
#define WALK_FRAMES 8
#define JUMP_DELAY 5
#define JUMP_FRAMES 2

/* Caméra : position du sprite de Mario à l'écran qui ne fait pas bouger la caméra */
#define DEADZONE_LEFT 88
#define DEADZONE_RIGHT 120
#define DEADZONE_TOP 50
#define DEADZONE_BOTTOM 76
#define CAMERA_SPEED 2

/* Fondu au noir entre deux zones, en images */
#define FADE_STEPS 16

#endif
