#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/sound/CMusicManager.h"
#include "types.h"

// The music manager's slot array (game/sound/CMusicManager.h).
struct UnkMusicSlotArray {
    UnkMusicSlot_0x38* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool autoGrow;

    inline UnkMusicSlot_0x38& operator[](u32 index) {
        if (autoGrow && count <= index) {
            u32 n = capacity;
            if (capacity <= index && step != 0)
                n = (index / step + 1) * step;
            auto* v = reinterpret_cast<base::global::CRntVector<UnkMusicSlot_0x38>*>(this);
            fn_7100fde040(v, n);
            fn_7100fde040(v, index + 1);
            for (u32 i = count; i < index + 1; ++i)
                new (&data[i]) UnkMusicSlot_0x38();
            count = index + 1;
        }
        return data[index];
    }
};
