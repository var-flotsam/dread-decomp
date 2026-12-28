// CNailongAIComponent's unit (tools/tu_map.py), fn_710062175c: after the base step (fn_7101108124), when the
// direction to the given actor, scaled on x by the speed (+0x148dc), points backwards outside +-0.01, the speed
// is negated and, if the side (+0x1483c: 1 while the old speed was negative) changes, ids 4/8 are set and cleared
// on the controller (+0x220) as CShakernautAIComponent_Flip_b53.cpp sends them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/math/CVectorOps.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "types.h"
#include "game/UnkShakernautId.h"

// As src/game/CShakernautAIComponent/CShakernautAIComponent_Flip_b53.cpp declares them.
struct UnkShakernautCtrl_b53;
// As src/game/CQuetzoaAIComponent/CQuetzoaAIComponent_b38.cpp declares it.
struct UnkQuetzoaAIComponent;

using base::math::CVector3D;

struct UnkNailongTurnState_A3_b76 {
    u32 side;  // 0x1483c
    u8 pad_0x4[0xa0 - 0x4];
    f32 speed;  // 0x148dc
};

struct UnkNailongTurnAI_A3_b76 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x1483c - 0x38];
    UnkNailongTurnState_A3_b76 state;  // 0x1483c
};

void CNailongAIComponent_FlipDirectionIfActorBehind(UnkNailongTurnAI_A3_b76* self, UnkActor* target) {
    UnkNailongTurnState_A3_b76* st = &self->state;
    fn_7101108124(reinterpret_cast<UnkQuetzoaAIComponent*>(self), target);
    CVector3D dir = CVector3D{target->field_0x44, target->field_0x54, target->field_0x64} -
             CVector3D{self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
    CVector3D n = Normalized(dir);
    f32 speed = st->speed;
    f32 d = speed * n.x + 0.0f * n.y + 0.0f * n.z;
    if (d < 0.0f && !(d + 0.01f >= 0.0f && d - 0.01f <= 0.0f)) {
        bool neg = speed < 0.0f;
        u32 side = st->side;
        st->speed = -speed;
        if (side != neg) {
            UnkShakernautId_b53 a1, b1, a2, b2;
            UnkShakernautCtrl_b53* ctrl = static_cast<UnkShakernautCtrl_b53*>(self->owner->field_0x220);
            st->side = neg;
            UnkShakernautId_b53* a = neg ? &a1 : &a2;
            a->value = neg ? 4 : 8;
            UnkShakernautId_b53* b = neg ? &b1 : &b2;
            u32 bv = neg ? 8 : 4;
            fn_71011785a8(ctrl, a, true, false);
            b->value = bv;
            fn_7101178564(ctrl, b, true, true);
        }
    }
}
