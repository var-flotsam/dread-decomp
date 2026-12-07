// CSamusMovement's unit (unit 1501): when the character class has a CCharClassForceRotationOnActionTrack,
// turns the actor a quarter turn towards the side it moves to, plays that side's action and restarts the
// animation. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;

extern ActionBlendTime g_action_blend_time_zero;  // reached through the GOT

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
    xform->SetAngle(base::math::CVector3D(0.0f, yaw, 0.0f));
    base::reflection::UnkReflTypeIdArg how;
    how.id = 2;
    actor->vtable->SetTransform(actor, xform, &how);
    actor->field_0x3c0 = true;
}

// Plays `action` when there is one (refl_EmitU32 with the caller's slots for the value and the type id).
static inline void Play(UnkSamusMovement_l9eaa88* self, const CStrId& action, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    if (&g_string_pool->empty != action.data) {
        void* animation = self->actor->animation;
        u64 key = action.data->Key();
        mode->id = 0;
        mask->id = base::reflection::UnkReflTypeId<base::reflection::UnkReflTypeIdTag>::id();
        CAnimationComponent_SendActionToTrack(animation, key, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_zero, &g_anim_time_ref_start, mask);
    }
}

bool fn_71009eaa88(void* movement) {
    UnkSamusMovement_l9eaa88* self = static_cast<UnkSamusMovement_l9eaa88*>(movement);
    UnkTrackQuery query = {fn_7100c1ee78(), nullptr, -1.0f};
    // Declared past a goto (no lifetime markers), so each side's request keeps its own slots.
    goto start;
    base::reflection::UnkReflTypeIdArg right_mode;
    base::reflection::UnkReflTypeIdArg right_mask;
    base::reflection::UnkReflTypeIdArg left_mode;
    base::reflection::UnkReflTypeIdArg left_mask;
start:
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->actor->animation);
    if (!animation)
        return false;
    fn_710117b08c(animation, &query);
    if (!query.result)
        return false;
    if (self->field_0x6e8 >= 0.0f) {
        Face(self, 1.57f);
        Play(self, Track(query)->right, &right_mode, &right_mask);
    } else {
        Face(self, -1.57f);
        Play(self, Track(query)->left, &left_mode, &left_mask);
    }
    fn_7101176a88(static_cast<UnkActorTarget*>(self->actor->animation), true);
    return true;
}
