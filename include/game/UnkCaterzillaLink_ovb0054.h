#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "game/UnkCaterzillaTargetRef_ovb0054.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCaterzillaLink_ovb0054 {
    u8 pad_0x0[0x8];
    u8 property[0x28];  // 0x8
    u32 state;          // 0x30
    u8 pad_0x34[0x4];
    UnkCaterzillaTargetRef_ovb0054* target;  // 0x38, a base::CountedRef

    UnkCaterzillaTargetRef_ovb0054* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(property);
                fn_7100234f78(reinterpret_cast<base::CountedRef*>(&target),
                              reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        return target;
    }
};
