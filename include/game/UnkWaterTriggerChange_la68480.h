#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkResolvedLink.h"
#include "types.h"

struct UnkPolygon2D;
struct UnkStruct_710024fa0c;

struct UnkWaterTriggerChange_la68480 {
    u8 pad_0x0[0x40];
    f32 elapsed;  // 0x40
    bool active;  // 0x44
    u8 pad_0x45[0x3];
    UnkPolygon2D* field_0x48;
    u8 pad_0x50[0x8];
    UnkStruct_710024fa0c* firstComponent;   // 0x58
    UnkStruct_710024fa0c* secondComponent;  // 0x60
    u8 pad_0x68[0x38];
    UnkWaterTriggerChange_la68480* field_0xa0;
    UnkResolvedLink<void> first;    // 0xa8
    UnkResolvedLink<void> second;   // 0xe8
    UnkResolvedLink<void> chained;  // 0x128
    f32 duration;                   // 0x168
    u8 pad_0x16c[0x4];
    f32 endLevel;     // 0x170
    f32 secondLevel;  // 0x174
    f32 startLevel;   // 0x178

    // What is left of the change's time.
    f32 TimeLeft() const {
        f32 left = duration - elapsed;
        if (left <= 0.0f)
            return 0.0f;
        return left >= duration ? duration : left;
    }
};
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la68480, field_0xa0) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la68480, duration) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la68480, startLevel) == 0x178, "layout");
