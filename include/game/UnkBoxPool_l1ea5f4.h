#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/math/Matrix44.h"
#include "game/UnkSphere.h"
#include "game/UnkTU269.h"
#include "types.h"

struct UnkFlagOwner;

struct UnkBoxModel269 {
    u8 pad_0x0[0x78];
    UnkFlagOwner* animation;  // 0x78
};

struct UnkBoxEntry269 {
    UnkBoxModel269* model;
    base::math::Matrix44 matrix;  // 0x8
    UnkSphere sphere;             // 0x48
    s64 field_0x98;

    ~UnkBoxEntry269() { fn_7100216934(reinterpret_cast<char*>(&sphere)); }
};
static_assert(sizeof(UnkBoxEntry269) == 0xa0, "UnkBoxEntry269 layout");

struct UnkModelSet269 {
    UnkBoxModel269* models[100];
    u32 count;

    void Clear() {
        for (u32 i = 0; i < count; ++i)
            models[i] = nullptr;
        count = 0;
    }

    bool Contains(const UnkBoxModel269* model) const {
        for (u32 i = 0; i < count; ++i)
            if (models[i] == model)
                return true;
        return false;
    }

    void Add(UnkBoxModel269* model) {
        if (count < 99 && !Contains(model)) {
            models[count] = model;
            ++count;
        }
    }
};
static_assert(sizeof(UnkModelSet269) == 0x328, "UnkModelSet269 layout");

struct UnkBoxPool_l1ea5f4 {
    void* vtable;
    bool enabled;  // 0x8
    u8 pad_0x9[0x807];
    UnkBoxEntry269 entries[256];   // 0x810
    UnkBoxEntry269* seen[0x100];   // 0xa810
    UnkBoxEntry269* boxes[0x100];  // 0xb010
    u32 field_0xb810;
    u32 seen_count;                // 0xb814
    u32 box_count;                 // 0xb818
    bool locked;                   // 0xb81c
    UnkModelSet269 models;         // 0xb820

    ~UnkBoxPool_l1ea5f4() { vtable = g_unk_7101a1ee90 + 0x10; }
};
static_assert(__builtin_offsetof(UnkBoxPool_l1ea5f4, field_0xb810) == 0xb810, "UnkBoxPool_l1ea5f4 layout");
static_assert(__builtin_offsetof(UnkBoxPool_l1ea5f4, models) == 0xb820, "UnkBoxPool_l1ea5f4 layout");
