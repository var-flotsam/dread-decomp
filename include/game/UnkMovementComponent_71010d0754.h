#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkInitRecord_0x5c.h"
#include "base/math/Vector3.h"
#include "game/CComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkBlock_71010d0754.h"
#include "types.h"

struct UnkMovementComponent_71010d0754;

struct UnkMovementComponentVtable_71010d0754 {
    void* pad_0x0[3];
    void (*vf_0x18)(UnkMovementComponent_71010d0754* self);
    void* pad_0x20[64];
    void (*vf_0x220)(UnkMovementComponent_71010d0754* self);
};
static_assert(__builtin_offsetof(UnkMovementComponentVtable_71010d0754, vf_0x220) == 0x220,
              "UnkMovementComponentVtable_71010d0754 layout");

struct UnkMovementComponentBase_71010d0754 {
    UnkMovementComponentVtable_71010d0754* vtable;
    u8 pad_0x8[0x38];

    UnkMovementComponentBase_71010d0754() {
        fn_71010c4148(reinterpret_cast<UnkStateObject*>(this));
        vtable = reinterpret_cast<UnkMovementComponentVtable_71010d0754*>(g_unk_7101cb09f8 + 0x10);
    }
};

struct UnkBlock_7100025624 {
    u8 bytes[0x5c];

    UnkBlock_7100025624() { fn_7100025624(this); }
};

// Three floats, all one at first.
struct UnkOnes3_71010d0754 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;

    UnkOnes3_71010d0754() { field_0x0 = field_0x4 = field_0x8 = 1.0f; }
};

// CMovementComponent, as its constructor (fn_71010d0754) builds it.
struct UnkMovementComponent_71010d0754 : UnkMovementComponentBase_71010d0754 {
    base::math::Vector3 field_0x40{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x4c{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x58{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x64{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x70{0.0f, 0.0f, 0.0f};
    f32 field_0x7c;
    f32 field_0x80;
    base::math::Vector3 field_0x84{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x90{0.0f, 0.0f, 0.0f};
    UnkBlock_7100025624 field_0x9c;
    bool field_0xf8;
    bool field_0xf9;
    bool field_0xfa;
    f32 field_0xfc;
    f32 field_0x100;
    bool field_0x104;
    f32 field_0x108;
    base::math::Vector3 field_0x10c{0.0f, 0.0f, 0.0f};
    f32 field_0x118;
    base::math::Vector3 field_0x11c{0.0f, 0.0f, 0.0f};
    UnkBlock_71010d0754 field_0x128;
    bool field_0x170 = false;
    bool field_0x171 = false;
    f32 field_0x174 = 0.0f;
    UnkBlock_71010d0754 field_0x178;
    bool field_0x1c0 = false;
    bool field_0x1c1 = false;
    f32 field_0x1c4 = 0.0f;
    base::math::Vector3 field_0x1c8{0.0f, 0.0f, 0.0f};
    bool field_0x1d4 = false;
    base::math::Vector3 field_0x1d8{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x1e4{0.0f, 0.0f, 0.0f};
    bool field_0x1f0 = false;
    void* field_0x1f8;
    f32 field_0x200 = 0.0f;
    f32 field_0x204 = 0.0f;
    base::math::Vector3 field_0x208{0.0f, 0.0f, 0.0f};
    base::math::Vector3 field_0x214{0.0f, 0.0f, 0.0f};
    UnkOnes3_71010d0754 field_0x220;
    f32 field_0x22c = 0.0f;

    UnkMovementComponent_71010d0754() {
        field_0x70 = base::math::Vector3(1.0f, 0.0f, 0.0f);
        field_0x40 = base::math::Vector3(1.0f, 0.0f, 0.0f);
        field_0x4c = base::math::Vector3(1.0f, 0.0f, 0.0f);
        field_0x58 = base::math::Vector3(1.0f, 0.0f, 0.0f);
        field_0x64 = base::math::Vector3(1.0f, 0.0f, 0.0f);
        field_0x208 = base::math::Vector3(0.0f, 0.0f, 0.0f);
        field_0xf8 = true;
        field_0xf9 = false;
        field_0x7c = 0.0f;
        field_0x80 = 0.0f;
        field_0x1d8 = base::math::Vector3(0.0f, 0.0f, 0.0f);
        field_0xfa = false;
        field_0xfc = 0.0f;
        field_0x100 = 0.0f;
        field_0x104 = true;
        field_0x10c = base::math::Vector3(0.0f, 0.0f, 0.0f);
        field_0x118 = 0.0f;
        vtable->vf_0x220(this);
        field_0x1c8 = base::math::Vector3(0.0f, 0.0f, 0.0f);
        field_0x108 = 2200.0f;
    }
};
static_assert(__builtin_offsetof(UnkMovementComponent_71010d0754, field_0x9c) == 0x9c,
              "UnkMovementComponent_71010d0754 layout");
static_assert(__builtin_offsetof(UnkMovementComponent_71010d0754, field_0x128) == 0x128,
              "UnkMovementComponent_71010d0754 layout");
static_assert(__builtin_offsetof(UnkMovementComponent_71010d0754, field_0x178) == 0x178,
              "UnkMovementComponent_71010d0754 layout");
static_assert(__builtin_offsetof(UnkMovementComponent_71010d0754, field_0x1d8) == 0x1d8,
              "UnkMovementComponent_71010d0754 layout");
static_assert(__builtin_offsetof(UnkMovementComponent_71010d0754, field_0x22c) == 0x22c,
              "UnkMovementComponent_71010d0754 layout");
