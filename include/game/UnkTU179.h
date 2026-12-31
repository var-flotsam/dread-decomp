#pragma once

// UnkTU179: functions of this translation unit that other files call (tools/tu_map.py unit 179,
// 0x710015c12c-0x710015c51c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBoundTarget;
struct UnkEntry_71001cdba4;
struct UnkHandle;
// The format fn_710015c1e0 takes: a class passed by value with a copy constructor of its own, so
// each call has a stack slot for it.
struct UnkFormat_710015c1e0 {
    s32 value;

    UnkFormat_710015c1e0(s32 value_) : value(value_) {}
    UnkFormat_710015c1e0(const UnkFormat_710015c1e0& other) : value(other.value) {}
};
void fn_710015c1e0(UnkHandle** out, s32 width, s32 height, s32 count, UnkFormat_710015c1e0 format);
// Releases a handle fn_710015c1e0 made.
void fn_710015c250(UnkHandle* handle);
void fn_710015c2d0(UnkEntry_71001cdba4* entry);
void* fn_710015c450(UnkBoundTarget* target);
s32 fn_710015c460();
void fn_710015c420(void* object, u32* w, u32* h);
