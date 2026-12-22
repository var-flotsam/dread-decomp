// Unit 281 (base::reflection): finds the first active entry of an item's list, hands its object to
// the target record and applies it with the entry's vector (or the default one when that is all
// zero). Names and layouts are placeholders.
#include "types.h"

struct UnkItem;
struct UnkApplyRecord_ovb0108;
struct UnkApplyObject_ovb0108;
struct UnkApplyVec_ovb0108;

void fn_71001ef898(UnkApplyRecord_ovb0108* self, UnkApplyObject_ovb0108* obj, void* a, void* b, bool c, bool d,
                   const UnkApplyVec_ovb0108* v, f32 t);
char* fn_71001ee904(char* p0, char* p1);

struct UnkApplyQuad_l2003ec {
    u32 x, y, z, w;
};

struct UnkApplyEntry_l2003ec {
    UnkApplyObject_ovb0108* object;  // 0x0
    UnkApplyQuad_l2003ec vec;        // 0x8
    u8 pad_0x18[8];
    bool active;  // 0x20
    u8 pad_0x21[7];

    bool HasZeroVec() const { return vec.z == 0 && vec.w == 0 && vec.x == 0 && vec.y == 0; }
};

struct UnkApplyList_l2003ec {
    u8 pad_0x0[8];
    UnkApplyEntry_l2003ec* entries;  // 0x8
    u32 count;                       // 0x10
    u8 pad_0x14[0x1c];
    UnkApplyQuad_l2003ec defaultVec;  // 0x30
    u8 pad_0x40[8];
    UnkApplyObject_ovb0108* stack[8];  // 0x48
    u32 stackCount;                    // 0x88
    u8 pad_0x8c[0x14];
    UnkApplyRecord_ovb0108* record;  // 0xa0
    u8 pad_0xa8[0x30];
    u8 field_0xd8[0xc];
    f32 field_0xe4;
    u8 pad_0xe8[0x59];
    bool field_0x141;
    u8 pad_0x142;
    u8 field_0x143;
    bool field_0x144;

    UnkApplyEntry_l2003ec* begin() const { return entries; }
    UnkApplyEntry_l2003ec* end() const { return entries + count; }
    UnkApplyObject_ovb0108* Top() const { return stackCount ? stack[stackCount - 1] : nullptr; }
};

void fn_71002003ec(UnkItem* item) {
    UnkApplyList_l2003ec* self = reinterpret_cast<UnkApplyList_l2003ec*>(item);
    if (!self->record || !self->field_0x141)
        return;
    if (self->count == 0)
        return;
    const u8 flag = self->field_0x143;
    for (const UnkApplyEntry_l2003ec& entry : *self) {
        if (!entry.active)
            continue;
        fn_71001ee904(reinterpret_cast<char*>(self->record), reinterpret_cast<char*>(entry.object));
        fn_71001ef898(self->record, self->Top(), nullptr,
                      (void*)(entry.HasZeroVec() ? &self->defaultVec : &entry.vec), flag, self->field_0x144,
                      reinterpret_cast<const UnkApplyVec_ovb0108*>(self->field_0xd8), self->field_0xe4);
        return;
    }
}
