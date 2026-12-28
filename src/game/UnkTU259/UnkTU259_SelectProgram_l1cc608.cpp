// Unit 259 (the graphics system): makes a shader program the current one: binds it, looks up its uniforms'
// locations and sets the ones that hold for the whole pass. Without a usable program, forgets the current one.
// True when a program was bound anew.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/tunable/CTunable.h"
#include "engine/UnkGfxResolutionScale.h"
#include "game/UnkTU180.h"
#include "game/UnkTU230.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::math::CVector3D;

struct UnkGfx_l1d3320;
struct UnkObject_l1d3320;
struct UnkGfx_l1d36bc;
struct UnkObject_l1d36bc;
struct UnkUvSystem_l1d2fc0;
struct UnkDrawItem_l1d010c;
struct UnkProgramUniforms_l1cc608;

extern CVector3D g_unk_7101647b3c __attribute__((visibility("hidden")));
extern __attribute__((visibility("hidden"))) f32 g_unk_7101a1e770;
extern f32 g_unk_7101a1e610[];

void* fn_710015db80();
void BindProgramAndUniformBlocks(void* program_record, bool second, bool uniforms);
bool fn_71001aa11c(void* program, u32 a);
void fn_71001aa070(void* program, s32 variant);
void fn_71001c7f24(UnkProgramUniforms_l1cc608* out, void* program);
struct UnkPassSystem_l1cd3a0;
void fn_71001cd3a0(UnkPassSystem_l1cd3a0* self);
void fn_71001d2fc0(UnkUvSystem_l1d2fc0* self, UnkDrawItem_l1d010c* item);
void fn_71001d3320(UnkGfx_l1d3320* self, UnkObject_l1d3320* object);
void fn_71001d36bc(UnkGfx_l1d36bc* self, UnkObject_l1d36bc* object);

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
    CVector3D rgb;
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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71001cc608(UnkGraphicsSystem_l1cc608* self, void* program) {
    if (self->locked || self->program == program)
        return false;
    if (program == nullptr || !fn_71001aa11c(program, 0)) {
        if (fn_710015db80()) {
            BindProgramAndUniformBlocks(nullptr, true, true);
            self->transforms = {};
            self->surface = {};
            self->shade = {};
        }
        self->tables = nullptr;
        self->program = nullptr;
        return false;
    }
    fn_71001aa070(program, self->variant);
    UnkUniformTables* tables = static_cast<UnkUniformTables*>(fn_71001aa028(program));
    if (tables == nullptr)
        return false;
    self->tables = tables;
    self->program = program;
    BindProgramAndUniformBlocks(tables, !(self->mode >= 2 && self->mode <= 3), true);

    UnkProgramUniforms_l1cc608 uniforms;
    fn_71001c7f24(&uniforms, self->program);
    self->SetLocations(uniforms);

    if (self->shade.field_0xe0 != 0)
        fn_710015e020(tables, 0, self->shade.field_0xe0, true);
    if (self->shade.tint != 0) {
        UnkTintColor_l1cc608 color;
        color.rgb = g_unk_7101647b3c;
        color.a = self->tint.a;
        fn_710015e1f0(tables, 0, self->shade.tint, 4, &color.rgb.x);
    }
    const f32 exposure = self->exposure;
    u64 location;
    if (fn_71001aa0b4(program, 0, 0x10d, &location)) {
        const f32 values[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        fn_710015e1f0(tables, 0, location, 4, values);
    }
    if (fn_71001aa0b4(program, 0, 0x74, &location))
        fn_710015e1f0(tables, 0, location, 1, &exposure);
    if (fn_71001aa0b4(program, 1, 0x74, &location))
        fn_710015e1f0(tables, 1, location, 1, &exposure);
    const f32 zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    if (fn_71001aa0b4(program, 0, 0x76, &location))
        fn_710015e1f0(tables, 0, location, 4, zero);
    if (fn_71001aa0b4(program, 1, 0xf3, &location)) {
        const f32 values[4] = {self->field_0x3183676 ? 1.0f : 0.0f, self->field_0x317ac94, 0.0f, 0.0f};
        fn_710015e1f0(tables, 1, location, 4, values);
    }
    if (fn_71001aa0b4(program, 1, 0x11a, &location)) {
        const f32 x = g_unk_7101a1e75c.x;
        const f32 y = g_unk_7101a1e75c.y;
        const f32 inverse_y = 1.0f / y;
        const f32 values[4] = {y, inverse_y, x, 1.0f / x};
        fn_710015e1f0(tables, 1, location, 4, values);
    }
    if (fn_71001aa0b4(program, 1, 0xf4, &location)) {
        const f32 width = fn_7100132fc0();
        const f32 height = fn_7100132fd0();
        const f32 values[4] = {width, height, 1.0f / width, 1.0f / height};
        fn_710015e1f0(tables, 1, location, 4, values);
    }
    if (fn_71001aa0b4(program, 1, 0x10a, &location)) {
        const f32 width = self->viewport_width;
        const f32 height = self->viewport_height;
        const f32 values[4] = {width, height, 1.0f / width, 1.0f / height};
        fn_710015e1f0(tables, 1, location, 4, values);
    }
    if (fn_71001aa0b4(program, 1, 0x109, &location))
        fn_710015e1f0(tables, 1, location, 1, &g_unk_7101a1e770);
    if (self->view != nullptr) {
        fn_71001d3320(reinterpret_cast<UnkGfx_l1d3320*>(self), reinterpret_cast<UnkObject_l1d3320*>(self->view));
        if (self->mode == 1)
            fn_71001d36bc(reinterpret_cast<UnkGfx_l1d36bc*>(self), self->view->material);
    }
    self->ResetDepth();
    self->ResetFade();
    fn_71001d2fc0(reinterpret_cast<UnkUvSystem_l1d2fc0*>(self), nullptr);
    self->blend_mode = 0;
    if (self->shade.field_0x68 != 0)
        fn_710015e1f0(self->tables, 0, self->shade.field_0x68, 1, g_unk_7101a1e610);
    if (self->shade.blend[0] != 0) {
        const bool first = self->blend_mode == 0;
        const bool second = self->blend_mode == 1;
        const bool third = self->blend_mode == 2;
        fn_710015e020(self->tables, 0, self->shade.blend[0], first);
        fn_710015e020(self->tables, 0, self->shade.blend[1], second);
        fn_710015e020(self->tables, 0, self->shade.blend[2], third);
    }
    fn_71001cd3a0(reinterpret_cast<UnkPassSystem_l1cd3a0*>(self));
    self->UploadModeValue();
    return true;
}
