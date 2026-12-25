// UnkTU46: maps a single pad button bit to its button id (0 when unknown).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "types.h"

s32 fn_710006e7a4(UnkNoArg self, s32 button) {
    s32 id = 0;
    switch (button) {
    case 0x2: id = 1; break;
    case 0x8000: id = 0x17; break;
    case 0x200000: id = 8; break;
    case 0x1000: id = 5; break;
    case 0x80: id = 0xf; break;
    case 0x20000: id = 0x17; break;
    case 0x400: id = 2; break;
    case 0x40000: id = 2; break;
    case 0x4: id = 0xb; break;
    case 0x8: id = 0xa; break;
    case 0x10: id = 0xe; break;
    case 0x20: id = 0xc; break;
    case 0x2000: id = 4; break;
    case 0x100: id = 7; break;
    case 0x200: id = 6; break;
    case 0x100000: id = 9; break;
    case 0x800: id = 3; break;
    case 0x40: id = 0xd; break;
    case 0x4000: id = 0x15; break;
    case 0x10000: id = 0x15; break;
    }
    return id;
}
