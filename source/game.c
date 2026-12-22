#include <gba_input.h>
#include <gba_video.h>
#include "config.h"
#include "game.h"
#include "hud.h"
#include "hw.h"
#include "player.h"
#include "render.h"
#include "zone.h"

enum { PLAYING, FADING_OUT, FADING_IN };

static int state = PLAYING;
static int fade;
static const Exit *taken;

static void set_fade(int level)
{
    REG_BLDCNT = level > 0 ? 0xFF : 0; /* éclaircissement négatif sur tout */
    REG_BLDY = level;
}

void game_init(void)
{
    zone_set(ZONE_KINGDOM_2);
    player_init();
    render_init();
    hud_init();
    render_enter_zone();
}

void game_frame(void)
{
    render_flush();

    scanKeys();
    u16 held = keysHeld();
    u16 pressed = keysDown();

    if (state == PLAYING) {
        player_update(held, pressed);
        taken = zone_exit_at(mario.x + HITBOX_X, mario.y + HITBOX_Y,
                             mario.x + HITBOX_X + HITBOX_W - 1,
                             mario.y + HITBOX_Y + HITBOX_H - 1);
        if (taken) {
            state = FADING_OUT;
            fade = 0;
        }
    } else {
        player_update(0, 0); /* les sauts en cours se terminent */
        if (state == FADING_OUT) {
            set_fade(++fade);
            if (fade >= FADE_STEPS) {
                /* écran noir : on peut changer de zone sans que ça se voie */
                zone_set(taken->dest_zone);
                player_place(taken->dest_x, taken->dest_y);
                render_enter_zone();
                state = FADING_IN;
            }
        } else {
            set_fade(--fade);
            if (fade <= 0)
                state = PLAYING;
        }
    }

    render_prepare();
}
