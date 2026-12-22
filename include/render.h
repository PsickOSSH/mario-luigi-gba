#ifndef RENDER_H
#define RENDER_H

void render_init(void);
void render_enter_zone(void); /* à appeler après zone_set et player_place */
void render_prepare(void); /* calcule l'image suivante */
void render_flush(void);   /* l'envoie à l'écran, pendant le VBlank */

#endif
