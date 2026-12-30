// Unit 1118: steps the state's selection by its step, wrapping or bouncing at the ends of the list as
// its mode says, records whether the item there is ready and selects it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListObject_b0169.h"
#include "game/UnkReadyObject_b0169.h"
#include "game/UnkTU1118Stepper.h"
#include "types.h"

struct UnkAIStateSelect_b0169;
bool fn_71006fe16c(UnkAIStateSelect_b0169* self, s32 index);

bool fn_71006ff330(UnkTU1118Stepper* self) {
    s32 step = self->step;
    s32 target;
    if (self->field_0xac < 0) {
        target = self->field_0xac + 1;
        if (target == 0)
            target = self->field_0xb4;
    } else {
        target = self->field_0xac + step;
        s32 count = UnkTU1118Stepper::Count(self->List());
        if (target < 0 || target >= count) {
            if (!self->field_0x148 || self->field_0x144 == UnkTU1118BounceOrWrap_Wrap) {
                if (self->step > 0)
                    target = 0;
                else if (count > 0)
                    target = count - 1;
            } else if (self->field_0x144 == UnkTU1118BounceOrWrap_Bounce) {
                step = -self->step;
                target = self->field_0xac + step;
            }
        }
        UnkListObject_b0169* list = self->List();
        UnkReadyObject_b0169* item;
        if (step >= 0)
            item = self->At(list, self->field_0xac);
        else
            item = self->At(list, target);
        self->field_0x12c9c = item->vf_0x20();
    }
    self->step = step;
    return fn_71006fe16c(reinterpret_cast<UnkAIStateSelect_b0169*>(self), target);
}
