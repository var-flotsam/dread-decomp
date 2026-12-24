// Unit 151 (tools/tu_map.py): runs a full-screen shader pass: binds its program, uploads its uniforms, constants and
// named values, binds its textures and targets, and draws it. Returns the texture it drew to, or its first input when
// the pass is off. Names and layouts are placeholders.
#include <new>

#include "game/UnkTU151.h"
#include "game/UnkTU179.h"
#include "game/UnkTU180.h"
#include "game/UnkTU182.h"
#include "game/UnkTU194.h"
#include "game/UnkTU230.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkEntryArray_b0249;
struct UnkOwner_b0154e;
struct UnkEntry_b0154e;
struct UnkViewport_b0154e;
struct UnkScissor_b0154e;

void ResizeStrIdEntryArray(UnkEntryArray_b0249* self, u32 count);
void fn_7100160b30(u32 a, u32 color, u32 c);
void fn_710015c3f0(UnkBoundTarget* target);
void fn_71001d476c(UnkRenderTargetA1* target, f32 a, f32 b, f32 c, f32 d);
void fn_71001d4f84(UnkOwner_b0154e* self, UnkEntry_b0154e* entry, UnkViewport_b0154e* viewport,
                   UnkScissor_b0154e* scissor, void** objects, u32 object_count);

// A counted array in place, which grows to hold any index asked for. The elements follow the count at once.
template <class T, u32 N>
struct UnkInPlaceArray_l14d1a0 {
    u32 count;
    u8 storage[N * sizeof(T)];

    UnkInPlaceArray_l14d1a0() : count(0) {}

    T* Data() { return reinterpret_cast<T*>(storage); }
    void GrowTo(u32 n) {
        for (u32 i = count; i < n; ++i)
            new (&Data()[i]) T();
        count = n;
    }
    T& operator[](u32 index) {
        if (count < index + 1)
            GrowTo(index + 1);
        return Data()[index];
    }
    void Append(const T& value) { Data()[count++] = value; }
};

// A texture the pass samples, with its two filter modes.
struct UnkTexture_l14d1a0 {
    void* texture;
    s32 min_filter;
    s32 mag_filter;

    UnkTexture_l14d1a0() : texture(nullptr), min_filter(1), mag_filter(1) {}
};

struct UnkConstant_l14d1a0 {
    f32 values[4];

    UnkConstant_l14d1a0() : values{0.0f, 0.0f, 0.0f, 0.0f} {}
};

// A uniform of up to four vectors (as fn_710014cbb8 appends it).
struct UnkUniform_l14d1a0 {
    u64 name;           // 0x0
    f32 values[4][4];   // 0x8
    u32 count;          // 0x48
    u64 location;       // 0x50
};
static_assert(sizeof(UnkUniform_l14d1a0) == 0x58, "uniform layout");

// The uniforms: the elements are aligned after the count, and the array grows out of line.
struct UnkUniforms_l14d1a0 {
    u32 count;
    u8 storage[16 * sizeof(UnkUniform_l14d1a0)];

    UnkUniform_l14d1a0& operator[](u32 index) {
        if (count < index + 1)
            fn_710014d9e8(this, index + 1);
        return reinterpret_cast<UnkUniform_l14d1a0*>(storage)[index];
    }
};

// A named value set by the caller (as UnkTU151_Resize_ovb0249.cpp lays it out).
struct UnkNamedValue_l14d1a0 {
    u64 id;         // 0x0
    f32* values;    // 0x8
    u32 count;      // 0x10
    s32 kind;       // 0x14
    u64 location;   // 0x18
};
static_assert(sizeof(UnkNamedValue_l14d1a0) == 0x20, "value layout");

struct UnkNamedValues_l14d1a0 {
    u32 count;
    u8 storage[32 * sizeof(UnkNamedValue_l14d1a0)];

    UnkNamedValue_l14d1a0& operator[](u32 index) {
        if (count < index + 1)
            ResizeStrIdEntryArray(reinterpret_cast<UnkEntryArray_b0249*>(this), index + 1);
        return reinterpret_cast<UnkNamedValue_l14d1a0*>(storage)[index];
    }
};

// The targets a draw binds: the colour targets and the depth target.
struct UnkTargetSet_l14d1a0 {
    UnkInPlaceArray_l14d1a0<UnkBoundTarget*, 16> colors;
    UnkBoundTarget* depth;  // 0x88

    UnkTargetSet_l14d1a0() : depth(nullptr) {}
};
static_assert(sizeof(UnkTargetSet_l14d1a0) == 0x90, "target set layout");

// The bound program and the mode it was bound for; another mode forgets the program.
struct UnkProgramMode_l14d1a0 {
    void* program;
    s32 mode;

    void SetMode(s32 value) {
        if (mode != value)
            program = nullptr;
        mode = value;
    }
};

struct UnkGfx_l14d1a0 {
    u8 pad_0x0[0x317af70];
    UnkProgramMode_l14d1a0 program_mode;  // 0x317af70
};

struct UnkPass_l14d1a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(u32 index);  // told before each draw

    UnkBoundTarget* targets[4];  // 0x8
    u32 target_count;            // 0x28
    u64 id;                      // 0x30
    void* program;               // 0x38
    UnkInPlaceArray_l14d1a0<UnkTexture_l14d1a0, 16> textures;  // 0x40
    UnkUniforms_l14d1a0 uniforms;                              // 0x144
    UnkInPlaceArray_l14d1a0<UnkConstant_l14d1a0, 16> constants;  // 0x6c8
    UnkNamedValues_l14d1a0 named_values;                         // 0x7cc
    u8 viewport[0x18];  // 0xbd0
    u8 scissor[0x10];   // 0xbe8
    UnkGfx_l14d1a0* gfx;  // 0xbf8
    u32 draw_count;     // 0xc00
    f32 scale;          // 0xc04
    s32 mode;           // 0xc08
    bool enabled;       // 0xc0c
    bool has_output;    // 0xc0d

    UnkRenderTargetA1* Target() { return reinterpret_cast<UnkRenderTargetA1*>(gfx); }

    s32 MinFilter(u32 i) { return textures[i].min_filter; }
    s32 MagFilter(u32 i) { return textures[i].mag_filter; }
    void* Texture(u32 i) { return textures[i].texture; }
    f32 ConstantValue(u32 i, u32 component) { return constants[i].values[component]; }
    UnkBoundTarget* TargetAt(u32 i) const { return targets[i]; }
    // The target whose texture is the pass's output.
    UnkBoundTarget* Output() const { return targets[0]; }

    void UploadUniforms() {
        if (!program)
            return;
        auto* state = static_cast<UnkUniformTables*>(fn_71001aa028(program));
        u32 n = uniforms.count;
        for (u32 i = 0; i < n; ++i) {
            const UnkUniform_l14d1a0& uniform = uniforms[i];
            if (uniform.location)
                fn_710015e2d0(state, 0, uniform.location, 4, uniform.count, uniform.values);
        }
    }

    void UploadNamedValues() {
        if (!program)
            return;
        auto* state = static_cast<UnkUniformTables*>(fn_71001aa028(program));
        u32 n = named_values.count;
        for (u32 i = 0; i < n; ++i) {
            const UnkNamedValue_l14d1a0& value = named_values[i];
            if (value.location)
                fn_710015e2d0(state, value.kind, value.location, value.count, 1, value.values);
        }
    }
};
static_assert(__builtin_offsetof(UnkPass_l14d1a0, uniforms) == 0x144, "pass layout");
static_assert(__builtin_offsetof(UnkPass_l14d1a0, constants) == 0x6c8, "pass layout");
static_assert(__builtin_offsetof(UnkPass_l14d1a0, named_values) == 0x7cc, "pass layout");
static_assert(__builtin_offsetof(UnkPass_l14d1a0, gfx) == 0xbf8, "pass layout");

u64 fn_710014d1a0(UnkSetupSub_b0237* sub) {
    auto* self = reinterpret_cast<UnkPass_l14d1a0*>(sub);
    if (!self->enabled || !self->Output())
        return reinterpret_cast<u64>(self->textures[0].texture);

    const s32 old_mode = self->gfx->program_mode.mode;
    self->gfx->program_mode.SetMode(self->mode);

    void* output = nullptr;
    if (fn_71001d48cc(self->Target(), self->program, 1.0f)) {
        self->UploadUniforms();
        if (self->program) {
            auto* state = static_cast<UnkUniformTables*>(fn_71001aa028(self->program));
            const u32 constant_count = self->constants.count;
            for (u32 i = 0; i < constant_count; ++i) {
                u64 location;
                if (fn_71001aa0b4(self->program, 1, fn_7100167cc0(i), &location)) {
                    f32 value[4];
                    value[0] = self->ConstantValue(i, 0);
                    value[1] = self->ConstantValue(i, 1);
                    value[2] = self->ConstantValue(i, 2);
                    value[3] = self->ConstantValue(i, 3);
                    fn_710015e2d0(state, 1, location, 4, 1, value);
                }
            }
        }
        self->UploadNamedValues();

        void* objects[16] = {};
        const u32 texture_count = self->textures.count;
        for (u32 i = 0; i < texture_count; ++i) {
            fn_7100160b30(i, 0, 1);
            fn_7100160810(i, self->MinFilter(i), 1);
            fn_7100160890(i, self->MagFilter(i), 1);
            objects[i] = self->Texture(i);
        }

        fn_71001d476c(self->Target(), 0.0f, 0.0f, self->scale, self->scale);

        UnkTargetSet_l14d1a0 targets;
        for (u32 i = 0; i < self->target_count; ++i)
            targets.colors.Append(self->TargetAt(i));
        targets.depth = nullptr;

        for (u32 i = 0; i < self->draw_count; ++i) {
            self->vf_0x30(i);
            fn_71001d4f84(reinterpret_cast<UnkOwner_b0154e*>(self->gfx), reinterpret_cast<UnkEntry_b0154e*>(&targets),
                          reinterpret_cast<UnkViewport_b0154e*>(self->viewport),
                          reinterpret_cast<UnkScissor_b0154e*>(self->scissor), objects, texture_count);
        }

        if (self->has_output) {
            fn_710015c3f0(self->Output());
            output = fn_710015c450(self->Output());
        }
    }
    self->gfx->program_mode.SetMode(old_mode);
    return reinterpret_cast<u64>(output);
}
