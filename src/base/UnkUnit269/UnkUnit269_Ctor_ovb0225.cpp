// Unit 269 of tools/tu_map.py (0x71001ea42c-0x71001ea85c, no reflected class): the constructor of the object
// src/base/UnkUnit269/UnkUnit269_Dtor_b40.cpp destroys: the vtable and a flag, then 256 entries of 0xa0
// bytes (an identity matrix at 0x818 and a sphere at 0x858 each, built by fn_710021685c, and a -1 index after it), and the
// words after them. Names and layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkSphere.h"
#include "game/UnkTU269.h"
#include "game/UnkTU308.h"
#include "types.h"

struct UnkBoxEntry269 {
    u64 field_0x0;
    base::math::Matrix44 matrix;  // 0x8
    UnkSphere sphere;             // 0x48
    s64 field_0x98;
};
static_assert(sizeof(UnkBoxEntry269) == 0xa0, "UnkBoxEntry269 layout");

struct UnkBoxPool269 {
    char* vtable;
    bool field_0x8;
    u8 pad_0x9[0x807];
    UnkBoxEntry269 entries[256];  // 0x810
    u8 pad_0xa810[0x1000];
    u32 field_0xb810;
    u32 field_0xb814;
    u32 field_0xb818;
    bool field_0xb81c;
    u8 pad_0xb81d[0x323];
    u32 field_0xbb40;
};
static_assert(__builtin_offsetof(UnkBoxPool269, field_0xbb40) == 0xbb40, "UnkBoxPool269 layout");

void fn_71001ea42c(char* object) {
    UnkBoxPool269* self = reinterpret_cast<UnkBoxPool269*>(object);
    self->vtable = g_unk_7101a1ee90 + 0x10;
    self->field_0x8 = true;
    for (UnkBoxEntry269& entry : self->entries) {
        base::math::Matrix44& m = entry.matrix;
        m = base::math::Matrix44();
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        fn_710021685c(&entry.sphere);
        entry.field_0x0 = 0;
        entry.field_0x98 = -1;
    }
    self->field_0xbb40 = 0;
    self->field_0xb810 = 0;
    self->field_0xb814 = 0;
    self->field_0xb818 = 0;
    self->field_0xb81c = false;
}
