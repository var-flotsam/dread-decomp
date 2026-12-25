// tools/tu_map.py unit 134: makes a switch object busy, recording off when its owner's member flag
// is set and on otherwise (off too when the object is not on).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSwitchObject.h"
#include "game/UnkTU285.h"
#include "types.h"

struct UnkMember134_l14736c {
    u8 pad_0x0[0x258];
    bool field_0x258;
};

static inline void Lock134(UnkSwitchObject* self, s32 state) {
    self->field_0x240 = true;
    self->field_0x244 = state;
}

void fn_710014736c(UnkSwitchObject* self) {
    if (self->field_0x121) {
        s32 state = !static_cast<UnkMember134_l14736c*>(self->field_0x160->field_0x78)->field_0x258;
        if (!self->field_0x240)
            fn_7100208bb4(self->field_0x28, false);
        Lock134(self, state);
    } else {
        Lock134(self, 1);
    }
}
