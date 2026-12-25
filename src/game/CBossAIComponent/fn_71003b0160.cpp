// Gets the value (+0x54) of the target the holder at +0x147a0 points at, reporting whether there is one.
// In state 1 it first builds a counted reference with fn_710023b580 on the member at +0x14770, hands it
// to the holder (fn_7100234f78) and moves to state 2.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "game/UnkTargetHolder.h"
#include "game_s2/WeakHandle.h"

struct UnkTarget {
    u8 pad_0x0[0x54];
    u32 field_0x54;
};

struct UnkComponent_71003b0160 {
    u8 pad_0x0[0x14770];
    u8 field_0x14770[0x28];
    u32 field_0x14798;
    u8 pad_0x1479c[4];
    base::CountedRef field_0x147a0;
};


bool CBossAIComponent_GetBossCameraFloorLandmarkY(UnkComponent_71003b0160* self, u32* out) {
    if (self->field_0x14798 == 1) {
        {
            UnkRefPtr reference = fn_710023b580(self->field_0x14770);
            // The reference's pointer is the handle's.
            fn_7100234f78(&self->field_0x147a0, reinterpret_cast<const base::CountedRef*>(&reference));
        }
        self->field_0x14798 = 2;
    }
    UnkTargetHolder* holder = static_cast<UnkTargetHolder*>(self->field_0x147a0.ptr);
    if (holder && holder->field_0x10) {
        *out = holder->field_0x10->field_0x54;
        return true;
    }
    return false;
}
