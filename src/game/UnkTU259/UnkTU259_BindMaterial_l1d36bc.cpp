// Unit 259 (the graphics system): binds an object's textures and then, for the current program's pixel stage,
// every shared constant that the program has: the texture count, the tints, the fog, the depth bias, the decal
// fades and the four nearest lights.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkDecalFades_l1d36bc.h"
#include "game/UnkDepthBias_l1d36bc.h"
#include "game/UnkTU180.h"
#include "game/UnkTU211.h"
#include "game/UnkTU230.h"
#include "types.h"

#define HIDDEN __attribute__((visibility("hidden")))

extern HIDDEN UnkDepthBias_l1d36bc g_unk_7101a1e764;
extern HIDDEN f32 g_unk_7101a1e76c;
extern HIDDEN f32 g_unk_716e589b40;

struct UnkTexture_l1d36bc {
    u8 field_0x0[0x10];
};

struct UnkObject_l1d36bc {
    u8 pad_0x0[0x20];
    u8 field_0x20[0x10];
};

struct UnkLight_l1d36bc {
    u8 pad_0x0[0x38];
    f32 position[3];  // 0x38
    u8 pad_0x44[0x38];
    f32 color[4];  // 0x7c
};

// The shared constants and the program they go to.
struct UnkShadeState_l1d36bc {
    f32 field_0x0[4];
    f32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20[3];
    f32 field_0x2c[3];
    f32 field_0x38[3];
    u8 pad_0x44[0xc];
    u32 slot;  // 0x50
    u8 pad_0x54[0xc];
    UnkTexture_l1d36bc textures[7];  // 0x60
    u32 texture_count;               // 0xd0
    u8 pad_0xd4[0x488 - 0xd4];
    UnkUniformTables* uniforms;  // 0x488
    void* program;               // 0x490
};
static_assert(__builtin_offsetof(UnkShadeState_l1d36bc, texture_count) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkShadeState_l1d36bc, program) == 0x490, "layout");

struct UnkFogState_l1d36bc {
    bool enabled;
    u8 pad_0x1[0x2f];
    f32 field_0x30[4];
};

struct UnkGfx_l1d36bc {
    u8 pad_0x0[0xd8];
    const UnkLight_l1d36bc* lights[4];  // 0xd8
    u32 light_count;                    // 0xf8
    u8 pad_0xfc[0x317a998 - 0xfc];
    u32 kind;  // 0x317a998
    u8 pad_0x317a99c[0x317aae0 - 0x317a99c];
    UnkShadeState_l1d36bc shade;  // 0x317aae0
    u8 pad_0x317af78[0x3183670 - 0x317af78];
    UnkFogState_l1d36bc fog;  // 0x3183670
};
static_assert(__builtin_offsetof(UnkGfx_l1d36bc, kind) == 0x317a998, "layout");
static_assert(__builtin_offsetof(UnkGfx_l1d36bc, shade) == 0x317aae0, "layout");
static_assert(__builtin_offsetof(UnkGfx_l1d36bc, fog) == 0x3183670, "layout");

static inline const UnkDecalFades_l1d36bc* DecalFades() {
    return reinterpret_cast<const UnkDecalFades_l1d36bc*>(g_unk_716e352450);
}

struct UnkGfx_l1d3d64;
struct UnkLightEntry_l1d3d64;
void fn_71001d3d64(UnkGfx_l1d3d64* self, u32 index, const UnkLightEntry_l1d3d64* entry,
                   const base::math::Matrix44* matrix);

static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

void fn_71001d36bc(UnkGfx_l1d36bc* self, UnkObject_l1d36bc* object) {
    UnkShadeState_l1d36bc& shade = self->shade;
    shade.slot = 0;
    for (u32 i = 0; i < shade.texture_count && shade.slot < 7; ++i) {
        fn_71001d3d64(reinterpret_cast<UnkGfx_l1d3d64*>(self), shade.slot,
                      reinterpret_cast<const UnkLightEntry_l1d3d64*>(&shade.textures[i]),
                      reinterpret_cast<const base::math::Matrix44*>(object->field_0x20));
        ++shade.slot;
    }
    if (!shade.program)
        return;

    u64 location;
    if (fn_71001aa0b4(shade.program, 1, 0xe6, &location)) {
        s32 count = shade.texture_count;
        fn_710015e110(shade.uniforms, 1, location, 1, &count);
    }
    if (fn_71001aa0b4(shade.program, 1, 0xe, &location)) {
        f32 zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        fn_710015e1f0(shade.uniforms, 1, location, 4, zero);
    }
    if (fn_71001aa0b4(shade.program, 1, 0xc8, &location)) {
        f32 tint[4] = {shade.field_0x20[0], shade.field_0x20[1], shade.field_0x20[2], 1.0f};
        fn_710015e1f0(shade.uniforms, 1, location, 4, tint);
    }
    if (fn_71001aa0b4(shade.program, 1, 0xc9, &location)) {
        f32 tint[4] = {shade.field_0x2c[0], shade.field_0x2c[1], shade.field_0x2c[2], 1.0f};
        fn_710015e1f0(shade.uniforms, 1, location, 4, tint);
    }
    UnkFogState_l1d36bc& fog = self->fog;
    if (fn_71001aa0b4(shade.program, 1, 0x5f, &location))
        fn_710015e1f0(shade.uniforms, 1, location, 1, &g_unk_7101a1e76c);
    if (fn_71001aa0b4(shade.program, 1, 0x8a, &location)) {
        f32 params[12] = {1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1000.0f,
                          shade.field_0x38[0], shade.field_0x38[1], shade.field_0x38[2] + 0.01f, 0.0f};
        if (fog.enabled) {
            params[0] = shade.field_0x0[0];
            params[1] = shade.field_0x0[1];
            params[2] = shade.field_0x0[2];
            params[3] = shade.field_0x0[3];
            params[4] = 1.0f - shade.field_0x10;
            params[5] = Max(shade.field_0x14, 0.0f);
            params[6] = shade.field_0x18;
            params[7] = shade.field_0x1c;
        }
        fn_710015e2d0(shade.uniforms, 1, location, 4, 3, params);
    }
    if (fn_71001aa0b4(shade.program, 1, 0xf2, &location)) {
        f32 main_bias = g_unk_7101a1e764.field_0x0;
        f32 other_bias = g_unk_7101a1e764.field_0x4;
        f32 bias = Max(main_bias, 1.0f);
        if (self->kind != 1 && self->kind != 0x10)
            bias = Max(other_bias, 1.0f);
        f32 depth[4] = {1.0f, g_unk_716e589b40, bias, 0.0f};
        fn_710015e1f0(shade.uniforms, 1, location, 3, depth);
    }
    if (fn_71001aa0b4(shade.program, 1, 0xf0, &location))
        fn_710015e1f0(shade.uniforms, 1, location, 1, &DecalFades()->field_0xb0);
    if (fn_71001aa0b4(shade.program, 1, 0x117, &location)) {
        f32 v[4] = {fog.field_0x30[0], fog.field_0x30[1], fog.field_0x30[2], fog.field_0x30[3]};
        fn_710015e1f0(shade.uniforms, 1, location, 4, v);
    }
    if (fn_71001aa0b4(shade.program, 1, 0xf1, &location))
        fn_710015e1f0(shade.uniforms, 1, location, 1, &DecalFades()->field_0xb4);

    // The position and the color of each light (zero when there are fewer), from constant 0xff on.
    for (u32 i = 0; i < 4; ++i) {
        f32 position[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        f32 color[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        if (i < self->light_count) {
            const UnkLight_l1d36bc* light = self->lights[i];
            position[0] = light->position[0];
            position[1] = light->position[1];
            position[2] = light->position[2];
            color[0] = light->color[0];
            color[1] = light->color[1];
            color[2] = light->color[2];
            color[3] = light->color[3];
        }
        if (fn_71001aa0b4(shade.program, 1, 0xff + 2 * i, &location))
            fn_710015e1f0(shade.uniforms, 1, location, 4, position);
        if (fn_71001aa0b4(shade.program, 1, 0x100 + 2 * i, &location))
            fn_710015e1f0(shade.uniforms, 1, location, 4, color);
    }
}
