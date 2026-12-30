#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

// An element of UnkMarkArray_b256 (game/UnkMarkArray_b256.h).
struct UnkMark_b256 {
    u32 field_0x8, field_0xc, field_0x10;
    f32 x, y, z;
    WeakHandle* handle;  // 0x20
    u8 field_0x28;

    UnkMark_b256(const f32* v, bool f)
        : field_0x8(0), field_0xc(0), field_0x10(0), x(v[0]), y(v[1]), z(v[2]), handle(nullptr),
          field_0x28(f) {}
    UnkMark_b256(const UnkMark_b256& o)
        : field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10), x(o.x), y(o.y), z(o.z),
          handle(nullptr) {
        AssignRef(&handle, o.handle);
        __builtin_memcpy(&field_0x28, &o.field_0x28, 1);
    }
    virtual ~UnkMark_b256() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};
static_assert(sizeof(UnkMark_b256) == 0x30, "UnkMark_b256 layout");
