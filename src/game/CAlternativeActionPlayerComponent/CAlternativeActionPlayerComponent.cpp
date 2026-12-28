// In the CAlternativeActionPlayerComponent unit: when the component accepts the request (vtable
// slot 0x168) and its target at +0x10 (slot 0x170), hands the target and the two floats after it
// to fn_7100711fe8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkAltActionTarget {
    u8 data[0x8];
    f32 field_0x8;
    f32 field_0xc;
};

struct UnkAltActionRequest {
    u8 pad_0x0[0x10];
    UnkAltActionTarget target;
};

struct UnkAltActionPlayer {
    void** vtable;
};

void CAlternativeActionPlayerComponent_TryPlayActionByAccumulatedChance(UnkAltActionPlayer* self, UnkAltActionTarget* target, f32 a, f32 b);

void fn_7100711f78(UnkAltActionPlayer* self, UnkAltActionRequest* request) {
    typedef bool (*Accept)(UnkAltActionPlayer*, void*);
    if (reinterpret_cast<Accept>(self->vtable[0x168 / 8])(self, request)) {
        UnkAltActionTarget* target = &request->target;
        if (reinterpret_cast<Accept>(self->vtable[0x170 / 8])(self, target))
            CAlternativeActionPlayerComponent_TryPlayActionByAccumulatedChance(self, target, target->field_0x8, target->field_0xc);
    }
}
