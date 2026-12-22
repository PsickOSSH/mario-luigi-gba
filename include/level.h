#ifndef LEVEL_H
#define LEVEL_H

#include "zone.h"

/* Charge le décor d'une zone en mémoire vidéo (à faire écran noir) */
void level_load(const Zone *zone, int camera_x);
/* Charge les colonnes qui deviennent visibles (à appeler pendant le VBlank) */
void level_stream(int camera_x);

#endif
