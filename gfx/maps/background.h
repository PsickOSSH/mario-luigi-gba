
//{{BLOCK(background)

//======================================================================
//
//	background, 240x320@8, 
//	+ palette 256 entries, not compressed
//	+ 185 tiles (t|f reduced) not compressed
//	+ regular map (flat), not compressed, 30x40 
//	Total size: 512 + 11840 + 2400 = 14752
//
//	Time-stamp: 2025-11-12, 18:37:53
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_BACKGROUND_H
#define GRIT_BACKGROUND_H

#define backgroundTilesLen 11840
extern const unsigned char backgroundTiles[11840];

#define backgroundMapLen 2400
extern const unsigned short backgroundMap[1200];

#define backgroundPalLen 512
extern const unsigned short backgroundPal[256];

#endif // GRIT_BACKGROUND_H

//}}BLOCK(background)
