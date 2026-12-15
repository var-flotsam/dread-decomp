// Unit 1118: finds the item a step away from `index`, wrapping or bouncing at the ends of the list as
// the state's mode says, and reports the index it settled on. Names and layouts are placeholders.
#include "game/UnkListObject_b0169.h"
#include "game/UnkReadyObject_b0169.h"
#include "types.h"

// How the selection behaves past the ends of the list.
enum UnkTU1118StepMode : s32 {
    UnkTU1118StepMode_Bounce = 2,
    UnkTU1118StepMode_Wrap = 3,
};

struct UnkTU1118Stepper {
    u8 pad_0x0[0xb4];
    s32 field_0xb4;                   // 0xb4
    u8 pad_0xb8[0x8c];
    UnkTU1118StepMode mode;           // 0x144
    u8 has_mode;                      // 0x148
    u8 pad_0x149[0xc7];
    u8 has_alt;                       // 0x210
    u8 pad_0x211[7];
    u8 alt_list[8];                   // 0x218, a list object held in place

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

    // The item at `index`, reporting the index looked at.
    UnkReadyObject_b0169* ItemAt(UnkListObject_b0169* list, s32 index, s32* found_index) {
        UnkReadyObject_b0169* item = Item(list, index);
        if (found_index)
            *found_index = index;
        return item;
    }
};
static_assert(__builtin_offsetof(UnkTU1118Stepper, alt_list) == 0x218, "");

UnkReadyObject_b0169* fn_71006fe430(UnkTU1118Stepper* self, UnkListObject_b0169* list, s32 index, s32 step,
                                    s32* found_index) {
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
            UnkReadyObject_b0169* item = self->ItemAt(list, next, found_index);
            if (item)
                return item;
        }
    }
    s32 count = UnkTU1118Stepper::Count(list);
    if (count < 1)
        return self->ItemAt(list, next, found_index);
    if (next >= 0 && next < count)
        return self->ItemAt(list, next, found_index);
    if (!self->has_mode)
        return nullptr;
    if (self->mode == UnkTU1118StepMode_Wrap) {
        if (step > 0)
            return self->ItemAt(list, 0, found_index);
        return self->ItemAt(list, count - 1, found_index);
    }
    if (self->mode != UnkTU1118StepMode_Bounce)
        return nullptr;
    return self->ItemAt(list, index - step, found_index);
}
