#include <gba_interrupt.h>
#include <gba_systemcalls.h>
#include "game.h"

int main(void)
{
    irqInit();
    irqEnable(IRQ_VBLANK);

    game_init();

    while (1) {
        VBlankIntrWait();
        game_frame();
    }
}
