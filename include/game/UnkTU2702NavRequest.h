#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU2702NavOptions.h"
#include "game/UnkTU2702OptValue.h"
#include "types.h"

struct UnkTU2702NavRequest : UnkTU2702NavOptions {  // vtable g_unk_7101a264d0
    virtual void vf_0x0();
    UnkTU2702OptValue field_0x3c[8];
    base::math::Vector3 field_0x7c{0.0f, 0.0f, 0.0f};
    bool has_0x88 = false;
    u32 field_0x8c;
    bool has_0x90 = false;
    bool field_0x91;
    bool has_0x92 = false;
    bool field_0x93;
    bool has_0x94 = false;
    u32 field_0x98;
    bool has_0x9c = false;
    bool field_0x9d;
    bool has_0x9e = false;
    bool field_0x9f;
    bool has_0xa0 = false;
    u64 field_0xa8 = 0;
    u64 field_0xb0 = 0;
    bool has_0xb8 = false;
    u64 field_0xc0 = 0;
    u64 field_0xc8 = 0;
    bool has_0xd0 = false;
    base::global::CRntVector<base::math::Vector3> points{15};  // 0xd8
    bool field_0x100 = false;
    bool field_0x101;
    bool has_0x102 = false;
    bool field_0x103;
    bool has_0x104 = false;
    bool field_0x105;
    bool has_0x106 = false;

    UnkTU2702NavRequest() { kind = 2; }
    ~UnkTU2702NavRequest() { points.Free(); }
};
static_assert(__builtin_offsetof(UnkTU2702NavRequest, kind) == 0x34, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, field_0x7c) == 0x7c, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, has_0xa0) == 0xa0, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, field_0xa8) == 0xa8, "");
static_assert(__builtin_offsetof(UnkTU2702NavRequest, points) == 0xd8, "");
static_assert(sizeof(UnkTU2702NavRequest) == 0x108, "");
