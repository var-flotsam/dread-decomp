// CSamusMovement's unit (unit 1501): when the character class has a CCharClassForceRotationOnActionTrack,
// turns the actor a quarter turn towards the side it moves to, plays that side's action and restarts the
// animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "game/UnkActionSend.h"
#include "types.h"

using base::global::CStrId;

// The CCharClassForceRotationOnActionTrack record: the action for each side.
struct UnkForceRotationTrack_l9eaa88 {
    u8 pad_0x0[0x18];
    CStrId left;   // +0x18
    CStrId right;  // +0x20
};

struct UnkTurnActor_l9eaa88;
struct UnkTurnActorVtbl_l9eaa88 {
    void* slots[0x118 / 8];
    void (*SetTransform)(UnkTurnActor_l9eaa88* self, Transform* xform, base::reflection::UnkReflTypeIdArg* how);
};
struct UnkTurnActor_l9eaa88 {
    UnkTurnActorVtbl_l9eaa88* vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // +0x38
    u8 pad_0x94[0x18c];
    void* animation;  // +0x220
    u8 pad_0x228[0x198];
    bool field_0x3c0;
};
static_assert(__builtin_offsetof(UnkTurnActor_l9eaa88, animation) == 0x220, "");
static_assert(__builtin_offsetof(UnkTurnActor_l9eaa88, field_0x3c0) == 0x3c0, "");

struct UnkSamusMovement_l9eaa88 {
    u8 pad_0x0[0x30];
    UnkTurnActor_l9eaa88* actor;  // +0x30
    u8 pad_0x38[0x6b0];
    f32 field_0x6e8;
};

static inline const UnkForceRotationTrack_l9eaa88* Track(const UnkTrackQuery& query) {
    return reinterpret_cast<const UnkForceRotationTrack_l9eaa88*>(query.result);
}

// Turns the actor to `yaw`.
static inline void Face(UnkSamusMovement_l9eaa88* self, f32 yaw) {
    UnkTurnActor_l9eaa88* actor = self->actor;
    Transform* xform = &actor->xform;
    xform->SetAngle(base::math::Vector3(0.0f, yaw, 0.0f));
    base::reflection::UnkReflTypeIdArg how;
    how.id = 2;
    actor->vtable->SetTransform(actor, xform, &how);
    actor->field_0x3c0 = true;
}

bool fn_71009eaa88(void* movement) {
    UnkSamusMovement_l9eaa88* self = static_cast<UnkSamusMovement_l9eaa88*>(movement);
    UnkTrackQuery query = {fn_7100c1ee78(), nullptr, -1.0f};
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->actor->animation);
    if (!animation)
        return false;
    fn_710117b08c(animation, &query);
    if (!query.result)
        return false;
    if (self->field_0x6e8 >= 0.0f) {
        Face(self, 1.57f);
        const CStrId& action = Track(query)->right;
        if (action.data != &g_string_pool->empty)
            UnkSendAction(self->actor->animation, action.data->Key(), 0xf4061ff25a2163d6, 0,
                          g_action_blend_time_zero, g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
    } else {
        Face(self, -1.57f);
        const CStrId& action = Track(query)->left;
        if (action.data != &g_string_pool->empty)
            UnkSendAction(self->actor->animation, action.data->Key(), 0xf4061ff25a2163d6, 0,
                          g_action_blend_time_zero, g_anim_time_ref_start, base::global::timeline::AllLayers().bits);
    }
    fn_7101176a88(static_cast<UnkActorTarget*>(self->actor->animation), true);
    return true;
}
