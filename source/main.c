#include <gba_input.h>
#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include "hud.h"
#include "level.h"
#include "player.h"
#include "render.h"

int main(void)
{
    irqInit();
    irqEnable(IRQ_VBLANK);

    level_init();
    player_init();
    render_init();
    hud_init();

    while (1) {
        VBlankIntrWait();
        render_flush();

        scanKeys();
        player_update(keysHeld(), keysDown());
        render_prepare();
    }
}
