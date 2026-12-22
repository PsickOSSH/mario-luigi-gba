#ifndef HW_H
#define HW_H

#include <gba_types.h>

typedef struct {
    u16 attr0, attr1, attr2, pad;
} ObjAttr;


#define OAM ((volatile ObjAttr *)0x07000000)
#define OBJ_PALETTE ((u16 *)0x05000200)
/* n = numéro de tuile (32 octets) */
#define OBJ_TILE(n) ((u16 *)0x06010000 + (n) * 16)

#endif
