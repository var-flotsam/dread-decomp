// Unit 281 (base::reflection): finds the first active entry of a list, hands it to the target record
// and applies it with the entry's vector (or the default one when that is all zero).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkApplyRecord_ovb0108;
struct UnkApplyObject_ovb0108;
struct UnkApplyVec_ovb0108;

void fn_71001ef898(UnkApplyRecord_ovb0108* self, UnkApplyObject_ovb0108* obj, void* a, void* b, bool c, bool d,
                   const UnkApplyVec_ovb0108* v, f32 t);
void fn_71001ee904(UnkApplyRecord_ovb0108* record, UnkApplyObject_ovb0108* obj);

struct UnkApplyQuad_l2003ec {
    u32 x, y, z, w;
};

struct UnkApplyEntry_l2003ec {
    UnkApplyObject_ovb0108* object;  // 0x0
    UnkApplyQuad_l2003ec vec;        // 0x8
    u8 pad_0x18[8];
    bool active;  // 0x20
    u8 pad_0x21[7];
};

struct UnkApplyList_l2003ec {
    u8 pad_0x0[8];
    UnkApplyEntry_l2003ec* entries;  // 0x8
    u32 count;                       // 0x10
    u8 pad_0x14[0x1c];
    UnkApplyQuad_l2003ec defaultVec;  // 0x30
    u8 pad_0x40[8];
    UnkApplyObject_ovb0108* stack[8];  // 0x48
    u32 stackCount;                      // 0x88
    u8 pad_0x8c[0x14];
    UnkApplyRecord_ovb0108* record;  // 0xa0
    u8 pad_0xa8[0x30];
    u8 field_0xd8[0xc];
    f32 field_0xe4;
    u8 pad_0xe8[0x59];
    bool field_0x141;
    u8 pad_0x142;
    bool field_0x143;
    bool field_0x144;
};

void fn_71002003ec(UnkApplyList_l2003ec* self) {
    if (!self->record || !self->field_0x141)
        return;
    bool flag = self->field_0x143;
    UnkApplyEntry_l2003ec* end = self->entries + self->count;
    for (UnkApplyEntry_l2003ec* e = self->entries; e != end; ++e) {
        if (!e->active)
            continue;
        fn_71001ee904(self->record, e->object);
        UnkApplyRecord_ovb0108* record = self->record;
        UnkApplyObject_ovb0108* top = self->stackCount ? self->stack[self->stackCount - 1] : nullptr;
        if (e->vec.z != 0 || e->vec.w != 0 || e->vec.x != 0 || e->vec.y != 0)
            fn_71001ef898(record, top, nullptr, (void*)&e->vec, flag, self->field_0x144,
                          (const UnkApplyVec_ovb0108*)self->field_0xd8, self->field_0xe4);
        else
            fn_71001ef898(record, top, nullptr, (void*)&self->defaultVec, flag, self->field_0x144,
                          (const UnkApplyVec_ovb0108*)self->field_0xd8, self->field_0xe4);
        return;
    }
}
