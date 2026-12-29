// CGrabComponent unit (tools/tu_map.py unit 2709): starts the grab of the actor the component holds at
// +0xf0: takes the actor, stops both actors' movement, guns and effects, aligns the owner to the grab and
// tells both actors' scripts ("OnStartGrab", "OnGrabbedBy").
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStatics_710113f730.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CCameraComponent.h"
#include "game/CElectricReactionComponent.h"
#include "game/CFXComponent.h"
#include "game/CGrabComponent.h"
#include "game/CGunComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/IsPositionOnScreen.h"
#include "game/UnkGameManager.h"
#include "game/UnkGrabComponentFields.h"
#include "game/UnkRenderManager.h"
#include "game/UnkStateParams.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU341.h"
#include "game/UnkTU58.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct CGrabComponent;
struct UnkGrabTarget_l13cf3c;
struct UnkAudioComponent_acm;
extern void* g_unk_7101a86c30[];
f32 fn_710021a074(char* p0);
void fn_710113ca5c(char* p0, char* p1, char* p2);
void CGrabComponent_RequestAnimAndClearTarget(UnkGrabComponent_ovb0057* self) asm("fn_710113ee18");
void CGrabComponent_ProbeTargetColliderPosition(CGrabComponent* self, Transform* out, UnkGrabTarget_l13cf3c* target,
                                                const Transform* from, const base::math::Vector3* a,
                                                const base::math::Vector3* b, f32 radius);
void fn_7101153164(char* p0);
char* fn_7101165844(char* p0);
void fn_710034f2d8(char* p0);
void fn_710071e4ac(UnkAudioComponent_acm* self);

static inline ReflectedObject* AsGrabCharClass(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100790104()) ? object : nullptr;
}

static inline UnkActorObject_0x1f0* AsCharacterMovement(UnkActorObject_0x1f0* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100975b3c()) ? object : nullptr;
}

static inline void Enable(void* component, bool on) {
    fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(component), on);
}

// Stops an actor's effects.
static inline void StopEffects(UnkGrabComponentActor* actor) {
    if (char* effects = actor->field_0x280) {
        fn_7101153164(effects);
        fn_7101152008(effects, false);
    }
}

static inline void SetIdentity(base::math::Matrix44* m) {
    for (u32 i = 0; i < 16; i++)
        m->m[i] = 0.0f;
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

// Makes `xform` the transform of a matrix alone, copied word by word: angles and scale are derived on first use.
static inline void SetMatrix(Transform* xform, const base::math::Matrix44& matrix) {
    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(xform->m), matrix);
    xform->angle.x = 0.0f;
    xform->angle.y = 0.0f;
    xform->angle.z = 0.0f;
    xform->scale.x = 0.0f;
    xform->scale.y = 0.0f;
    xform->scale.z = 0.0f;
    xform->flags = 8;
}

// The translation of `to` from `from`.
inline base::math::Vector3 Offset_l13c304(const base::math::Vector3& to, const base::math::Vector3& from) {
    return base::math::Vector3(to.x - from.x, to.y - from.y, to.z - from.z);
}

void fn_710113c304(UnkGrabComponent_ovb0057* component) {
    auto* self = reinterpret_cast<UnkGrabComponentFields*>(component);
    self->field_0xe8.field_0x0 = 2;
    UnkGrabComponentActor* other = self->field_0xe8.field_0x8 ? self->field_0xe8.field_0x8->target : nullptr;
    if (!other) {
        self->field_0xe8.Clear();
        return;
    }
    if (self->field_0xe0) {
        self->field_0xe0 = false;
        CGrabComponent_RequestAnimAndClearTarget(component);
    }
    UnkGrabComponentFields* other_grab = other->grab;
    if (!other_grab || !AsGrabCharClass(other_grab->char_class)) {
        self->field_0xe8.Clear();
        return;
    }

    self->field_0x1d8 = false;
    AssignRef(&self->grabbed, reinterpret_cast<UnkGrabComponentActorRef*>(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(other))));
    fn_710113ca5c(reinterpret_cast<char*>(other_grab), reinterpret_cast<char*>(self->owner),
                  reinterpret_cast<char*>(&self->field_0xe8.field_0x10));
    if (self->grabbed && self->grabbed->target) {
        self->field_0xc0 = fn_710021a074(reinterpret_cast<char*>(g_unk_7101d47300));
        fn_710021a088(g_unk_7101d47300, -1.0f);
    }

    Enable(self->owner->field_0x1f0, false);
    if (other->field_0x1f0)
        Enable(other->field_0x1f0, false);
    if (UnkActorObject_0x208* movement = self->owner->field_0x208) {
        movement->Set_0x22f8(true);
        if (!fn_71007cfd8c(reinterpret_cast<UnkSmartObjectActor*>(other))) {
            UnkStateParams params(reinterpret_cast<char*>(g_unk_7101a86c30) + 0x10);
            fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &params);
        }
    }
    if (!self->field_0xe8.field_0x10.send_actions)
        fn_710113c060(component);

    StopEffects(other);
    StopEffects(self->owner);
    if (other->field_0x1c0) {
        other->field_0x1c0->field_0x68 = 0;
        other->field_0x1c0->field_0x64 = false;
        fn_7101165844(reinterpret_cast<char*>(other->field_0x1c0));
    }
    if (self->owner->field_0x1c0) {
        self->owner->field_0x1c0->field_0x68 = 0;
        self->owner->field_0x1c0->field_0x64 = false;
        fn_7101165844(reinterpret_cast<char*>(self->owner->field_0x1c0));
    }
    self->field_0x1d0 = CStrId::Empty();
    if (self->field_0xe8.field_0x10.field_0x2b && !self->field_0xe8.field_0x10.field_0x2c && self->owner->field_0x2a8)
        fn_7100839b00(self->owner->field_0x2a8, false);
    if (self->owner->field_0x2f8)
        self->owner->field_0x2f8->field_0x9c = -3.40282347e+38f;
    if (other->field_0x238)
        Enable(other->field_0x238, false);
    if (self->owner->field_0x238)
        Enable(self->owner->field_0x238, false);
    fn_710113bf5c(component, true);

    self->field_0x190.field_0x0 = 0;
    self->field_0x190.time = 0.0f;
    self->field_0x190.start = self->owner->xform.GetTranslation();
    self->field_0x190.duration = reinterpret_cast<const f32&>(self->field_0xe8.field_0x10.field_0x24);
    if (self->field_0x190.duration <= 0.0f) {
        if (UnkActorObject_0x1f0* mover = AsCharacterMovement(self->owner->field_0x1f0)) {
            mover->vf_0x288();
            base::math::Matrix44 matrix;
            SetIdentity(&matrix);
            fn_710113cb74(component, reinterpret_cast<UnkTeleporterActor_b0233*>(other), &self->field_0xe8.field_0x10,
                          reinterpret_cast<UnkMatrix4_b0233*>(&matrix));
            Transform xform;
            SetMatrix(&xform, matrix);
            base::math::Vector3 offset = Offset_l13c304(xform.GetTranslation(), self->owner->xform.GetTranslation());
            CGrabComponent_ProbeTargetColliderPosition(
                reinterpret_cast<CGrabComponent*>(self), &xform, reinterpret_cast<UnkGrabTarget_l13cf3c*>(self->owner),
                &self->owner->xform, &offset, &offset, fn_7100080e30(g_unk_7101d47328));
            UnkGrabComponentActor* owner = self->owner;
            fn_7100233f84(reinterpret_cast<UnkTeleporterObject_b0233*>(owner),
                          const_cast<UnkMatrix4_b0233*>(reinterpret_cast<const UnkMatrix4_b0233*>(&xform.GetMatrix())), true);
            owner->field_0x3c0 = true;
            owner->field_0x3b0 = true;
            self->field_0x190.field_0x0 = 2;
        }
    }
    self->field_0x1ac.Reset();

    if (self->owner->field_0x240)
        self->owner->field_0x240->vf_0x348();
    if (other->field_0x240)
        other->field_0x240->vf_0x348();
    if (self->owner->field_0x2b0)
        fn_710034f2d8(self->owner->field_0x2b0);
    if (other->field_0x2b0)
        fn_710034f2d8(other->field_0x2b0);
    if (self->owner->field_0x2b8)
        fn_710071e4ac(self->owner->field_0x2b8);
    if (other->field_0x2b8)
        fn_710071e4ac(other->field_0x2b8);
    if (self->owner->field_0x200)
        fn_71010d80e8(self->owner->field_0x200, 3);
    if (other->field_0x200)
        fn_71010d80e8(other->field_0x200, 3);
    if (self->owner->field_0x228)
        fn_7101173c48(self->owner->field_0x228, 0);
    if (other->field_0x228)
        fn_7101173c48(other->field_0x228, 0);
    if (CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310))
        fn_71010e217c(camera);

    if (self->grabbed && self->grabbed->target) {
        UnkGrabComponentActor* target = self->grabbed->target;
        UnkScriptCaller* script = self->owner->script;
        UnkScriptCaller* target_script = target->script;
        if (script)
            fn_7100305088(script, "OnStartGrab", "s", target->name.Text());
        if (target_script)
            fn_7100305088(target_script, "OnGrabbedBy", "");
    }
}
