// CProtoCentralUnitComponent's unit: after the base update, unless the message is 7, takes the pending
// target (state 1 -> 2), pings its weak object and, when the manager allows it, sends the target's animation
// component a fixed action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkTU0.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "types.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU2730.h"

using UnkRef = base::UnkRefPtrMember;

struct UnkProtoUiManager {
    u8 pad_0x0[0xb14];
    u8 field_0xb14;
};

struct UnkProtoTarget {
    u8 pad_0x0[0x10];
    char* object;  // 0x10
};

struct UnkProtoCentralUnit_ovb0265 {
    u8 pad_0x0[0xa08];
    u8 field_0xa08[0x28];
    u32 state;  // 0xa30
    u8 pad_0xa34[4];
    base::CountedRef target;  // 0xa38
};

static inline void TakeTarget(UnkProtoCentralUnit_ovb0265* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember handle = fn_7100353be8(self->field_0xa08);
            fn_710031d208(&self->target, reinterpret_cast<base::CountedRef*>(&handle));
        }
        self->state = 2;
    }
}

// CLEANUP(steering): barrier: keeps the second load of the target's object
void fn_710077ded0(UnkProtoCentralUnit_ovb0265* self, s32 message) {
    fn_71007744d0(reinterpret_cast<UnkProtoCentralUnitBase_ovb0265*>(self), message);
    switch (message) {
    default:
        base::reflection::UnkReflTypeIdArg mode;
        base::reflection::UnkReflTypeIdArg mask;
        {
            TakeTarget(self);
            UnkProtoTarget* target = reinterpret_cast<UnkProtoTarget*>(self->target.ptr);
            if (!target)
                return;
            if (!target->object)
                return;
            // the original reads the object again
            asm("" : "+r"(target));
            if (void* o = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(target->object)))
                fn_71009c0f1c(o, 0xe43bbd07b9e307b9);
            if (fn_7101196fd8(static_cast<UnkProtoUiManager*>(g_unk_7101d47330)))
                return;
            if (static_cast<UnkProtoUiManager*>(g_unk_7101d47330)->field_0xb14)
                return;
            TakeTarget(self);
            void* animation =
                *reinterpret_cast<void**>(reinterpret_cast<UnkProtoTarget*>(self->target.ptr)->object + 0x220);
            if (!animation)
                return;
            mode.id = 0;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0xe43bbd07b9e307b9, 0xf4061ff25a2163d6, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
        }
        break;
    case 7:
        // message 7 leaves the target alone
        break;
    }
}
