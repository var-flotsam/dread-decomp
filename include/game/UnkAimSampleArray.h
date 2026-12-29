#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkAimSample_b8fb48.h"
#include "types.h"

// An array of samples that grows through fn_7100467cc4.
struct UnkAimSampleArray {
    UnkAimSample_b8fb48* data;  // 0x0
    u32 count;                  // 0x8
    u32 capacity;               // 0xc
    u32 growStep;               // 0x10
    bool autoGrow;              // 0x14

    // The index of the first sample whose `time` is `key`, or the count when there is none.
    u32 Find(f32 key) const {
        u32 index = 0;
        for (const UnkAimSample_b8fb48 *it = data, *end = data + count; it != end; ++it) {
            const bool found = it->time == key;
            index += !found;
            if (found)
                break;
        }
        return index;
    }

    UnkAimSample_b8fb48& At(u32 index) {
        if (autoGrow && index >= count) {
            u32 newCapacity = capacity;
            if (index >= newCapacity && growStep != 0)
                newCapacity = (index / growStep + 1) * growStep;
            UnkAimSamples_b8fb48* self = reinterpret_cast<UnkAimSamples_b8fb48*>(this);
            fn_7100467cc4(self, newCapacity);
            u32 newCount = index + 1;
            fn_7100467cc4(self, newCount);
            for (u32 i = count; i < newCount; i++)
                new (&data[i]) UnkAimSample_b8fb48(0.0f);
            count = newCount;
        }
        return data[index];
    }
};
