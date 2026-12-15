// Unit 101: default construction of a sound source's parameter record (floats at one, the name and file
// path ids copied from the empty ids, the vector defaults, ranges unset). Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector3D;

struct UnkSource_l104f08 {
    f32 field_0x0;
    f32 field_0x4;
    f32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    f32 field_0x14;
    f32 field_0x18;
    f32 field_0x1c;
    u8 pad_0x20[0x3c - 0x20];
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    u8 pad_0x48[0x64 - 0x48];
    u32 field_0x64;
    u32 field_0x68;
    u32 field_0x6c;
    u8 pad_0x70[0x88 - 0x70];
    CStrId name;       // 0x88
    CFilePathStrId path;  // 0x90
    CVector3D vec_a;   // 0x98
    CVector3D vec_b;   // 0xa4
    s32 field_0xb0[4];
    s32 field_0xc0;
    s32 field_0xc4;
    s32 field_0xc8;
    u8 pad_0xcc[4];
    s32 field_0xd0;
    u8 pad_0xd4[0xe0 - 0xd4];
    u32 field_0xe0;
    f32 range;  // 0xe4
    f32 limit;  // 0xe8
    f32 field_0xec;
    f32 field_0xf0;
    f32 field_0xf4;
    u8 pad_0xf8[0x104 - 0xf8];
    f32 field_0x104;
    u8 pad_0x108[4];
    f32 field_0x10c;
    u8 pad_0x110[0x11f - 0x110];
    bool enabled;  // 0x11f
    u32 field_0x120;
    bool field_0x124;

    UnkSource_l104f08()
        : field_0x0(), field_0x4(), field_0x8(), field_0xc(), field_0x10(), field_0x14(), field_0x18(),
          field_0x1c(), pad_0x20(), field_0x3c(), field_0x40(), field_0x44(), pad_0x48(), field_0x64(),
          field_0x68(), field_0x6c(), pad_0x70(), name(g_empty_str_id), path(g_empty_file_path_id),
          vec_a(g_unk_710164779c), vec_b(g_unk_710164779c) {
        field_0xb0[0] = field_0xb0[1] = field_0xb0[2] = field_0xb0[3] = 0x7fffffff;
        field_0xc0 = 1;
        field_0xc4 = -1;
        field_0xc8 = -1;
        __builtin_memset(pad_0xcc, 0, sizeof(pad_0xcc));
        field_0xd0 = -1;
        __builtin_memset(pad_0xd4, 0, sizeof(pad_0xd4));
        field_0xe0 = 0x3e80;
        range = 0.0f;
        limit = 0.0f;
        field_0xec = field_0xf0 = field_0xf4 = 1.0f;
        __builtin_memset(pad_0xf8, 0, sizeof(pad_0xf8));
        field_0x104 = -1.0f;
        __builtin_memset(pad_0x108, 0, sizeof(pad_0x108));
        field_0x10c = -1.0f;
        __builtin_memset(pad_0x110, 0, sizeof(pad_0x110));
        enabled = false;
        field_0x120 = 0;
        field_0x124 = true;
        field_0x0 = field_0x4 = field_0x8 = 1.0f;
        field_0x14 = field_0x18 = field_0x1c = 1.0f;
        field_0x3c = field_0x40 = field_0x44 = 1.0f;
        field_0x64 = field_0x68 = field_0x6c = 0x3e80;
    }
};

static_assert(__builtin_offsetof(UnkSource_l104f08, name) == 0x88, "layout");
static_assert(__builtin_offsetof(UnkSource_l104f08, vec_a) == 0x98, "layout");
static_assert(__builtin_offsetof(UnkSource_l104f08, field_0xe0) == 0xe0, "layout");
static_assert(__builtin_offsetof(UnkSource_l104f08, field_0x124) == 0x124, "layout");

void fn_7100104f08(UnkSource_l104f08* self) {
    new (self) UnkSource_l104f08();
}
