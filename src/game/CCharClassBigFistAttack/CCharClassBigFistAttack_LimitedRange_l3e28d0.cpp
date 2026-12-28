// CCharClassBigFistAttack's unit (tools/tu_map.py unit 586): a value of the target's AI (+0x240) that is no less
// than the attack's own (+0x44, the tunable's when negative): the AI's value while the one fn_71010fc68c finds is
// within ten of zero, else the attack's; zero when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassBigFistAttack.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkBigFistAI_l3e28d0;
struct UnkBigFistAIVtable_l3e28d0 {
    u8 pad_0x0[0x3c8];
    f32 (*fn_0x3c8)(UnkBigFistAI_l3e28d0*);
};
struct UnkBigFistAI_l3e28d0 {
    const UnkBigFistAIVtable_l3e28d0* vtable;
};

struct UnkBigFistOwner_l3e28d0 {
    u8 pad_0x0[0x240];
    UnkBigFistAI_l3e28d0* ai;  // 0x240
};

struct UnkBigFistSelf_l3e28d0 {
    u8 pad_0x0[0x44];
    f32 field_0x44;

    // The attack's own value, the tunable's when it is negative.
    void GetLeast(f32* least) const {
        *least = field_0x44;
        if (*least < 0.0f)
            *least = g_tunable_char_class_big_fist_attack.fMaxAttackDistance;
    }
};

f32 fn_71003e28d0(UnkBigFistSelf_l3e28d0* self, UnkBigFistOwner_l3e28d0* owner) {
    UnkBigFistAI_l3e28d0* ai = owner ? owner->ai : nullptr;
    f32 result = 0.0f;
    f32 out = -1.0f;
    if (ai && fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &out)) {
        f32 least;
        self->GetLeast(&least);
        if (out + 10.0f >= 0.0f && out - 10.0f <= 0.0f) {
            f32 value = ai->vtable->fn_0x3c8(ai);
            result = value < least ? least : value;
        } else {
            result = least;
        }
    }
    return result;
}
