// From the CTakumakuAIComponent unit: when the object at +0x30's +0x258 reports busy
// (fn_7101136308), returns a flag byte at +0x14746.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttackComponent.h"
#include "types.h"

struct UnkTakumakuOwner_71006d6144 {
    u8 pad_0x0[0x258];
    void* busy;  // +0x258
};

struct UnkTakumaku_71006d6144 {
    u8 pad_0x0[0x30];
    UnkTakumakuOwner_71006d6144* owner;  // +0x30
    u8 pad_0x38[0x14746 - 0x38];
    bool flag_0x14746;
};

bool fn_71006d6144(UnkTakumaku_71006d6144* self) {
    bool result = false;
    void* busy = self->owner->busy;
    if (busy && fn_7101136308(busy) && self->flag_0x14746)
        result = true;
    return result;
}
