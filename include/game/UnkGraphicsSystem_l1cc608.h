#pragma once

// The graphics system as fn_71001cc608 sees it (src/game/UnkTU259/UnkTU259_SelectProgram_l1cc608.cpp), with the
// locations of its current program's uniforms, which src/engine/UnkGraphicsSystem.cpp clears too.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkTU180.h"
#include "game/UnkTU230.h"
#include "types.h"

struct UnkObject_l1d36bc;

struct UnkSurfaceUniforms_l1cc608 {
    u64 field_0x0;
    u64 uv[2];
    u64 field_0x18;
    u64 field_0x20;
};

struct UnkShadeUniforms_l1cc608 {
    u64 field_0x0[6];
    u64 field_0x30[6];
    u64 field_0x60;
    u64 field_0x68;
    u64 tint;      // 0x70
    u64 depth;     // 0x78
    u64 depth2;    // 0x80
    u64 field_0x88;
    u64 field_0x90;
    u64 blend[3];  // 0x98: one flag per blend mode
    u64 field_0xb0[6];
    u64 field_0xe0;
    u64 field_0xe8;
    u64 field_0xf0;
    u64 field_0xf8;
};

// The locations of a program's uniforms, 0 where it has none, as its lookup returns them.
struct UnkProgramUniforms_l1cc608 {
    u64 view;  // 0x0
    u64 projection;
    u64 field_0x10[2];
    u64 matrix;                          // 0x20
    UnkSurfaceUniforms_l1cc608 surface;  // 0x28
    u64 field_0x50;                      // never set
    UnkShadeUniforms_l1cc608 shade;      // 0x58

    UnkProgramUniforms_l1cc608() {
        view = 0;
        projection = 0;
        field_0x10[0] = 0;
        field_0x10[1] = 0;
        matrix = 0;
        surface.field_0x0 = 0;
        surface.uv[0] = 0;
        surface.uv[1] = 0;
        surface.field_0x18 = 0;
        surface.field_0x20 = 0;
        shade = {};
    }
};
static_assert(sizeof(UnkProgramUniforms_l1cc608) == 0x158, "layout");

struct UnkTransformUniforms_l1cc608 {
    u64 view;
    u64 projection;
    u64 matrix;
};

struct UnkViewSource_l1cc608 {
    u8 pad_0x0[0x170];
    UnkObject_l1d36bc* material;  // 0x170
};

struct UnkTintColor_l1cc608 {
    base::math::CVector3D rgb;
    f32 a;
};

struct UnkGraphicsSystem_l1cc608 {
    u8 pad_0x0[0x30];
    UnkViewSource_l1cc608* view;  // 0x30
    f32 field_0x38;
    f32 exposure;  // 0x3c
    u8 pad_0x40[0x317a99c - 0x40];
    u32 mode;  // 0x317a99c
    u8 pad_0x317a9a0[0x317aa10 - 0x317a9a0];
    u32 viewport_width;  // 0x317aa10
    u32 viewport_height;
    u8 pad_0x317aa18[0x317aae0 - 0x317aa18];
    UnkTintColor_l1cc608 tint;  // 0x317aae0
    u8 pad_0x317aaf0[0x317ac94 - 0x317aaf0];
    f32 field_0x317ac94;
    u8 pad_0x317ac98[0x317add8 - 0x317ac98];
    // The locations of the current program's uniforms.
    UnkTransformUniforms_l1cc608 transforms;  // 0x317add8
    u64 field_0x317adf0[2];
    UnkSurfaceUniforms_l1cc608 surface;  // 0x317ae00
    u64 field_0x317ae28;
    UnkShadeUniforms_l1cc608 shade;  // 0x317ae30
    u8 pad_0x317af30[0x38];
    UnkUniformTables* tables;  // 0x317af68
    void* program;             // 0x317af70
    s32 variant;               // 0x317af78
    bool locked;               // 0x317af7c
    u8 pad_0x317af7d[0x318365c - 0x317af7d];
    s32 field_0x318365c;
    u8 pad_0x3183660[0x16];
    bool field_0x3183676;
    u8 pad_0x3183677[0x39];
    f32 last_depth;       // 0x31836b0
    f32 depth_params[4];  // 0x31836b4
    f32 field_0x31836c4[4];
    u8 pad_0x31836d4[0x28];
    u32 blend_mode;  // 0x31836fc

    void SetLocations(const UnkProgramUniforms_l1cc608& uniforms) {
        transforms.view = uniforms.view;
        transforms.projection = uniforms.projection;
        transforms.matrix = uniforms.matrix;
        surface.field_0x0 = uniforms.surface.field_0x0;
        for (u32 i = 0; i < 2; ++i)
            surface.uv[i] = uniforms.surface.uv[i];
        surface.field_0x18 = uniforms.surface.field_0x18;
        surface.field_0x20 = uniforms.surface.field_0x20;
        for (u32 i = 0; i < 6; ++i) {
            shade.field_0x0[i] = uniforms.shade.field_0x0[i];
            shade.field_0x30[i] = uniforms.shade.field_0x30[i];
        }
        shade.field_0x60 = uniforms.shade.field_0x60;
        shade.field_0x68 = uniforms.shade.field_0x68;
        shade.tint = uniforms.shade.tint;
        shade.depth = uniforms.shade.depth;
        shade.depth2 = uniforms.shade.depth2;
        shade.field_0x88 = uniforms.shade.field_0x88;
        shade.field_0x90 = uniforms.shade.field_0x90;
        shade.field_0xf0 = uniforms.shade.field_0xf0;
        shade.field_0xf8 = uniforms.shade.field_0xf8;
        for (u32 i = 0; i < 3; ++i)
            shade.blend[i] = uniforms.shade.blend[i];
        for (u32 i = 0; i < 6; ++i)
            shade.field_0xb0[i] = uniforms.shade.field_0xb0[i];
        shade.field_0xe0 = uniforms.shade.field_0xe0;
        shade.field_0xe8 = uniforms.shade.field_0xe8;
    }
    void ResetDepth() {
        u64 location = shade.depth;
        if (location == 0)
            location = shade.depth2;
        if (location != 0) {
            last_depth = 0.0f;
            depth_params[3] = 0.0f;
            fn_710015e1f0(tables, 0, location, 4, depth_params);
        }
    }
    void ResetFade() {
        if (surface.field_0x0 != 0) {
            field_0x31836c4[0] = 0.0f;
            field_0x31836c4[1] = 0.0f;
            field_0x31836c4[2] = 0.0f;
            field_0x31836c4[3] = tint.a;
            fn_710015e1f0(tables, 0, surface.field_0x0, 4, field_0x31836c4);
        }
    }
    // The value only the modes 0, 1 and 11 use.
    s32 ModeValue() const {
        switch (mode) {
        case 0:
        case 1:
        case 11:
            return field_0x318365c;
        default:
            return 0;
        }
    }
    void UploadModeValue() {
        const s32 value = ModeValue();
        u64 location;
        if (program != nullptr && fn_71001aa0b4(program, 1, 0xa1, &location))
            fn_710015e110(tables, 1, location, 1, &value);
    }
};
static_assert(__builtin_offsetof(UnkGraphicsSystem_l1cc608, transforms) == 0x317add8, "layout");
static_assert(__builtin_offsetof(UnkGraphicsSystem_l1cc608, tables) == 0x317af68, "layout");
static_assert(__builtin_offsetof(UnkGraphicsSystem_l1cc608, field_0x3183676) == 0x3183676, "layout");
static_assert(__builtin_offsetof(UnkGraphicsSystem_l1cc608, blend_mode) == 0x31836fc, "layout");
