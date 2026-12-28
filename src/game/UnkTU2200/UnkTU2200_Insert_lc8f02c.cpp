// Unit 2200 (CCutSceneDef's unit): copies a 0xa0-byte element in at an index of the unit's array,
// moving the later elements up one place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/UnkElemA0Array_b42a3.h"
#include "game/UnkTU2200.h"
#include "types.h"

// As src/game/CCutSceneDef/CCutSceneDef_b42.cpp declares them.
struct UnkElemA0_b42a3 {
    u8 unk_0x0[0xa0];
};

using UnkPathId_lc8f02c = base::UnkStrIdMemberOf<g_file_path_pool>;

// The element as its move constructor sees it.
struct UnkCutSceneElem_lc8f02c {
    base::UnkStrIdMember field_0x0;
    UnkPathId_lc8f02c field_0x8;
    base::UnkStrIdMember field_0x10;
    base::UnkStrIdMember field_0x18;
    u16 field_0x20;
    u32 field_0x24;
    void* field_0x28;
    void* field_0x30;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;
    u32 field_0x44;
    u64 field_0x48;
    u64 field_0x50;
    base::UnkStrIdMember field_0x58;
    base::UnkStrIdMember field_0x60;
    u32 field_0x68;
    void* field_0x70;
    void* field_0x78;
    u32 field_0x80;
    u32 field_0x84;
    u32 field_0x88;
    u32 field_0x8c;
    u64 field_0x90;
    UnkPathId_lc8f02c field_0x98;

    UnkCutSceneElem_lc8f02c(UnkCutSceneElem_lc8f02c&& other)
        : field_0x0(static_cast<base::UnkStrIdMember&&>(other.field_0x0)),
          field_0x8(static_cast<UnkPathId_lc8f02c&&>(other.field_0x8)),
          field_0x10(static_cast<base::UnkStrIdMember&&>(other.field_0x10)),
          field_0x18(static_cast<base::UnkStrIdMember&&>(other.field_0x18)),
          field_0x20(other.field_0x20),
          field_0x24(other.field_0x24),
          field_0x28(other.field_0x28),
          field_0x30(other.field_0x30),
          field_0x38(other.field_0x38),
          field_0x3c(other.field_0x3c),
          field_0x40(other.field_0x40),
          field_0x44(other.field_0x44),
          field_0x48(other.field_0x48),
          field_0x50(other.field_0x50),
          field_0x58(static_cast<base::UnkStrIdMember&&>(other.field_0x58)),
          field_0x60(static_cast<base::UnkStrIdMember&&>(other.field_0x60)),
          field_0x68(other.field_0x68),
          field_0x70(other.field_0x70),
          field_0x78(other.field_0x78),
          field_0x80(other.field_0x80),
          field_0x84(other.field_0x84),
          field_0x88(other.field_0x88),
          field_0x8c(other.field_0x8c),
          field_0x90(other.field_0x90),
          field_0x98(static_cast<UnkPathId_lc8f02c&&>(other.field_0x98)) {
        other.field_0x28 = nullptr;
        other.field_0x30 = nullptr;
        other.field_0x38 = 0;
        other.field_0x70 = nullptr;
        other.field_0x78 = nullptr;
        other.field_0x80 = 0;
    }
};
static_assert(sizeof(UnkCutSceneElem_lc8f02c) == 0xa0);

static inline UnkCutSceneElem_lc8f02c* Elems(UnkElemA0Array_b42a3* self) {
    return reinterpret_cast<UnkCutSceneElem_lc8f02c*>(self->data);
}

// Copies `value` in at `index`, shifting the later elements up (base::global::CRntVector::Insert, with the
// reallocation out of line).
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100c8f02c(UnkElemA0Array_b42a3* self, const UnkElemA0_b42a3* value, u32 index) {
    u32 n = self->count;
    u32 capacity = self->capacity;
    UnkElemA0_b42a3* slot;
    if (n == index) {
        if (capacity <= n && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)capacity <= (s32)index)
            for (;;) {
            }
        fn_7100c8b9c8(self, capacity);
        // The end slot, taken from the array's own element type.
        slot = &self->data[self->count];
    } else {
        if (capacity <= n && self->step != 0)
            capacity = (n / self->step + 1) * self->step;
        fn_7100c8b9c8(self, capacity);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkCutSceneElem_lc8f02c* q = &Elems(self)[i];
            new (q + 1) UnkCutSceneElem_lc8f02c(static_cast<UnkCutSceneElem_lc8f02c&&>(*q));
            fn_7100c886c0(&Elems(self)[i]);
            if (i == 0)
                break;
        }
        slot = reinterpret_cast<UnkElemA0_b42a3*>(&Elems(self)[index]);
    }
    fn_7100c8bba4(slot, value);
    ++self->count;
}
