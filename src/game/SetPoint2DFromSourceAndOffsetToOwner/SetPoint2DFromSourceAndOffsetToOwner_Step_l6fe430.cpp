// Unit 1118: finds the item a step away from `index`, wrapping or bouncing at the ends of the list as
// the state's mode says, and reports the index it settled on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListObject_b0169.h"
#include "game/UnkReadyObject_b0169.h"
#include "types.h"

// How the selection behaves past the ends of the list.
enum UnkTU1118StepMode : s32 {
    UnkTU1118StepMode_Bounce = 2,
    UnkTU1118StepMode_Wrap = 3,
};

struct UnkTU1118Stepper {
    u8 pad_0x0[0xac];
    s32 current;                      // 0xac
    u8 pad_0xb0[4];
    s32 field_0xb4;                   // 0xb4
    u8 pad_0xb8[4];
    s32 step;                         // 0xbc
    u8 pad_0xc0[0x78];
    UnkListObject_b0169* list;        // 0x138
    u8 has_list;                      // 0x140
    u8 pad_0x141[3];
    UnkTU1118StepMode mode;           // 0x144
    u8 has_mode;                      // 0x148
    u8 pad_0x149[0xc7];
    u8 has_alt;                       // 0x210
    u8 pad_0x211[7];
    u8 alt_list[8];                   // 0x218, a list object held in place
    u8 pad_0x220[0x12a7c];
    u8 item_ready;                    // 0x12c9c

    // The list, when there is one and it is ready.
    UnkListObject_b0169* List() {
        UnkListObject_b0169* result = nullptr;
        if (has_list) {
            result = list;
            if (result && !result->vf_0x20())
                result = nullptr;
        }
        return result;
    }

    // The number of items in the list's first entry.
    static s32 Count(UnkListObject_b0169* list) {
        if (!list || !list->vf_0x20() || !list->vf_0x28())
            return 0;
        return reinterpret_cast<UnkListObject_b0169*>(list->vf_0x30(0))->vf_0x28();
    }

    // The item at `index` (counted from the end of the second list when negative), or null.
    UnkReadyObject_b0169* Item(UnkListObject_b0169* list, s32 index) {
        if (index >= 0) {
            if (!list || !list->vf_0x20() || !list->vf_0x28())
                return nullptr;
            list->vf_0x28();
            UnkListObject_b0169* sub = reinterpret_cast<UnkListObject_b0169*>(list->vf_0x30(0));
            if (sub->vf_0x28() <= index)
                return nullptr;
            return sub->vf_0x30(index);
        }
        if (!has_alt)
            return nullptr;
        UnkListObject_b0169* alt = reinterpret_cast<UnkListObject_b0169*>(alt_list);
        s32 at = alt->vf_0x28() + index;
        if (at < 1 || at >= alt->vf_0x28())
            return nullptr;
        return alt->vf_0x30(at);
    }
};
static_assert(__builtin_offsetof(UnkTU1118Stepper, alt_list) == 0x218, "");
static_assert(__builtin_offsetof(UnkTU1118Stepper, item_ready) == 0x12c9c, "");

namespace {
// The item at `index`, reporting the index looked at.
inline UnkReadyObject_b0169* ItemAt(UnkTU1118Stepper* self, UnkListObject_b0169* list, s32 index,
                                    s32* found_index) {
    UnkReadyObject_b0169* item = self->Item(list, index);
    if (found_index)
        *found_index = index;
    return item;
}
}  // namespace

void* fn_71006fe430(void* state, void* items, s32 index, s32 step, void* out_index) {
    UnkTU1118Stepper* self = static_cast<UnkTU1118Stepper*>(state);
    UnkListObject_b0169* list = static_cast<UnkListObject_b0169*>(items);
    s32* found_index = static_cast<s32*>(out_index);
    if (found_index)
        *found_index = -1;
    s32 next;
    if (index >= 0) {
        next = index + step;
    } else {
        next = index + 1;
        if (next == 0) {
            next = self->field_0xb4;
        } else {
            UnkReadyObject_b0169* item = ItemAt(self, list, next, found_index);
            if (item)
                return item;
        }
    }
    s32 count = UnkTU1118Stepper::Count(list);
    if (count >= 1 && (next < 0 || next >= count)) {
        if (!self->has_mode)
            return nullptr;
        switch (self->mode) {
        case UnkTU1118StepMode_Wrap:
            if (step > 0)
                return ItemAt(self, list, 0, found_index);
            return ItemAt(self, list, count - 1, found_index);
        case UnkTU1118StepMode_Bounce:
            return ItemAt(self, list, index - step, found_index);
        default:
            return nullptr;
        }
    }
    return ItemAt(self, list, next, found_index);
}
