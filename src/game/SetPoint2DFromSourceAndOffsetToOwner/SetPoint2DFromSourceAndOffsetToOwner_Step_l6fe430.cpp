// Unit 1118: finds the item a step away from `index`, wrapping or bouncing at the ends of the list as
// the state's mode says, and reports the index it settled on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListObject_b0169.h"
#include "game/UnkReadyObject_b0169.h"
#include "game/UnkTU1118Stepper.h"
#include "types.h"

namespace {
// The item at `index`, reporting the index looked at.
inline UnkReadyObject_b0169* ItemAt(UnkTU1118Stepper* self, UnkListObject_b0169* list, s32 index,
                                    s32* found_index) {
    UnkReadyObject_b0169* item = self->At(list, index);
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
        if (!self->field_0x148)
            return nullptr;
        switch (self->field_0x144) {
        case UnkTU1118BounceOrWrap_Wrap:
            if (step > 0)
                return ItemAt(self, list, 0, found_index);
            return ItemAt(self, list, count - 1, found_index);
        case UnkTU1118BounceOrWrap_Bounce:
            return ItemAt(self, list, index - step, found_index);
        default:
            return nullptr;
        }
    }
    return ItemAt(self, list, next, found_index);
}
