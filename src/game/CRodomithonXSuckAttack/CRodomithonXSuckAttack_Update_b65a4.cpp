// CRodomithonXSuckAttack's unit (tools/tu_map.py): the attack's update. In state 1 the timer at +0x34
// counts down by the step and moves to state 0 (fn_7100664724) when it runs out; in state 0 the timer
// at +0x38 does the same and moves to state 1. Unless the byte at +0x121e of the owner's AI component
// (+0x240 of the owner at +0x8) is set, it moves to state 2; then the base update (fn_71003609a8) runs
// with the step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkRodomithonXSuckAttack.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

struct UnkSuckAI_b65a4 {
    u8 pad_0x0[0x121e];
    bool field_0x121e;
};

struct UnkSuckAttack_b65a4;
void fn_7100664724(UnkSuckAttack_b65a4* self, s32 state);

void fn_7100664bcc(UnkSuckAttack_b65a4* attack, f32 dt) {
    auto* self = reinterpret_cast<UnkRodomithonXSuckAttack*>(attack);
    switch (self->field_0x28.field_0x8) {
    case 0:
        self->field_0x28.field_0x10 -= dt;
        if (self->field_0x28.field_0x10 < 0.0f)
            fn_7100664724(attack, 1);
        break;
    case 1:
        self->field_0x28.field_0xc -= dt;
        if (self->field_0x28.field_0xc < 0.0f)
            fn_7100664724(attack, 0);
        break;
    }
    if (!static_cast<UnkSuckAI_b65a4*>(OwnerActor(self)->field_0x240)->field_0x121e)
        fn_7100664724(attack, 2);
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
}
