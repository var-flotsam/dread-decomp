// CGrabComponent unit (tools/tu_map.py unit 2709): starts the grab of the actor the component holds in its
// params: takes the actor, stops both actors' movement, guns and effects, aligns the owner to the grab and
// tells both actors' scripts ("OnStartGrab", "OnGrabbedBy").
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStatics_710113f730.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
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
#include "game/GrabDescription.h"
#include "game/IsPositionOnScreen.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU341.h"
#include "game/UnkTU58.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkSamusMovement_b45a2;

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

struct UnkGrabActor_l13c304;
struct UnkGrabComponent_l13c304;

// A weak reference to an actor.
struct UnkGrabHandle_l13c304 : UnkRefObject {
    UnkGrabActor_l13c304* target;  // 0x10
};

// The actor's object at +0x240, told when a grab starts and ends.
struct UnkGrabListener_l13c304 {
    void** vtable;
    void vf_0x348() { reinterpret_cast<void (*)(UnkGrabListener_l13c304*)>(vtable[0x348 / 8])(this); }
};

// The actor's movement at +0x208.
struct UnkGrabMovement_l13c304 {
    void** vtable;
    u8 pad_0x8[0x22e4 - 0x8];
    u32 field_0x22e4;
    u8 pad_0x22e8[0x10];
    bool grabbed;  // 0x22f8

    void SetGrabbed(bool value) {
        if (grabbed != value) {
            grabbed = value;
            field_0x22e4 = 0;
            if (value)
                fn_71009e9acc(reinterpret_cast<UnkSamusMovement_b45a2*>(this));
        }
    }
};
static_assert(__builtin_offsetof(UnkGrabMovement_l13c304, grabbed) == 0x22f8, "layout");

// The actor's movement component at +0x1f0.
struct UnkGrabMover_l13c304 : ReflectedObject {
    void vf_0x288() { Slot<void (*)(UnkGrabMover_l13c304*)>(0x288)(this); }

    template <class Fn>
    Fn Slot(u32 offset) {
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[offset / 8]);
    }
};

// The actor's object at +0x1c0.
struct UnkGrabMelee_l13c304 {
    u8 pad_0x0[0x64];
    bool field_0x64;
    u8 pad_0x65[0x3];
    u32 field_0x68;
};

// The actor's object at +0x2f8.
struct UnkGrabLimiter_l13c304 {
    u8 pad_0x0[0x9c];
    f32 field_0x9c;
};

struct UnkGrabActor_l13c304 {
    void** vtable;
    u8 pad_0x8[0x28];
    CStrId name;      // 0x30
    Transform xform;  // 0x38
    u8 pad_0x94[0x1c0 - 0x94];
    UnkGrabMelee_l13c304* melee;  // 0x1c0
    u8 pad_0x1c8[0x18];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x8];
    UnkGrabMover_l13c304* mover;  // 0x1f0
    u8 pad_0x1f8[0x8];
    UnkPlayerMovementD_b0204* field_0x200;
    UnkGrabMovement_l13c304* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
    char* field_0x228;
    u8 pad_0x230[0x8];
    UnkStruct_710024fa0c* field_0x238;
    UnkGrabListener_l13c304* listener;  // 0x240
    u8 pad_0x248[0x18];
    UnkGrabComponent_l13c304* grab;  // 0x260
    u8 pad_0x268[0x18];
    char* effects;  // 0x280
    u8 pad_0x288[0x20];
    char* gun;           // 0x2a8
    char* field_0x2b0;
    UnkAudioComponent_acm* audio;  // 0x2b8
    u8 pad_0x2c0[0x38];
    UnkGrabLimiter_l13c304* limiter;  // 0x2f8
    u8 pad_0x300[0xb0];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};
static_assert(__builtin_offsetof(UnkGrabActor_l13c304, limiter) == 0x2f8, "layout");
static_assert(__builtin_offsetof(UnkGrabActor_l13c304, field_0x3c0) == 0x3c0, "layout");

// What the component is grabbing or grabbed by, and how.
struct UnkGrabState_l13c304 {
    s32 state;                       // 0x0
    UnkGrabHandle_l13c304* grabbed;  // 0x8
    GrabDescription info;            // 0x10
    u64 field_0x98;
    u32 field_0xa0;

    void Clear() {
        state = 0;
        ResetRef(&grabbed);
        field_0x98 = 0;
        field_0xa0 = 0;
    }
};

// The alignment of the owner to the grab.
struct UnkGrabAlign_l13c304 {
    u32 state;  // 0x0
    f32 time;
    base::math::Vector3 start;  // 0x8
    f32 duration;               // 0x14
};

struct UnkGrabBlend_l13c304 {
    base::math::Vector3 field_0x0;
    base::math::Vector3 field_0xc;
    f32 field_0x18;

    void Reset() {
        field_0x0 = base::math::Vector3(0.0f, 0.0f, 0.0f);
        field_0xc = base::math::Vector3(1.0f, 1.0f, 1.0f);
        field_0x18 = 0.0f;
    }
};

struct UnkGrabComponent_l13c304 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x18];
    UnkGrabActor_l13c304* owner;  // 0x30
    u8 pad_0x38[0x88];
    f32 field_0xc0;
    u8 pad_0xc4[0x4];
    UnkGrabHandle_l13c304* grabber;  // 0xc8
    UnkGrabHandle_l13c304* grabbed;  // 0xd0
    u8 pad_0xd8[0x8];
    bool target_set;                     // 0xe0
    UnkGrabState_l13c304 params;         // 0xe8
    UnkGrabAlign_l13c304 align;          // 0x190
    u32 field_0x1a8;
    UnkGrabBlend_l13c304 field_0x1ac;
    u8 pad_0x1c8[0x8];
    CStrId field_0x1d0;
    bool field_0x1d8;
};
static_assert(__builtin_offsetof(UnkGrabComponent_l13c304, align) == 0x190, "layout");
static_assert(__builtin_offsetof(UnkGrabComponent_l13c304, field_0x1d8) == 0x1d8, "layout");

struct __attribute__((packed, aligned(4))) UnkTrackBlend_l13c304 {
    u64 kind;
    f32 value;
};

struct UnkDesc16_l13c304 {
    u64 a, b;
};

// A movement transition (as in CSamusFloorSlideMovementState's leave): an id, two descriptors and a mask.
struct UnkMoveTransition_l13c304 {
    s64 id;
    UnkDesc16_l13c304 desc;
    UnkTrackBlend_l13c304 blend;
    u32 field_0x24;
    u32 mask;

    UnkMoveTransition_l13c304(UnkDesc16_l13c304 d, UnkTrackBlend_l13c304 b, u32 m)
        : id(-1), desc(d), blend(b), field_0x24(0), mask(m) {}
    UnkMoveTransition_l13c304()
        : UnkMoveTransition_l13c304(*reinterpret_cast<const UnkDesc16_l13c304*>(&g_action_blend_time_default),
                                    *reinterpret_cast<const UnkTrackBlend_l13c304*>(&g_anim_time_ref_start),
                                    base::global::timeline::AllLayers().bits) {}
};

typedef u64 UnkU64Align4_l13c304 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the vtable of the state it asks for.
struct UnkUseParams_l13c304 {
    void* vtable;
    UnkMoveTransition_l13c304 transition;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l13c304 field_0x3c;
    u32 field_0x44;

    explicit UnkUseParams_l13c304(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), transition() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkUseParams_l13c304) == 0x48, "layout");

static inline ReflectedObject* AsGrabCharClass(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100790104()) ? object : nullptr;
}

static inline UnkGrabMover_l13c304* AsCharacterMovement(UnkGrabMover_l13c304* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100975b3c()) ? object : nullptr;
}

static inline void Enable(void* component, bool on) {
    fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(component), on);
}

// Stops an actor's effects.
static inline void StopEffects(UnkGrabActor_l13c304* actor) {
    if (char* effects = actor->effects) {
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
    auto* self = reinterpret_cast<UnkGrabComponent_l13c304*>(component);
    self->params.state = 2;
    UnkGrabActor_l13c304* other = self->params.grabbed ? self->params.grabbed->target : nullptr;
    if (!other) {
        self->params.Clear();
        return;
    }
    if (self->target_set) {
        self->target_set = false;
        CGrabComponent_RequestAnimAndClearTarget(component);
    }
    UnkGrabComponent_l13c304* other_grab = other->grab;
    if (!other_grab || !AsGrabCharClass(other_grab->char_class)) {
        self->params.Clear();
        return;
    }

    self->field_0x1d8 = false;
    AssignRef(&self->grabbed, reinterpret_cast<UnkGrabHandle_l13c304*>(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(other))));
    fn_710113ca5c(reinterpret_cast<char*>(other_grab), reinterpret_cast<char*>(self->owner),
                  reinterpret_cast<char*>(&self->params.info));
    if (self->grabbed && self->grabbed->target) {
        self->field_0xc0 = fn_710021a074(reinterpret_cast<char*>(g_unk_7101d47300));
        fn_710021a088(g_unk_7101d47300, -1.0f);
    }

    Enable(self->owner->mover, false);
    if (other->mover)
        Enable(other->mover, false);
    if (UnkGrabMovement_l13c304* movement = self->owner->movement) {
        movement->SetGrabbed(true);
        if (!fn_71007cfd8c(reinterpret_cast<UnkSmartObjectActor*>(other))) {
            UnkUseParams_l13c304 params(reinterpret_cast<char*>(g_unk_7101a86c30) + 0x10);
            fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &params);
        }
    }
    if (!self->params.info.send_actions)
        fn_710113c060(component);

    StopEffects(other);
    StopEffects(self->owner);
    if (other->melee) {
        other->melee->field_0x68 = 0;
        other->melee->field_0x64 = false;
        fn_7101165844(reinterpret_cast<char*>(other->melee));
    }
    if (self->owner->melee) {
        self->owner->melee->field_0x68 = 0;
        self->owner->melee->field_0x64 = false;
        fn_7101165844(reinterpret_cast<char*>(self->owner->melee));
    }
    self->field_0x1d0 = CStrId::Empty();
    if (self->params.info.field_0x2b && !self->params.info.field_0x2c && self->owner->gun)
        fn_7100839b00(self->owner->gun, false);
    if (self->owner->limiter)
        self->owner->limiter->field_0x9c = -3.40282347e+38f;
    if (other->field_0x238)
        Enable(other->field_0x238, false);
    if (self->owner->field_0x238)
        Enable(self->owner->field_0x238, false);
    fn_710113bf5c(component, true);

    self->align.state = 0;
    self->align.time = 0.0f;
    self->align.start = self->owner->xform.GetTranslation();
    self->align.duration = reinterpret_cast<const f32&>(self->params.info.field_0x24);
    if (self->align.duration <= 0.0f) {
        if (UnkGrabMover_l13c304* mover = AsCharacterMovement(self->owner->mover)) {
            mover->vf_0x288();
            base::math::Matrix44 matrix;
            SetIdentity(&matrix);
            fn_710113cb74(component, reinterpret_cast<UnkTeleporterActor_b0233*>(other), &self->params.info,
                          reinterpret_cast<UnkMatrix4_b0233*>(&matrix));
            Transform xform;
            SetMatrix(&xform, matrix);
            base::math::Vector3 offset = Offset_l13c304(xform.GetTranslation(), self->owner->xform.GetTranslation());
            CGrabComponent_ProbeTargetColliderPosition(
                reinterpret_cast<CGrabComponent*>(self), &xform, reinterpret_cast<UnkGrabTarget_l13cf3c*>(self->owner),
                &self->owner->xform, &offset, &offset, fn_7100080e30(g_unk_7101d47328));
            UnkGrabActor_l13c304* owner = self->owner;
            fn_7100233f84(reinterpret_cast<UnkTeleporterObject_b0233*>(owner),
                          const_cast<UnkMatrix4_b0233*>(reinterpret_cast<const UnkMatrix4_b0233*>(&xform.GetMatrix())), true);
            owner->field_0x3c0 = true;
            owner->field_0x3b0 = true;
            self->align.state = 2;
        }
    }
    self->field_0x1ac.Reset();

    if (self->owner->listener)
        self->owner->listener->vf_0x348();
    if (other->listener)
        other->listener->vf_0x348();
    if (self->owner->field_0x2b0)
        fn_710034f2d8(self->owner->field_0x2b0);
    if (other->field_0x2b0)
        fn_710034f2d8(other->field_0x2b0);
    if (self->owner->audio)
        fn_710071e4ac(self->owner->audio);
    if (other->audio)
        fn_710071e4ac(other->audio);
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
        UnkGrabActor_l13c304* target = self->grabbed->target;
        UnkScriptCaller* script = self->owner->script;
        UnkScriptCaller* target_script = target->script;
        if (script)
            fn_7100305088(script, "OnStartGrab", "s", target->name.Text());
        if (target_script)
            fn_7100305088(target_script, "OnGrabbedBy", "");
    }
}
