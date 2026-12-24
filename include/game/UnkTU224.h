#pragma once

// UnkTU224: functions and globals of this translation unit that other files use (tools/tu_map.py unit 224,
// 0x710019c69c-0x710019dcac). One declaration per symbol: include this instead of declaring one.
// Inferred names, layouts and comments are unchecked unless marked.
#include "types.h"
extern char g_unk_7101a1e278[];  // A vtable.

template <class T>
struct UnkFrameVector;  // a vector whose element access grows it (game/UnkFrameSource.cpp)
struct UnkFramePair;    // its pair element (game/UnkFrameSource.cpp)
UnkFramePair* fn_710019cf9c(UnkFrameVector<UnkFramePair>* v, u32 index);
