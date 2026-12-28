// CEmmyGrabSamusAttack's unit (tools/tu_map.py unit 800): places the grab. Works out where the grab stands, turns
// (and, when asked, moves) the E.M.M.I. there, plays the grab's effects and its animation on both actors, hands the
// grab to the player's grab component and tells the registry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CCameraComponent.h"
#include "game/CCharClassBaseTriggerComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CEmmyGrabSamusAttack.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrId_71005077f8.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkTU811.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkChargeComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkNode_710023307c;
struct UnkXformRecord_710023307c;

void fn_710023307c(UnkNode_710023307c* self, const UnkXformRecord_710023307c* src, bool notify);
u32 fn_7100510fc0(char* p0, char* p1);
void fn_7101156fe8(void* obj);

extern base::global::CStrId g_unk_71726de5c0 __attribute__((visibility("hidden")));
extern CRntString g_unk_71726de700 __attribute__((visibility("hidden")));

// Where the grab stands: what fn_710050747c returns, as this function reads it.
struct UnkGrabPlace_l5068c8 {
    bool active;
    bool snap;    // the E.M.M.I. moves there at once
    bool camera;  // the camera comes near
    bool field_0x3;
    Vector3 field_0x4[6];
    Vector3 position;  // 0x4c
    Vector3 right;     // 0x58
    Vector3 up;        // 0x64
    Vector3 field_0x70[2];
    u64 field_0x88;
};
static_assert(sizeof(UnkGrabPlace_l5068c8) == 0x90, "layout");

// A callback registered with an animation, which it refers to weakly.
struct UnkGrabAnimationLink_l5068c8 {
    u8 pad_0x0[0x8];
    void* object;    // 0x8
    void* function;  // 0x10
    UnkWeakRef ref;  // 0x18

    void Disconnect() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }

    void Connect(UnkWeakTarget* target) {
        fn_7100316018(target, &ref);
        fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
    }
};

struct UnkGrabStage_l5068c8 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

// The grab the E.M.M.I.'s character class describes, and the one inside it for the third stage.
struct UnkGrabDescription_l5068c8 {
    u8 pad_0x0[0x88];
    UnkGrabDescription_l5068c8* third;  // 0x88
};

struct UnkGrabCharClass_l5068c8 {
    u8 pad_0x0[0x68];
    UnkGrabDescription_l5068c8* grab;  // 0x68
};

struct UnkGrabComponent_l5068c8 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

// What the actor's +0x1f8 component is asked for and given back.
struct UnkGrabTracker_l5068c8 {
    void** vtable;

    void* vf_0x2a8() { return reinterpret_cast<void* (*)(UnkGrabTracker_l5068c8*)>(vtable[0x2a8 / 8])(this); }
    void vf_0x2b0(void* entry) {
        reinterpret_cast<void (*)(UnkGrabTracker_l5068c8*, void*)>(vtable[0x2b0 / 8])(this, entry);
    }
};

struct UnkGrabOwner_l5068c8 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    ReflectedObject* movement;        // 0x1f0
    UnkGrabTracker_l5068c8* tracker;  // 0x1f8
    u8 pad_0x200[0x218 - 0x200];
    UnkEffectSink* effects;     // 0x218
    UnkActorTarget* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x260 - 0x248];
    UnkGrabComponent_l5068c8* grab;  // 0x260
    u8 pad_0x268[0x3b0 - 0x268];
    bool moved;  // 0x3b0
    u8 pad_0x3b1[0x3c0 - 0x3b1];
    bool field_0x3c0;

    void SetTransform(const Transform& to) {
        fn_710023307c(reinterpret_cast<UnkNode_710023307c*>(this),
                      reinterpret_cast<const UnkXformRecord_710023307c*>(&to), true);
        field_0x3c0 = true;
        moved = true;
    }

    void SetAngle(const Vector3& angle) {
        xform.SetAngle(angle);
        u32 changed = 2;
        reinterpret_cast<void (*)(UnkGrabOwner_l5068c8*, Transform*, const u32*)>(vtable[0x118 / 8])(this, &xform,
                                                                                                     &changed);
        field_0x3c0 = true;
    }
};
static_assert(__builtin_offsetof(UnkGrabOwner_l5068c8, field_0x3c0) == 0x3c0, "layout");

struct UnkGrabAttack_l5068c8 {
    u8 pad_0x0[0x8];
    UnkGrabOwner_l5068c8* owner;  // 0x8
    u8 pad_0x10[0x28];
    UnkGrabStage_l5068c8* stage;  // 0x38
    u8 pad_0x40[0xe0 - 0x40];
    UnkGrabAnimationLink_l5068c8 link;  // 0xe0
    u8 pad_0x100[0x6b0 - 0x100];
    bool field_0x6b0;
    u8 pad_0x6b1[0x700 - 0x6b1];
    UnkGrabPlace_l5068c8 place;  // 0x700
    u8 pad_0x790[0x7b0 - 0x790];
    bool always_glitch;  // 0x7b0
};
static_assert(__builtin_offsetof(UnkGrabAttack_l5068c8, always_glitch) == 0x7b0, "layout");

// The grab tunables (g_tunable_emmy_ai_component) as far as read here.
struct UnkGrabTunable_l5068c8 {
    u8 pad_0x0[0x5c];
    f32 glitch_chance;  // 0x5c
};

struct UnkGrabPoolHandle_l5068c8 {
    u8 pad_0x0[0x10];
    ReflectedObject* target;  // 0x10
};

struct UnkGrabPoolList_l5068c8 {
    UnkGrabPoolHandle_l5068c8** items;
    u32 count;

    UnkGrabPoolHandle_l5068c8** begin() { return items; }
    UnkGrabPoolHandle_l5068c8** end() { return items + count; }
};

struct UnkGrabEmmyAI_l5068c8 {
    u8 pad_0x0[0x29ef0];
    s32 field_0x29ef0;
};

static inline f32 Random01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

static inline f32 RandomRange(f32 lo, f32 hi) { return Random01() * (hi - lo) + lo; }

// Whether the object is of the class `Type` answers.
template <const CClass* (*Type)()>
static inline bool Is_l5068c8(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), Type());
}

// The transform of a matrix alone: the angles and the scale are derived on first use.
static inline Transform TransformOf_l5068c8(const Matrix44& matrix) {
    Transform transform;
    base::math::CopyMatrix(reinterpret_cast<Matrix44*>(transform.m), matrix);
    transform.angle.x = 0.0f;
    transform.angle.y = 0.0f;
    transform.angle.z = 0.0f;
    transform.scale.x = 0.0f;
    transform.scale.y = 0.0f;
    transform.scale.z = 0.0f;
    transform.flags = 8;
    return transform;
}

static inline f32 GlitchChance_l5068c8() {
    return reinterpret_cast<const UnkGrabTunable_l5068c8*>(&g_tunable_emmy_ai_component)->glitch_chance;
}

// Whether the point is inside one of the scenario's liquid pools.
static inline bool IsInLiquid_l5068c8(const CVector2D& point) {
    for (UnkGrabPoolHandle_l5068c8* handle : *reinterpret_cast<UnkGrabPoolList_l5068c8*>(fn_71009088a0())) {
        if (!handle)
            continue;
        ReflectedObject* pool = handle->target;
        if (!pool || !Is_l5068c8<fn_71008fe62c>(pool))
            continue;
        if (fn_7100a47e00(reinterpret_cast<UnkMagmaArea_b50*>(pool), &point))
            return true;
    }
    return false;
}

// Turns the effect on for the E.M.M.I. and its target.
static inline void ShowOnBoth_l5068c8(UnkGrabAttack_l5068c8* self, u32 effect) {
    fn_710117662c(self->owner->animation, effect, 1000, false, false, -1.0f);
    UnkActor* target = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    fn_710117662c(static_cast<UnkActorTarget*>(target->field_0x220), effect, 1000, false, false, -1.0f);
}

// CLEANUP(steering): fixed-store: three runs of the effect parameters' members are zeroed in one block each
void fn_71005068c8(UnkEmmyGrabAttack_A3_b67* attack, f32 a, f32 b, f32 c, bool d, bool snap) {
    UnkGrabAttack_l5068c8* self = reinterpret_cast<UnkGrabAttack_l5068c8*>(attack);
    self->field_0x6b0 = false;
    ReflectedObject* object = self->owner->grab->char_class;
    UnkGrabCharClass_l5068c8* char_class =
        reinterpret_cast<UnkGrabCharClass_l5068c8*>(Is_l5068c8<fn_7100790104>(object) ? object : nullptr);
    UnkGrabDescription_l5068c8* grab = char_class->grab;
    if (self->stage && self->stage->id == 3)
        grab = grab->third;

    self->place = reinterpret_cast<const UnkGrabPlace_l5068c8&>(static_cast<const UnkGrabSpot&>(
        fn_710050747c(reinterpret_cast<UnkGrabOwner_l50747c*>(attack), a, b, c, d)));
    if (snap)
        self->place.snap = true;
    if (self->place.active) {
        fn_7100df31b8(g_unk_7101d47310, true, true, 1, CStrId::Empty(), true);
        if (self->place.camera) {
            if (CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310))
                fn_71010e4a78(camera, &g_unk_71726de5c0, 50.0f);
        } else if (UnkGrabTracker_l5068c8* tracker = self->owner->tracker) {
            if (void* entry = tracker->vf_0x2a8())
                self->owner->tracker->vf_0x2b0(entry);
        }

        Matrix44 frame;
        {
            const Vector3& up = self->place.up;
            const Vector3& right = self->place.right;
            Vector3 forward;
            forward.x = up.y * right.z - up.z * right.y;
            forward.y = up.z * right.x - up.x * right.z;
            forward.z = up.x * right.y - up.y * right.x;
            fn_71000769f0(&frame, &forward, &up, &right, &self->place.position);
        }
        if (self->place.snap) {
            self->owner->SetTransform(TransformOf_l5068c8(frame));
            if (UnkEffectSink* effects = self->owner->effects) {
                UnkEffectParams_b0117 params;
                params.field_0xc = 0;
                params.field_0x14 = 0;
                __builtin_memset(params.field_0x18, 0, 13);
                __builtin_memset(params.field_0x28, 0, 13);
                params.vtable = g_unk_7101a24db8 + 2;
                params.field_0x3d = 0;
                params.field_0x3f = 0;
                params.field_0x41 = 0;
                params.field_0x52 = 0;
                __builtin_memset(params.field_0x44, 0, 13);
                params.field_0x38 = 1;
                fn_71010c7e6c(effects, &params, 0);
            }
        }
        self->owner->SetAngle(fn_7100076acc(reinterpret_cast<const Transform*>(&frame)));

        CVector2D point;
        {
            Vector3 position;
            position = self->owner->xform.GetTranslation();
            fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
        }
        if (IsInLiquid_l5068c8(point)) {
            ShowOnBoth_l5068c8(self, 15);
        } else if (GlitchChance_l5068c8() != 0.0f &&
                   (self->always_glitch ||
                    (self->owner->ai && Is_l5068c8<fn_71004fa488>(self->owner->ai)) ||
                    RandomRange(0.0f, 1.0f) <= GlitchChance_l5068c8())) {
            ShowOnBoth_l5068c8(self, 14);
        }

        ReflectedObject* ai = self->owner->ai;
        if (ai && !Is_l5068c8<fn_710053b934>(ai))
            ai = nullptr;
        UnkGrabEmmyAI_l5068c8* emmy = reinterpret_cast<UnkGrabEmmyAI_l5068c8*>(ai);
        fn_7100540dd0(reinterpret_cast<char*>(emmy));

        UnkActorTarget* animation = self->owner->animation;
        u32 kind = self->stage ? self->stage->id : 14;
        UnkStrId_71005077f8 built =
            CEmmyGrabSamusAttack_BuildAnimationIdForKind(reinterpret_cast<UnkStruct_71005077f8*>(self), kind);
        CStrId& id = *reinterpret_cast<CStrId*>(&built);
        UnkSendAction(animation, id.data->Key(), 0xf4061ff25a2163d6, 10, base::global::timeline::AllLayers().bits);
        if (emmy && emmy->field_0x29ef0 == 0) {
            u64 action;
            {
                ++id.data->reads;
                CRntString name = CRntString_Concat(&id.data->string, &g_unk_71726de700);
                fn_7100066630(&action, &name);
            }
            UnkSendAction(animation, action, 0x7c5476647f60cdaa, 0, base::global::timeline::AllLayers().bits);
        } else {
            UnkSendAction(animation, id.data->Key(), 0x7c5476647f60cdaa, 0, base::global::timeline::AllLayers().bits);
        }

        ReflectedObject* movement = self->owner->movement;
        if (movement && !Is_l5068c8<fn_710057134c>(movement))
            movement = nullptr;
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(movement), false);

        UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
        void* player_animation = player->field_0x220;
        if (player_animation)
            UnkSendAction(player_animation, id.data->Key(), 0xf4061ff25a2163d6, 10,
                          base::global::timeline::AllLayers().bits);
        if (player->field_0x280)
            fn_7101156fe8(player->field_0x280);
        if (player->field_0x260) {
            fn_710113d940(player->field_0x260, reinterpret_cast<UnkKraidGrab_b57a4*>(grab), self->owner);
            self->link.object = self;
            self->link.function = reinterpret_cast<void*>(fn_7100510fc0);
            self->link.Disconnect();
            if (player_animation)
                self->link.Connect(static_cast<UnkWeakTarget*>(player_animation));
        }
        id.~CStrId();
    }
    fn_7100daeb50(g_unk_71726af0a8, 0, reinterpret_cast<const UnkGrabVec_b58a3*>(&self->place.position),
                  reinterpret_cast<const UnkGrabVec_b58a3*>(&self->place.right));
    self->always_glitch = false;
}
