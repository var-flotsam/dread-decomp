#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2611.h"
#include "types.h"

struct UnkSubAreaRecord_0x188 {
    u8 data[0x188];
    UnkSubAreaRecord_0x188() { fn_7100fa99bc(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this)); }
    UnkSubAreaRecord_0x188(UnkSubAreaRecord_0x188&& other) {
        fn_7100fab18c(reinterpret_cast<UnkGeneratorRecord_ovb0120*>(this),
                      reinterpret_cast<UnkGeneratorRecord_ovb0120*>(&other));
    }
    ~UnkSubAreaRecord_0x188() { fn_7100faa3d8(this); }
};
