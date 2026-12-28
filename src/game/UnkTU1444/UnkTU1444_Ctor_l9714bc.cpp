// UnkTU1444: constructor of a class built on the fn_7100969000 base, with an event of mode 4 at +0x90 (it
// holds a 0x100-byte payload), cleared state and an empty array at +0x208.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU1130.h"
#include "game/UnkTU1440.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU376.h"
#include "types.h"

// A point that may be unset.
struct UnkOptionalPoint_l9714bc {
    f32 x;
    f32 y;
    f32 z;
    bool set;

    void Clear() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        set = false;
    }
};

struct UnkEvent_l9714bc {
    void** vtable;
    u8 pad_0x8[4];
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    u8 pad_0x15[3];
    UnkOptionalPoint_l9714bc field_0x18;
    UnkOptionalPoint_l9714bc field_0x28;
    u32 mode;  // 0x38
    u8 pad_0x3c[4];
    alignas(8) u8 payload[0x100];  // 0x40
    bool field_0x140;
    u8 pad_0x141;
    bool field_0x142;
    u8 pad_0x143;
    bool field_0x144;

    UnkEvent_l9714bc() {
        field_0xc = false;
        field_0x14 = false;
        mode = 0;
        field_0x18.Clear();
        field_0x28.Clear();
        vtable = g_unk_7101a6bff8 + 2;
        fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(payload));
        mode = 4;
        field_0x140 = false;
        field_0x142 = false;
        field_0x144 = false;
    }
};
static_assert(sizeof(UnkEvent_l9714bc) == 0x148, "layout");

struct UnkCtorObject_l9714bc {
    void** vtable;
    u8 pad_0x8[0x88];
    UnkEvent_l9714bc event;  // 0x90
    u64 field_0x1d8;
    u64 field_0x1e0;
    u64 field_0x1e8;
    u64 field_0x1f0;
    u64 field_0x1f8;
    u32 field_0x200;
    bool field_0x204;
    bool field_0x205;
    base::global::CRntVector<u64> field_0x208;
};
static_assert(__builtin_offsetof(UnkCtorObject_l9714bc, field_0x1d8) == 0x1d8, "layout");
static_assert(__builtin_offsetof(UnkCtorObject_l9714bc, field_0x208) == 0x208, "layout");

void fn_71009714bc(UnkCtorObject_l9714bc* self, u32 kind) {
    fn_7100969000(reinterpret_cast<char*>(self), kind);
    self->vtable = g_unk_7101a853b8 + 2;
    new (&self->event) UnkEvent_l9714bc();
    self->field_0x1d8 = 0;
    self->field_0x1e0 = 0;
    self->field_0x1e8 = 0;
    self->field_0x1f0 = 0;
    self->field_0x1f8 = 0;
    self->field_0x200 = 0;
    self->field_0x204 = false;
    self->field_0x205 = false;
    new (&self->field_0x208) base::global::CRntVector<u64>(0xf);
}
