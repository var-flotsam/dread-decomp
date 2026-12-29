#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkBillboardDrawable.h"
#include "game/UnkSphere.h"
#include "types.h"

struct UnkBillboardMaterial {
    u8 pad_0x0[0x18];
    u32 field_0x18;
    base::global::CStrId field_0x20;
    u8 pad_0x28[0xc];
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u8 pad_0x40[0x68];
    bool field_0xa8;
    u8 pad_0xa9[0x2e7];
    u64 field_0x390;
};

struct UnkBillboardPart {
    UnkBillboardDrawable* drawable;
    UnkBillboardMaterial* material;
    void* field_0x10;
    u32 field_0x18;
    u16 field_0x1c;
};
static_assert(sizeof(UnkBillboardPart) == 0x20, "UnkBillboardPart placeholder layout");

struct UnkColor4 {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
};

struct UnkBillboardFrame {
    f32 field_0x0[16];
    f32 field_0x40[3];
    bool field_0x4c;

    UnkBillboardFrame() {
        for (f32& f : field_0x0)
            f = 0.0f;
        for (f32& f : field_0x40)
            f = 0.0f;
        field_0x4c = false;
    }
};

struct UnkBillboardState {
    bool field_0x0;
    UnkBillboardFrame frame;  // 0x4
    u32 field_0x54;
    f32 field_0x58[6];
};
static_assert(sizeof(UnkBillboardState) == 0x70, "UnkBillboardState placeholder layout");

struct UnkBillboardParams {
    u64 field_0x0;
    u32 field_0x8;
    f32 field_0xc[7];
    u32 field_0x28;
    u32 field_0x2c[5];

    void Reset() {
        field_0x0 = 0;
        field_0x8 = 0;
        field_0xc[0] = 1.0f;
        field_0xc[1] = 1.0f;
        field_0xc[2] = 0.0f;
        field_0xc[3] = 0.0f;
        field_0xc[4] = 0.0f;
        field_0xc[5] = 0.0f;
        field_0xc[6] = 0.0f;
        field_0x28 = 1;
        for (u32& w : field_0x2c)
            w = 0;
    }
};
static_assert(sizeof(UnkBillboardParams) == 0x40, "UnkBillboardParams placeholder layout");

struct UnkBillboardPair {
    f32 a;
    f32 b;
};

struct UnkBillboard {
    u32 field_0x0;
    u32 field_0x4;
    s32 field_0x8;
    u32 field_0xc;
    UnkBillboard* field_0x10;
    u32 field_0x18;
    u32 field_0x1c;
    UnkSphere sphere;  // 0x20
    bool field_0x70;
    u64 field_0x78;
    UnkBillboardDrawable drawable;  // 0x80
    UnkBillboardMaterial* material;  // 0x1a8
    UnkBillboardPart part;  // 0x1b0
    u8 block_0x1d0[0x5c];
    UnkBillboardState state;  // 0x22c
    UnkBillboardParams params;  // 0x2a0
    u64 field_0x2e0;
    base::global::CStrId field_0x2e8;
    u32 field_0x2f0;
    u32 field_0x2f4;
    u32 field_0x2f8;
    UnkColor4 field_0x2fc;
    UnkColor4 field_0x30c;
    UnkColor4 field_0x31c;
    f32 field_0x32c[6];
    UnkBillboardPair field_0x344;
    UnkBillboardPair field_0x34c;
    f32 field_0x354;
    u64 field_0x358;
    u64 field_0x360;
    u64 field_0x368;
    bool field_0x370;
    bool field_0x371;
    u16 field_0x372;
    u8 field_0x374;
    bool field_0x375;

    void Refresh() {
        field_0x2e0 = material->field_0x390;
        field_0x2e8 = material->field_0x20;
    }
    void SetMaterial(UnkBillboardMaterial* m) {
        material = m;
        part.material = m;
        Refresh();
    }
};
static_assert(__builtin_offsetof(UnkBillboard, material) == 0x1a8, "UnkBillboard placeholder layout");
static_assert(__builtin_offsetof(UnkBillboard, state) == 0x22c, "UnkBillboard placeholder layout");
static_assert(__builtin_offsetof(UnkBillboard, params) == 0x2a0, "UnkBillboard placeholder layout");
static_assert(__builtin_offsetof(UnkBillboard, field_0x2e8) == 0x2e8, "UnkBillboard placeholder layout");
static_assert(__builtin_offsetof(UnkBillboard, field_0x358) == 0x358, "UnkBillboard placeholder layout");
static_assert(sizeof(UnkBillboard) == 0x378, "UnkBillboard placeholder layout");
