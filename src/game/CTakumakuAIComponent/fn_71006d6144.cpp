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
    u8 flag_0x14746;
};

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
u8 fn_71006d6144(UnkTakumaku_71006d6144* self) {
    void* busy = self->owner->busy;
    if (busy) {
        if (fn_7101136308(busy))
            return self->flag_0x14746;
    }
    return 0;
}
