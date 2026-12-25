// Unit 265: constructor of an object with a vtable, a transform and two pairs of empty arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

extern void* g_unk_7101a1ec38[];

struct UnkTU265Vec3 {
    f32 x = 0.0f, y = 0.0f, z = 0.0f;
};

struct UnkTU265Mtx34 {
    f32 m[3][4] = {};
    UnkTU265Mtx34() {
        m[0][0] = 1.0f;
        m[1][1] = 1.0f;
        m[2][2] = 1.0f;
    }
};

struct UnkTU265Base {
    void** vtable;  // 0x0
    bool field_0x8 = true;
    bool field_0x9 = true;
    void* field_0x10 = nullptr;
    void* field_0x18 = nullptr;
    u32 field_0x20 = 0;
    u8 pad_0x24[4];
    UnkTU265Vec3 field_0x28;
    u8 pad_0x34[4];
    UnkTU265Vec3 field_0x38;
    void* field_0x48 = nullptr;
    void* field_0x50 = nullptr;
    void* field_0x58 = nullptr;
    void* field_0x60 = nullptr;
    f32 field_0x68 = 1.0f;
    UnkTU265Mtx34 field_0x6c;
    f32 field_0x9c = 0.0f;
    void* field_0xa0 = nullptr;
    f32 field_0xa8 = 1.0f;
    void* field_0xb0 = nullptr;
    u8 pad_0xb8[8];
    void* field_0xc0 = nullptr;
    bool field_0xc8 = false;

    UnkTU265Base() { vtable = &g_unk_7101a1ec38[2]; }
};

struct UnkTU265Lists {
    base::global::CRntVector<void*> lists[2];

    UnkTU265Lists() : lists{base::global::CRntVector<void*>(8), base::global::CRntVector<void*>(8)} {}
};

struct UnkTU265Object : UnkTU265Base {
    void* field_0xd0;
    void* field_0xd8;
    UnkTU265Lists first;   // 0xe0
    UnkTU265Lists second;  // 0x130
    void* field_0x180;
};
static_assert(__builtin_offsetof(UnkTU265Object, first) == 0xe0, "UnkTU265Object layout");
static_assert(__builtin_offsetof(UnkTU265Object, field_0x180) == 0x180, "UnkTU265Object layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001e659c(UnkTU265Object* self) {
    new (static_cast<UnkTU265Base*>(self)) UnkTU265Base();
    new (&self->first) UnkTU265Lists();
    new (&self->second) UnkTU265Lists();
    self->field_0x180 = nullptr;
    self->field_0xd0 = nullptr;
    self->field_0xd8 = nullptr;
}
