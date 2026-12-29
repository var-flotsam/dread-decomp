#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/AnimTime.h"
#include "game/UnkRefObj_b257a.h"
#include "types.h"

struct UnkActionAsset_l70dffc;

struct UnkStartArgs_l70dffc {
    UnkRefObj_b257a* obj;
    UnkActionAsset_l70dffc* action;  // 0x8
    u32 flags;                       // 0x10
    u32 layers;                      // 0x14
    s32 idx;                         // 0x18
    ActionBlendTime time;            // 0x20
    f32 start;                       // 0x30
    bool same_group;                 // 0x34

    UnkStartArgs_l70dffc()
        : obj(nullptr), action(nullptr), flags(0), layers(base::global::timeline::AllLayers().bits) {}
    ~UnkStartArgs_l70dffc() {
        if (obj)
            obj->Release();
    }
};
