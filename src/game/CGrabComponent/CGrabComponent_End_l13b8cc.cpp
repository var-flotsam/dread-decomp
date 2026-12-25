// CGrabComponent unit (tools/tu_map.py unit 2709): ends the grab the component is in (its grabber's, when it is
// the grabbed one): clears both components, gives both actors their movement back where they stand and tells
// both actors' scripts ("OnEndGrab", "OnEndGrabbedBy").
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_5821e4/UnkStatics_710113f730.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CElectricReactionComponent.h"
#include "game/CGrabComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/GrabDescription.h"
#include "game/IsPositionOnScreen.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkSamusMovement_b45a2;

struct UnkAudioComponent_acm;

struct UnkGrabActor_l13b8cc;
struct UnkGrabComponent_l13b8cc;

// A weak reference to an actor.
struct UnkGrabHandle_l13b8cc : UnkRefObject {
    UnkGrabActor_l13b8cc* target;  // 0x10
};

// The actor's object at +0x240, told when a grab starts and ends.
struct UnkGrabListener_l13b8cc {
    void** vtable;
    void vf_0x360() { reinterpret_cast<void (*)(UnkGrabListener_l13b8cc*)>(vtable[0x360 / 8])(this); }
};

// The actor's movement at +0x208.
struct UnkGrabMovement_l13b8cc {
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
    void vf_0x190(const base::math::Vector3* position) {
        reinterpret_cast<void (*)(UnkGrabMovement_l13b8cc*, const base::math::Vector3*)>(vtable[0x190 / 8])(this, position);
    }
    void vf_0x1b0(const base::math::Vector3* position) {
        reinterpret_cast<void (*)(UnkGrabMovement_l13b8cc*, const base::math::Vector3*)>(vtable[0x1b0 / 8])(this, position);
    }
};
static_assert(__builtin_offsetof(UnkGrabMovement_l13b8cc, grabbed) == 0x22f8, "layout");

// The actor's movement component at +0x1f0.
struct UnkGrabMover_l13b8cc : ReflectedObject {
    void vf_0x1e8(bool on) { Slot<void (*)(UnkGrabMover_l13b8cc*, bool)>(0x1e8)(this, on); }
    void vf_0x208(const base::math::Vector3* direction) {
        Slot<void (*)(UnkGrabMover_l13b8cc*, const base::math::Vector3*)>(0x208)(this, direction);
    }

    template <class Fn>
    Fn Slot(u32 offset) {
        return reinterpret_cast<Fn>((*reinterpret_cast<void***>(this))[offset / 8]);
    }
};

// The actor's object at +0x1c0.
struct UnkGrabMelee_l13b8cc {
    u8 pad_0x0[0x64];
    bool field_0x64;
    u8 pad_0x65[0x3];
    u32 field_0x68;
};

// The actor's object at +0x2f8.
struct UnkGrabLimiter_l13b8cc {
    u8 pad_0x0[0x9c];
    f32 field_0x9c;
};

struct UnkGrabActor_l13b8cc {
    void** vtable;
    u8 pad_0x8[0x28];
    CStrId name;      // 0x30
    Transform xform;  // 0x38
    u8 pad_0x94[0x1c0 - 0x94];
    UnkGrabMelee_l13b8cc* melee;  // 0x1c0
    u8 pad_0x1c8[0x18];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x8];
    UnkGrabMover_l13b8cc* mover;  // 0x1f0
    u8 pad_0x1f8[0x8];
    void* field_0x200;
    UnkGrabMovement_l13b8cc* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
    char* field_0x228;
    u8 pad_0x230[0x8];
    UnkStruct_710024fa0c* field_0x238;
    UnkGrabListener_l13b8cc* listener;  // 0x240
    u8 pad_0x248[0x18];
    UnkGrabComponent_l13b8cc* grab;  // 0x260
    u8 pad_0x268[0x18];
    char* effects;  // 0x280
    u8 pad_0x288[0x20];
    char* gun;           // 0x2a8
    char* field_0x2b0;
    UnkAudioComponent_acm* audio;  // 0x2b8
    u8 pad_0x2c0[0x38];
    UnkGrabLimiter_l13b8cc* limiter;  // 0x2f8
    u8 pad_0x300[0xb0];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;

    void vf_0xd0(const base::math::Vector3* position, bool now) {
        reinterpret_cast<void (*)(UnkGrabActor_l13b8cc*, const base::math::Vector3*, bool)>(vtable[0xd0 / 8])(this, position, now);
    }
    void vf_0xd8(const base::math::Vector3* angle, bool now) {
        reinterpret_cast<void (*)(UnkGrabActor_l13b8cc*, const base::math::Vector3*, bool)>(vtable[0xd8 / 8])(this, angle, now);
    }
};
static_assert(__builtin_offsetof(UnkGrabActor_l13b8cc, limiter) == 0x2f8, "layout");
static_assert(__builtin_offsetof(UnkGrabActor_l13b8cc, field_0x3c0) == 0x3c0, "layout");

// What the component is grabbing or grabbed by, and how.
struct UnkGrabState_l13b8cc {
    s32 state;                       // 0x0
    UnkGrabHandle_l13b8cc* grabbed;  // 0x8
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
struct UnkGrabAlign_l13b8cc {
    u32 state;  // 0x0
    f32 time;
    base::math::Vector3 start;  // 0x8
    f32 duration;               // 0x14
};

struct UnkGrabBlend_l13b8cc {
    base::math::Vector3 field_0x0;
    base::math::Vector3 field_0xc;
    f32 field_0x18;

};

struct UnkGrabComponent_l13b8cc {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x18];
    UnkGrabActor_l13b8cc* owner;  // 0x30
    u8 pad_0x38[0x88];
    f32 field_0xc0;
    u8 pad_0xc4[0x4];
    UnkGrabHandle_l13b8cc* grabber;  // 0xc8
    UnkGrabHandle_l13b8cc* grabbed;  // 0xd0
    u8 pad_0xd8[0x8];
    bool target_set;                     // 0xe0
    UnkGrabState_l13b8cc params;         // 0xe8
    UnkGrabAlign_l13b8cc align;          // 0x190
    u32 field_0x1a8;
    UnkGrabBlend_l13b8cc field_0x1ac;
    u8 pad_0x1c8[0x8];
    CStrId field_0x1d0;
    bool field_0x1d8;
};
static_assert(__builtin_offsetof(UnkGrabComponent_l13b8cc, align) == 0x190, "layout");
static_assert(__builtin_offsetof(UnkGrabComponent_l13b8cc, field_0x1d8) == 0x1d8, "layout");

struct __attribute__((packed, aligned(4))) UnkTrackBlend_l13b8cc {
    u64 kind;
    f32 value;
};

struct UnkDesc16_l13b8cc {
    u64 a, b;
};

// A movement transition (as in CSamusFloorSlideMovementState's leave): an id, two descriptors and a mask.
struct UnkMoveTransition_l13b8cc {
    s64 id;
    UnkDesc16_l13b8cc desc;
    UnkTrackBlend_l13b8cc blend;
    u32 field_0x24;
    u32 mask;

    UnkMoveTransition_l13b8cc(UnkDesc16_l13b8cc d, UnkTrackBlend_l13b8cc b, u32 m)
        : id(-1), desc(d), blend(b), field_0x24(0), mask(m) {}
    UnkMoveTransition_l13b8cc()
        : UnkMoveTransition_l13b8cc(*reinterpret_cast<const UnkDesc16_l13b8cc*>(&g_action_blend_time_default),
                                    *reinterpret_cast<const UnkTrackBlend_l13b8cc*>(&g_anim_time_ref_start),
                                    base::global::timeline::AllLayers().bits) {}
};

typedef u64 UnkU64Align4_l13b8cc __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8) with the vtable of the state it asks for.
struct UnkUseParams_l13b8cc {
    void* vtable;
    UnkMoveTransition_l13b8cc transition;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l13b8cc field_0x3c;
    u32 field_0x44;

    explicit UnkUseParams_l13b8cc(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), transition() {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkUseParams_l13b8cc) == 0x48, "layout");

static inline void Enable(void* component, bool on) {
    fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(component), on);
}

// The direction the angles point an actor's z axis in.
static inline base::math::Vector3 Direction(const base::math::Vector3& angle) {
    base::math::Matrix44 rotation = fn_7100078fc8(angle);
    return base::math::Vector3(rotation.m[2], rotation.m[6], rotation.m[10]);
}

void fn_710113b8cc(UnkGrabComponent_ovb0057* component) {
    auto* self = reinterpret_cast<UnkGrabComponent_l13b8cc*>(component);
    bool face_forward = self->params.info.field_0x2a;
    self->field_0x1d8 = false;
    self->params.Clear();
    if (self->grabber && self->grabber->target) {
        fn_710113b8cc(reinterpret_cast<UnkGrabComponent_ovb0057*>(self->grabber->target->grab));
        return;
    }

    self->field_0x1a8 = 0;
    UnkGrabActor_l13b8cc* grabbed = self->grabbed ? self->grabbed->target : nullptr;
    UnkSmartObjectActor* other = nullptr;  // the same actor
    if (self->grabbed && self->grabbed->target) {
        fn_710021a088(g_unk_7101d47300, self->field_0xc0);
        UnkGrabComponent_l13b8cc* other_grab = grabbed->grab;
        ResetRef(&other_grab->grabber);
        other_grab->params.Clear();
        ResetRef(&self->grabbed);
        other_grab->field_0x1a8 = 0;
        if (grabbed->animation)
            fn_710117ab64(grabbed->animation, false, &g_unk_7172a090e8.field_0x20);
        if (UnkGrabMover_l13b8cc* mover = grabbed->mover) {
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

    if (self->owner->animation)
        fn_710117ab64(self->owner->animation, false, &g_unk_7172a090e8.field_0x20);
    if (UnkGrabMover_l13b8cc* mover = self->owner->mover) {
        Enable(mover, true);
        base::math::Vector3 angle = self->owner->xform.GetAngle();
        mover->vf_0x1e8(false);
        self->owner->vf_0xd8(&angle, true);
        if (face_forward) {
            base::math::Vector3 direction = Direction(self->owner->xform.GetAngle());
            mover->vf_0x208(&direction);
        }
    }
    if (UnkGrabMovement_l13b8cc* movement = self->owner->movement) {
        base::math::Vector3 position = self->owner->xform.GetTranslation();
        movement->vf_0x1b0(&position);
        movement->vf_0x190(&position);
        self->owner->vf_0xd0(&position, true);
        movement->SetGrabbed(false);
        UnkUseParams_l13b8cc params(reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
        if (!fn_71007cfd8c(other)) {
            UnkAnimationComponent* animation = self->owner->animation;
            if (animation && !fn_710117b348(animation, fn_7100c1ee78()))
                params.transition.id = GameManagerIdTable().field_0x1d78.data->Key();
            fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &params);
        }
    }
    if (self->owner->field_0x238)
        Enable(self->owner->field_0x238, true);
    fn_710113bf5c(component, false);

    if (self->owner->listener)
        self->owner->listener->vf_0x360();
    auto* other_actor = reinterpret_cast<UnkGrabActor_l13b8cc*>(other);
    if (other_actor->listener)
        other_actor->listener->vf_0x360();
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
