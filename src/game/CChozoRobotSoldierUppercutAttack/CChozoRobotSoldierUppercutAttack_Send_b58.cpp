// CChozoRobotSoldierUppercutAttack's unit (tools/tu_map.py): when the owner's (+0x8) component at +0x240 is
// a CChozoRobotSoldierAIComponent that accepts the argument (fn_71004745a8), once (flag at +0x40): unless
// the owner's sub-object at +0x220 knows the hash the member at +0x28 gives, sends it a zero under a fixed
// hash (refl_SendActionToTrack) and sets the flag (fn_710046aa10's body).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "../../game_s2/UnkSpitSend.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "types.h"

struct UnkCrsUpHashed_b58 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkCrsUpProvider_b58 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkCrsUpHashed_b58** vf_0x18(UnkActor* owner);
};

struct UnkCrsUp_b58 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x18];
    UnkCrsUpProvider_b58* field_0x28;
    u8 pad_0x30[0x10];
    bool field_0x40;
};

void fn_710046ab68(UnkCrsUp_b58* self, void* arg) {
    base::reflection::ReflectedObject* component =
        static_cast<base::reflection::ReflectedObject*>(self->owner->field_0x240);
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710046ea2c()) || !fn_71004745a8(component, arg))
        return;
    if (self->field_0x40)
        return;
    UnkActor* owner = self->owner;
    UnkAnimationComponent* target = static_cast<UnkAnimationComponent*>(owner->field_0x220);
    if (!target)
        return;
    if (fn_710117ae38(target, (*self->field_0x28->vf_0x18(owner))->hash, false))
        return;
    base::reflection::refl_SendActionToTrack(static_cast<UnkAnimationComponent*>(self->owner->field_0x220),
                                             0xde6f5a5d963ca497, 0xf4061ff25a2163d6, 0, &g_action_blend_time_default,
                                             &g_anim_time_ref_start);
    self->field_0x40 = true;
}
