// Unit 223: constructor of the class with vtable unk_7101a1e248 (two pooled buffers, a shared index
// buffer, two identity matrices and a string id); it also resets the global screen corners.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <new>

#include "base/global/CStrId.h"
#include "game/UnkTU174.h"
#include "game/UnkTU182.h"
#include "game/UnkTU226.h"
#include "types.h"

extern char unk_7101a1e248[];

extern UnkObj_71001541a0* g_unk_716e3526b0;
extern u16 g_unk_7101a1e1d8[];
extern f32 g_unk_7101a1e1b8[];

struct UnkColors_7101a1e224 {
    f32 values[8];
};
extern UnkColors_7101a1e224 g_unk_7101a1e224;

// The value fn_7100154020 takes by pointer: one u32 that starts at zero. The default one is a
// function-local static (g_unk_716e34c2a0, guard g_unk_716e34c2a8).
struct UnkCount_710016e75c {
    u32 field_0x0;  // 0x0

    UnkCount_710016e75c() { field_0x0 = 0; }

    static UnkCount_710016e75c GetDefault() {
        static UnkCount_710016e75c s_default;
        return s_default;
    }
};

struct UnkDrawObj_710019bd2c {
    char* vtable;                          // 0x0
    u8 pad_0x8[0x18];                      // 0x8
    f32 matrix_0x20[16];                   // 0x20
    u64 field_0x60;                        // 0x60
    UnkObj_7100161b90* pooled_0x68;        // 0x68
    UnkObj_7100161b90* pooled_0x70;        // 0x70
    u32 field_0x78;                        // 0x78
    u8 pad_0x7c[4];                        // 0x7c
    UnkObj_71001541a0* indices_0x80;       // 0x80
    u8 pad_0x88[0x40];                     // 0x88
    f32 colors_0xc8[8];                    // 0xc8
    u32 field_0xe8;                        // 0xe8
    u32 field_0xec;                        // 0xec
    u32 field_0xf0;                        // 0xf0
    u32 field_0xf4;                        // 0xf4
    f32 color_0xf8[4];                     // 0xf8
    f32 matrix_0x108[16];                  // 0x108
    u32 field_0x148;                       // 0x148
    u8 pad_0x14c[4];                       // 0x14c
    base::global::CStrId id;               // 0x150
    u64 field_0x158;                       // 0x158
    u64 field_0x160;                       // 0x160
    u64 field_0x168;                       // 0x168
    u32 field_0x170;                       // 0x170
    u32 field_0x174;                       // 0x174
    u32 field_0x178;                       // 0x178
    s32 field_0x17c;                       // 0x17c
    u8 field_0x180;                        // 0x180
    u8 field_0x181;                        // 0x181
    u8 field_0x182;                        // 0x182
    u8 field_0x183;                        // 0x183
    u8 field_0x184;                        // 0x184
};
static_assert(__builtin_offsetof(UnkDrawObj_710019bd2c, id) == 0x150, "id");
static_assert(__builtin_offsetof(UnkDrawObj_710019bd2c, field_0x184) == 0x184, "end");

static inline void SetIdentity(f32* m) {
    for (int i = 0; i < 16; ++i) {
        m[i] = 0.0f;
    }
    m[15] = 1.0f;
    m[10] = 1.0f;
    m[5] = 1.0f;
    m[0] = 1.0f;
}

// The shared quad index buffer, built on first use.
static inline UnkObj_71001541a0* GetQuadIndices() {
    if (g_unk_716e3526b0 == nullptr) {
        alignas(8) UnkCount_710016e75c count = UnkCount_710016e75c::GetDefault();
        fn_7100154020(&g_unk_716e3526b0, 0xc, &count.field_0x0, g_unk_7101a1e1d8, 1, 2);
    }
    return g_unk_716e3526b0;
}

// The constructor, under the name and signature game/UnkTU223.h declares it with (its callers pass raw memory).
void fn_710019bd2c_l19bd2c(UnkDrawObj_710019bd2c* self) asm("_Z13fn_710019bd2cPv");
void fn_710019bd2c_l19bd2c(UnkDrawObj_710019bd2c* self) {
    fn_710019e76c(self);
    self->vtable = unk_7101a1e248 + 0x10;
    SetIdentity(self->matrix_0x20);
    self->field_0x60 = 0;
    self->field_0x78 = 0;
    self->indices_0x80 = nullptr;
    self->field_0xe8 = 0;
    self->field_0xec = 6;
    self->field_0xf0 = 7;
    self->field_0xf4 = 0;
    for (int i = 0; i < 4; ++i) {
        self->color_0xf8[i] = 1.0f;
    }
    SetIdentity(self->matrix_0x108);
    self->field_0x148 = 3;
    new (&self->id) base::global::CStrId(g_empty_text, true);
    self->field_0x158 = 0;
    self->field_0x160 = 0;
    self->field_0x168 = 0;
    self->field_0x170 = 0;
    self->field_0x174 = 0;
    self->field_0x178 = 0;
    self->field_0x17c = -1;
    self->field_0x180 = 1;
    self->field_0x181 = 0;
    self->field_0x182 = 0;
    self->field_0x183 = 1;
    self->field_0x184 = 0;

    for (int i = 0; i < 8; ++i) {
        self->colors_0xc8[i] = g_unk_7101a1e224.values[i];
    }
    self->pooled_0x70 = nullptr;
    self->indices_0x80 = nullptr;
    self->pooled_0x68 = nullptr;

    self->indices_0x80 = GetQuadIndices();
    alignas(8) u32 count68 = 1;
    fn_7100161960(&self->pooled_0x68, 0x80, nullptr, &count68);
    alignas(8) u32 count70 = 1;
    fn_7100161960(&self->pooled_0x70, 0x80, nullptr, &count70);

    SetIdentity(self->matrix_0x20);
    self->field_0x60 = 0;

    // Screen corners: (-1,-1), (-1,1), (1,1), (1,-1).
    f32* corners = g_unk_7101a1e1b8;
    corners[0] = -1.0f;
    corners[1] = -1.0f;
    corners[2] = -1.0f;
    corners[3] = 1.0f;
    corners[4] = 1.0f;
    corners[5] = 1.0f;
    corners[6] = 1.0f;
    corners[7] = -1.0f;
}
