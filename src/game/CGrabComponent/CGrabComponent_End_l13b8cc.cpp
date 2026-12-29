// CGrabComponent unit (tools/tu_map.py unit 2709): ends the grab the component is in (its grabber's, when it is
// the grabbed one): clears both components, gives both actors their movement back where they stand and tells
// both actors' scripts ("OnEndGrab", "OnEndGrabbedBy").
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStatics_710113f730.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CElectricReactionComponent.h"
#include "game/CGrabComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/IsPositionOnScreen.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrabComponentFields.h"
#include "game/UnkRenderManager.h"
#include "game/UnkStateParams.h"
#include "game/UnkTU54.h"
#include "game_s2/WeakHandle.h"

static inline void Enable(void* component, bool on) {
    fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(component), on);
}

// The direction the angles point an actor's z axis in.
static inline base::math::Vector3 Direction(const base::math::Vector3& angle) {
    base::math::Matrix44 rotation = fn_7100078fc8(angle);
    return base::math::Vector3(rotation.m[2], rotation.m[6], rotation.m[10]);
}

void fn_710113b8cc(UnkGrabComponent_ovb0057* component) {
    auto* self = reinterpret_cast<UnkGrabComponentFields*>(component);
    bool face_forward = self->field_0xe8.field_0x10.field_0x2a;
    self->field_0x1d8 = false;
    self->field_0xe8.Clear();
    if (self->grabber && self->grabber->target) {
        fn_710113b8cc(reinterpret_cast<UnkGrabComponent_ovb0057*>(self->grabber->target->grab));
        return;
    }

    self->field_0x1a8 = 0;
    UnkGrabComponentActor* grabbed = self->grabbed ? self->grabbed->target : nullptr;
    UnkSmartObjectActor* other = nullptr;  // the same actor
    if (self->grabbed && self->grabbed->target) {
        fn_710021a088(g_unk_7101d47300, self->field_0xc0);
        UnkGrabComponentFields* other_grab = grabbed->grab;
        ResetRef(&other_grab->grabber);
        other_grab->field_0xe8.Clear();
        ResetRef(&self->grabbed);
        other_grab->field_0x1a8 = 0;
        if (grabbed->field_0x220)
            fn_710117ab64(grabbed->field_0x220, false, &g_unk_7172a090e8.field_0x20);
        if (UnkActorObject_0x1f0* mover = grabbed->field_0x1f0) {
            Enable(mover, true);
            base::math::Vector3 angle = grabbed->xform.GetAngle();
            mover->vf_0x1e8(false);
            grabbed->vf_0xd8(&angle, true);
            base::math::Vector3 direction = Direction(angle);
            mover->vf_0x208(&direction);
        }
        if (grabbed->field_0x238)
            Enable(grabbed->field_0x238, true);
        other = reinterpret_cast<UnkSmartObjectActor*>(grabbed);
    }

    if (self->owner->field_0x220)
        fn_710117ab64(self->owner->field_0x220, false, &g_unk_7172a090e8.field_0x20);
    if (UnkActorObject_0x1f0* mover = self->owner->field_0x1f0) {
        Enable(mover, true);
        base::math::Vector3 angle = self->owner->xform.GetAngle();
        mover->vf_0x1e8(false);
        self->owner->vf_0xd8(&angle, true);
        if (face_forward) {
            base::math::Vector3 direction = Direction(self->owner->xform.GetAngle());
            mover->vf_0x208(&direction);
        }
    }
    if (UnkActorObject_0x208* movement = self->owner->field_0x208) {
        base::math::Vector3 position = self->owner->xform.GetTranslation();
        movement->vf_0x1b0(&position);
        movement->vf_0x190(&position);
        self->owner->vf_0xd0(&position, true);
        movement->Set_0x22f8(false);
        UnkStateParams params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
        if (!fn_71007cfd8c(other)) {
            UnkAnimationComponent* animation = self->owner->field_0x220;
            if (animation && !fn_710117b348(animation, fn_7100c1ee78()))
                params.request.action = GameManagerIdTable().field_0x1d78.data->Key();
            fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &params);
        }
    }
    if (self->owner->field_0x238)
        Enable(self->owner->field_0x238, true);
    fn_710113bf5c(component, false);

    if (self->owner->field_0x240)
        self->owner->field_0x240->vf_0x360();
    auto* other_actor = reinterpret_cast<UnkGrabComponentActor*>(other);
    if (other_actor->field_0x240)
        other_actor->field_0x240->vf_0x360();
    if (self->owner->field_0x228)
        fn_7101173c48(self->owner->field_0x228, 1);
    if (other_actor->field_0x228)
        fn_7101173c48(other_actor->field_0x228, 1);

    if (grabbed) {
        UnkScriptCaller* script = self->owner->script;
        UnkScriptCaller* other_script = grabbed->script;
        if (script)
            fn_7100305088(script, "OnEndGrab", "s", grabbed->name.Text());
        if (other_script)
            fn_7100305088(other_script, "OnEndGrabbedBy", "");
    }
}
