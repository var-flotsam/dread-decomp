// Unit 259 (the graphics system): makes a shader program the current one: binds it, looks up its uniforms'
// locations and sets the ones that hold for the whole pass. Without a usable program, forgets the current one.
// True when a program was bound anew.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/tunable/CTunable.h"
#include "engine/UnkGfxResolutionScale.h"
#include "game/UnkGraphicsSystem_l1cc608.h"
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

bool fn_71001cc608(UnkGraphicsSystem_l1cc608* self, void* program) {
    if (self->locked || self->program == program)
        return false;
    if (program == nullptr || !fn_71001aa11c(program, 0)) {
        if (fn_710015db80()) {
            BindProgramAndUniformBlocks(nullptr, true, true);
            self->SetLocations(UnkProgramUniforms_l1cc608());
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
