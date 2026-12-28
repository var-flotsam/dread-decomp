#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimListenerSet_l1757f4.h"
#include "game/UnkAnimOwned_l1757f4.h"
#include "game/UnkResourceRef_l1757f4.h"
#include "game/UnkTU39.h"
#include "types.h"

// The pool list at +0x4c0 (an out-of-line base::refl_PoolListCtor).
struct UnkAnimPoolTag_l1757f4;
template <>
struct base::UnkPoolListTraits<UnkAnimPoolTag_l1757f4> {
    static char* vtable() { return g_unk_7101cb4840; }
    static char* base_vtable() { return g_unk_7101cb4860; }
};

struct UnkAnimState_l1757f4 {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkAnimOwned_l1757f4* owned;  // 0x40
    base::global::CRntVector<UnkResourceRef_l1757f4> resources;  // 0x48
    u64 field_0x70;
    u32 field_0x78;
    base::global::CRntVector<void*> field_0x80;  // 0x80 to 0x108: destroyed together by fn_710050e8e4
    base::global::CRntFile stream;     // 0xa8
    base::global::CRntVector<void*> field_0xe0;
    u8 field_0x108[0x70];
    u8 field_0x178[0x70];
    u8 field_0x1e8[0x70];
    u8 record[0x5c];  // 0x258
    u32 field_0x2b4;
    base::global::CStrId name_a;  // 0x2b8
    base::global::CStrId name_b;  // 0x2c0
    u32 field_0x2c8;
    u8 pad_0x2cc[4];
    u8 field_0x2d0[0xb0];
    u8 field_0x380[0xb0];
    UnkAnimListenerSet_l1757f4 listeners;  // 0x430
    u8 field_0x4b8;
    u8 pad_0x4b9;
    u8 field_0x4ba;
    u8 pad_0x4bb[5];
    base::UnkPoolList<UnkAnimPoolTag_l1757f4, 8, 0x10> pool;  // 0x4c0
};
