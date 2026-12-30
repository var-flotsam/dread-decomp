// CObsydomithonAIComponent's unit (tools/tu_map.py): when the owner (+0x30) has a controller (+0x220) and a
// movement object (+0x1f0), takes the x of the object's vector (virtual slot 0x210) and sends ids 4 and 8
// (swapped by sign, past +-0.001) through fn_71011785a8 and fn_7101178564 (as
// CShakernautAIComponent_Flip_b53.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkMovementComponentSlots.h"
#include "types.h"
#include "game/UnkShakernautId.h"

// As src/game/CShakernautAIComponent/CShakernautAIComponent_Flip_b53.cpp declares them.
struct UnkShakernautCtrl_b53;

struct UnkObsyAI_A4_b71 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

void fn_710062cc94(UnkObsyAI_A4_b71* self) {
    UnkActor* owner = self->owner;
    UnkShakernautCtrl_b53* ctrl = static_cast<UnkShakernautCtrl_b53*>(owner->field_0x220);
    CMovementComponent* mover = static_cast<CMovementComponent*>(owner->field_0x1f0);
    if (!ctrl || !mover)
        return;
    UnkKraidCreatureVec v = CallSlot0x210(mover);
    if (v.x < -0.001f) {
        UnkShakernautId_b53 a;
        a.value = 8;
        fn_71011785a8(ctrl, &a, false, false);
        UnkShakernautId_b53 b;
        b.value = 4;
        fn_7101178564(ctrl, &b, true, false);
    } else if (v.x > 0.001f) {
        UnkShakernautId_b53 a;
        a.value = 4;
        fn_71011785a8(ctrl, &a, false, false);
        UnkShakernautId_b53 b;
        b.value = 8;
        fn_7101178564(ctrl, &b, true, false);
    } else {
        UnkShakernautId_b53 a;
        a.value = 8;
        fn_71011785a8(ctrl, &a, false, false);
        UnkShakernautId_b53 b;
        b.value = 4;
        fn_7101178564(ctrl, &b, true, false);
    }
}
