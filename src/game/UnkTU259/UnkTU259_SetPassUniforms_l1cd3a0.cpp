// Unit 259 (the graphics system): for the current program's pixel stage, sets every constant that holds for a
// whole pass and that the program has (the view matrices, the fog, the depth bias, the decal fades, the ambient
// colours), then the constants registered by name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU211.h"
#include "game/UnkTU230.h"
#include "types.h"

#define HIDDEN __attribute__((visibility("hidden")))

using base::global::StringPoolEntry;
using base::math::Matrix44;

struct UnkGfxStrId;

struct UnkDepthBias_l1d36bc {
    f32 field_0x0;
    f32 field_0x4;
};
extern HIDDEN UnkDepthBias_l1d36bc g_unk_7101a1e764;
extern HIDDEN f32 g_unk_7101a1e76c;
extern HIDDEN f32 g_unk_716e589b40;

struct UnkNamedConstant_l1cd3a0 {
    StringPoolEntry* name;
    f32 values[4];
};

// The colours and the fog of the scene.
struct UnkShade_l1cd3a0 {
    f32 field_0x0[4];
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    u8 pad_0x20[0x18];
    f32 field_0x38[3];
    u8 pad_0x44[0x13c - 0x44];
    f32 color_scale;      // 0x13c
    f32 color[4];         // 0x140
    f32 field_0x150[2];
    u8 pad_0x158[0x8];
    f32 field_0x160;
    f32 color2[4];        // 0x164
};
static_assert(sizeof(UnkShade_l1cd3a0) == 0x174, "layout");

struct UnkRanges_l1cd3a0 {
    f32 field_0x0[3];
    u8 pad_0xc[0x4];
    f32 field_0x10[2];
    u8 pad_0x18[0x8];
    f32 field_0x20[3];
    u8 pad_0x2c[0x4];
    f32 field_0x30[3];
};

struct UnkCurrentProgram_l1cd3a0 {
    UnkUniformTables* uniforms;
    void* program;
};

struct UnkFlags_l1cd3a0 {
    bool field_0x0;
    u8 pad_0x1[0x2];
    bool fog;  // 0x3
    u8 pad_0x4[0x2];
    bool field_0x6;
    u8 pad_0x7[0x9];
    bool field_0x10;
};

// The graphics system (src/engine/UnkGraphicsSystem.cpp) as this reads it.
struct UnkPassSystem_l1cd3a0 {
    u8 pad_0x0[0x8];
    UnkNamedConstant_l1cd3a0* constants;  // 0x8
    u8 pad_0x10[0x8];
    u32 constant_count;  // 0x18
    u8 pad_0x1c[0x317a998 - 0x1c];
    u32 kind;  // 0x317a998
    u8 pad_0x317a99c[0x317aae0 - 0x317a99c];
    UnkShade_l1cd3a0 shade;    // 0x317aae0
    UnkRanges_l1cd3a0 ranges;  // 0x317ac54
    u8 pad_0x317ac90[0x38];
    Matrix44 matrices[4];  // 0x317acc8
    u8 pad_0x317adc8[0x1a0];
    UnkCurrentProgram_l1cd3a0 current;  // 0x317af68
    u8 pad_0x317af78[0x318366d - 0x317af78];
    UnkFlags_l1cd3a0 flags;  // 0x318366d
};
static_assert(__builtin_offsetof(UnkPassSystem_l1cd3a0, shade) == 0x317aae0, "layout");
static_assert(__builtin_offsetof(UnkPassSystem_l1cd3a0, matrices) == 0x317acc8, "layout");
static_assert(__builtin_offsetof(UnkPassSystem_l1cd3a0, current) == 0x317af68, "layout");
static_assert(__builtin_offsetof(UnkPassSystem_l1cd3a0, flags) == 0x318366d, "layout");

// The decal manager as this reads it.
struct UnkDecalFades_l1d36bc {
    u8 pad_0x0[0xb0];
    f32 field_0xb0;
    f32 field_0xb4;
};
static inline const UnkDecalFades_l1d36bc* DecalFades() {
    return reinterpret_cast<const UnkDecalFades_l1d36bc*>(g_unk_716e352450);
}

static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

static inline f32 Clamp01(f32 v) {
    if (v <= 0.0f)
        return 0.0f;
    return v >= 1.0f ? 1.0f : v;
}

// The fog's three rows; the first two stay neutral while it is off.
struct UnkFogRows_l1cd3a0 {
    f32 values[12];

    UnkFogRows_l1cd3a0(const UnkShade_l1cd3a0& shade, const UnkFlags_l1cd3a0& flags)
        : values{1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1000.0f,
                 shade.field_0x38[0], shade.field_0x38[1], shade.field_0x38[2] + 0.01f, 0.0f} {
        if (flags.fog) {
            values[0] = shade.field_0x0[0];
            values[1] = shade.field_0x0[1];
            values[2] = shade.field_0x0[2];
            values[3] = shade.field_0x0[3];
            values[4] = 1.0f - shade.field_0x10;
            values[5] = Max(shade.field_0x14, 0.0f);
            values[6] = shade.field_0x18;
            values[7] = shade.field_0x1c;
        }
    }
};

void fn_71001cd3a0(UnkPassSystem_l1cd3a0* self) {
    UnkCurrentProgram_l1cd3a0& current = self->current;
    UnkFlags_l1cd3a0& flags = self->flags;
    UnkShade_l1cd3a0& shade = self->shade;
    UnkRanges_l1cd3a0& ranges = self->ranges;

    u64 location;
    if (fn_71001aa0b4(current.program, 1, 0, &location))
        fn_710015e4b0(current.uniforms, 1, location, 4, 1, &self->matrices[0], 1);
    if (fn_71001aa0b4(current.program, 1, 1, &location))
        fn_710015e4b0(current.uniforms, 1, location, 4, 1, &self->matrices[1], 1);
    if (fn_71001aa0b4(current.program, 1, 0xc, &location))
        fn_710015e4b0(current.uniforms, 1, location, 4, 1, &self->matrices[2], 1);
    if (fn_71001aa0b4(current.program, 1, 0xd, &location))
        fn_710015e4b0(current.uniforms, 1, location, 4, 1, &self->matrices[3], 1);
    if (fn_71001aa0b4(current.program, 1, 0x5f, &location))
        fn_710015e1f0(current.uniforms, 1, location, 1, &g_unk_7101a1e76c);
    if (fn_71001aa0b4(current.program, 1, 0x8a, &location)) {
        UnkFogRows_l1cd3a0 rows(shade, flags);
        fn_710015e2d0(current.uniforms, 1, location, 4, 3, rows.values);
    }
    if (fn_71001aa0b4(current.program, 1, 0xf2, &location)) {
        f32 main_bias = g_unk_7101a1e764.field_0x0;
        f32 other_bias = g_unk_7101a1e764.field_0x4;
        f32 bias = Max(main_bias, 1.0f);
        if (self->kind != 1 && self->kind != 0x10)
            bias = Max(other_bias, 1.0f);
        f32 depth[4] = {1.0f, g_unk_716e589b40, bias, 0.0f};
        fn_710015e1f0(current.uniforms, 1, location, 3, depth);
    }
    if (fn_71001aa0b4(current.program, 1, 0xf0, &location))
        fn_710015e1f0(current.uniforms, 1, location, 1, &DecalFades()->field_0xb0);
    if (fn_71001aa0b4(current.program, 1, 0xf1, &location))
        fn_710015e1f0(current.uniforms, 1, location, 1, &DecalFades()->field_0xb4);
    if (fn_71001aa0b4(current.program, 1, 0xe, &location)) {
        f32 zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        fn_710015e1f0(current.uniforms, 1, location, 4, zero);
    }
    if (fn_71001aa0b4(current.program, 1, 0x107, &location)) {
        f32 color[4] = {powf(shade.color2[0] * shade.color_scale, 2.2f), powf(shade.color2[1] * shade.color_scale, 2.2f),
                        powf(shade.color2[2] * shade.color_scale, 2.2f), shade.color2[3]};
        fn_710015e1f0(current.uniforms, 1, location, 4, color);
    }
    if (fn_71001aa0b4(current.program, 1, 0x108, &location)) {
        f32 range[4] = {flags.field_0x6 ? (flags.field_0x0 ? 1.0f : 0.0f) : 0.0f, ranges.field_0x0[0],
                        ranges.field_0x0[0] + ranges.field_0x0[1], ranges.field_0x0[0] + ranges.field_0x0[2]};
        fn_710015e1f0(current.uniforms, 1, location, 4, range);
    }
    if (fn_71001aa0b4(current.program, 1, 0x112, &location)) {
        f32 values[4] = {ranges.field_0x10[0], ranges.field_0x10[1], 0.0f, 0.0f};
        fn_710015e1f0(current.uniforms, 1, location, 4, values);
    }
    if (fn_71001aa0b4(current.program, 1, 0x10b, &location)) {
        f32 values[4] = {ranges.field_0x30[0], ranges.field_0x30[1], ranges.field_0x30[2], 0.0f};
        fn_710015e1f0(current.uniforms, 1, location, 4, values);
    }
    if (fn_71001aa0b4(current.program, 1, 0x88, &location)) {
        const f32 r = Clamp01(shade.color[0] * shade.color_scale);
        const f32 g = Clamp01(shade.color[1] * shade.color_scale);
        const f32 b = Clamp01(shade.color[2] * shade.color_scale);
        const f32 a = Clamp01(shade.color[3]);
        f32 color[4] = {powf(r, 2.2f), powf(g, 2.2f), powf(b, 2.2f), a};
        fn_710015e1f0(current.uniforms, 1, location, 4, color);
    }
    if (fn_71001aa0b4(current.program, 1, 0x89, &location)) {
        f32 values[4];
        values[0] = shade.field_0x150[0];
        values[1] = shade.field_0x150[1];
        values[3] = flags.field_0x0 ? 1.0f : 0.0f;
        values[0] *= shade.field_0x160;
        values[1] *= shade.field_0x160;
        values[2] = flags.field_0x10 ? 1.0f : 0.0f;
        fn_710015e1f0(current.uniforms, 1, location, 4, values);
    }
    if (fn_71001aa0b4(current.program, 1, 0x10c, &location)) {
        f32 values[4] = {ranges.field_0x20[0], ranges.field_0x20[1], ranges.field_0x20[2], 0.0f};
        fn_710015e1f0(current.uniforms, 1, location, 4, values);
    }
    if (fn_71001aa0b4(current.program, 1, 0x8a, &location)) {
        UnkFogRows_l1cd3a0 rows(shade, flags);
        fn_710015e2d0(current.uniforms, 1, location, 4, 3, rows.values);
    }

    for (UnkNamedConstant_l1cd3a0* constant = self->constants; constant != &self->constants[self->constant_count];
         constant++) {
        if (constant->name == &g_string_pool->empty)
            continue;
        u64 named;
        fn_71001aa0cc(current.program, 1, reinterpret_cast<const UnkGfxStrId*>(&constant->name), &named);
        if (named)
            fn_710015e1f0(current.uniforms, 1, named, 4, constant->values);
    }
}
