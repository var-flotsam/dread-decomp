// CChozoCommanderUltimateGrabAttack unit (658): begins the grab. Works out where the grab happens, picks the action
// both actors are sent, turns (and, when asked, moves) the commander there, puts the player in place and hands the
// grab to the player's grab component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkNode_710023307c;
struct UnkXformRecord_710023307c;
void fn_710023307c(UnkNode_710023307c* self, const UnkXformRecord_710023307c* src, bool notify);
void fn_7101156fe8(void* obj);
u32 fn_7100443144(char* p0, char* p1);
u32 fn_710044315c(char* p0, char* p1);

extern const u64 g_unk_7101a362a8;
// The actions of the grab: from above the ground, then on it with the commander's +0x15d71 set and clear.
extern CStrId g_unk_71726c8818 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726c8820[2] __attribute__((visibility("hidden")));

// Where the grab happens, as fn_710043f9cc fills it.
struct UnkGrabPoints_l43f048 {
    bool valid = false;
    bool snap = false;  // the commander moves there at once
    Vector3 origin = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 start = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 ground = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 base = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 target_hold = Vector3(0.0f, 0.0f, 0.0f);  // 0x34
    Vector3 back = Vector3(0.0f, 0.0f, 0.0f);         // 0x40
    Vector3 owner_hold = Vector3(0.0f, 0.0f, 0.0f);   // 0x4c
    Vector3 forward = Vector3(0.0f, 0.0f, 0.0f);      // 0x58
    Vector3 up = Vector3(0.0f, 1.0f, 0.0f);           // 0x64
    Vector3 field_0x70 = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 field_0x7c = Vector3(0.0f, 0.0f, 0.0f);
};
static_assert(sizeof(UnkGrabPoints_l43f048) == 0x88, "layout");

struct UnkUltimateGrab_l43f048;
void fn_710043f9cc(UnkUltimateGrab_l43f048* self, UnkGrabPoints_l43f048* out, UnkNoArg, f32 distance, UnkNoArg, bool);

// Which of being on the ground and off it a grab wants.
struct UnkGroundSet_l43f048 {
    u32 bits;
    UnkGroundSet_l43f048(const UnkGroundSet_l43f048& other) : bits(other.bits) {}
};

struct UnkGrabLimits_l43f048 {
    Vector3 min;
    Vector3 max;
    f32 other_max_drop;
    f32 owner_max_drop;
    UnkGroundSet_l43f048 other_ground;
    UnkGroundSet_l43f048 owner_ground;
};

// A grab (game/GrabDescription.h).
struct UnkGrabDescription_l43f048 {
    s32 kind;
    CStrId other_class;
    CStrId action;
    CStrId other_action;
    bool send_actions;  // 0x20
    u32 field_0x24;
    bool field_0x28;
    bool disabled;
    bool field_0x2a;
    bool field_0x2b;
    bool field_0x2c;
    s32 sync_mode;  // 0x30
    UnkGrabLimits_l43f048 limits;
    UnkGrabLimits_l43f048 start_limits;

    UnkGrabDescription_l43f048(const UnkGrabDescription_l43f048& other) = default;
    ~UnkGrabDescription_l43f048();  // fn_7100431cec
};
static_assert(sizeof(UnkGrabDescription_l43f048) == 0x88, "layout");

struct UnkGrabCharClass_l43f048 {
    u8 pad_0x0[0x68];
    UnkGrabDescription_l43f048* grab;  // 0x68: the first of the grabs
};

struct UnkGrabComponent_l43f048 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

// A callback registered with an animation, which it refers to weakly.
struct UnkGrabAnimationLink_l43f048 {
    u8 pad_0x0[0x8];
    void* object;                   // 0x8
    u32 (*function)(char*, char*);  // 0x10
    UnkWeakRef ref;                 // 0x18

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

// What the actor's +0x1f8 component is asked for and given back.
struct UnkGrabTracker_l43f048 {
    void** vtable;

    void* vf_0x2a8() { return reinterpret_cast<void* (*)(UnkGrabTracker_l43f048*)>(vtable[0x2a8 / 8])(this); }
    void vf_0x2b0(void* entry) {
        reinterpret_cast<void (*)(UnkGrabTracker_l43f048*, void*)>(vtable[0x2b0 / 8])(this, entry);
    }
};

struct UnkGrabPlayerPart_l43f048 {
    void** vtable;

    void vf_0x180() { reinterpret_cast<void (*)(UnkGrabPlayerPart_l43f048*)>(vtable[0x180 / 8])(this); }
};

// The commander's AI.
struct UnkGrabAI_l43f048 {
    u8 pad_0x0[0x15d20];
    f32 ground_y;  // 0x15d20
    u8 pad_0x15d24[0x15d71 - 0x15d24];
    bool field_0x15d71;
};

struct UnkGrabActor_l43f048 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    ReflectedObject* movement;        // 0x1f0
    UnkGrabTracker_l43f048* tracker;  // 0x1f8
    u8 pad_0x200[0x210 - 0x200];
    void* field_0x210;
    UnkEffectSink* effects;    // 0x218
    UnkWeakTarget* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x260 - 0x248];
    UnkGrabComponent_l43f048* grab;  // 0x260
    u8 pad_0x268[0x280 - 0x268];
    void* field_0x280;
    u8 pad_0x288[0x2e0 - 0x288];
    UnkGrabPlayerPart_l43f048* field_0x2e0;
    u8 pad_0x2e8[0x3b0 - 0x2e8];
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
        reinterpret_cast<void (*)(UnkGrabActor_l43f048*, Transform*, const u32*)>(vtable[0x118 / 8])(this, &xform,
                                                                                                     &changed);
        field_0x3c0 = true;
    }

    void vf_0xd0(const Vector3& position, bool flag) {
        reinterpret_cast<void (*)(UnkGrabActor_l43f048*, const Vector3*, bool)>(vtable[0xd0 / 8])(this, &position,
                                                                                                  flag);
    }
    void vf_0xd8(const Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkGrabActor_l43f048*, const Vector3*, bool)>(vtable[0xd8 / 8])(this, &angle, flag);
    }
};
static_assert(__builtin_offsetof(UnkGrabActor_l43f048, field_0x2e0) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkGrabActor_l43f048, field_0x3c0) == 0x3c0, "layout");

struct UnkUltimateGrab_l43f048 {
    u8 pad_0x0[0x8];
    UnkGrabActor_l43f048* owner;  // 0x8
    u8 pad_0x10[0x48 - 0x10];
    UnkGrabAnimationLink_l43f048 owner_link;   // 0x48
    UnkGrabAnimationLink_l43f048 player_link;  // 0x68
    u8 pad_0x88[0x690 - 0x88];
    UnkGrabPoints_l43f048 points;  // 0x690

    UnkGrabPoints_l43f048 PlaceGrab(f32 distance) {
        UnkGrabPoints_l43f048 result;
        result.origin = owner->xform.GetTranslation();
        fn_710043f9cc(this, &result, UnkNoArg(), distance, UnkNoArg(), false);
        return result;
    }
};
static_assert(__builtin_offsetof(UnkUltimateGrab_l43f048, points) == 0x690, "layout");

// Whether the object is of the class `Type` answers.
template <const CClass* (*Type)()>
static inline bool Is_l43f048(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), Type());
}

// The transform of a matrix alone: the angles and the scale are derived on first use.
static inline Transform TransformOf_l43f048(const Matrix44& matrix) {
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

template <u32 N>
static inline void Clear_l43f048(u8 (&bytes)[N]) {
    for (u8& byte : bytes)
        byte = 0;
}

// fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
static inline Vector3 AngleOf_l43f048(const Vector3& direction) {
    return reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(direction);
}

void fn_710043f048(UnkUltimateGrab_l43f048* self, u32, f32 distance, bool snap) {
    ReflectedObject* object = self->owner->grab->char_class;
    UnkGrabCharClass_l43f048* char_class =
        reinterpret_cast<UnkGrabCharClass_l43f048*>(Is_l43f048<fn_7100790104>(object) ? object : nullptr);
    if (!char_class->grab)
        return;

    UnkGrabDescription_l43f048 grab = *char_class->grab;
    grab.sync_mode = 1;
    grab.field_0x24 = 0;
    grab.field_0x2c = false;

    self->points = self->PlaceGrab(distance);
    if (snap)
        self->points.snap = true;
    if (!self->points.valid)
        return;

    UnkGrabActor_l43f048* held = reinterpret_cast<UnkGrabActor_l43f048*>(fn_7100dec788(g_unk_7101d47310));
    if (held && held->field_0x210 && held->field_0x2e0)
        held->field_0x2e0->vf_0x180();
    fn_7100df31b8(g_unk_7101d47310, true, true, 1, CStrId::Empty(), true);
    if (UnkGrabTracker_l43f048* tracker = self->owner->tracker) {
        if (void* entry = tracker->vf_0x2a8())
            self->owner->tracker->vf_0x2b0(entry);
    }

    ReflectedObject* component = self->owner->ai;
    if (component && !Is_l43f048<fn_710044e708>(component))
        component = nullptr;
    const UnkGrabAI_l43f048* ai = reinterpret_cast<const UnkGrabAI_l43f048*>(component);
    const f32& ground_y = ai->ground_y;
    grab.action = ai->field_0x15d71 ? g_unk_71726c8820[0] : g_unk_71726c8820[1];
    if (self->owner->xform.m[1][3] > ground_y + 250.0f)
        grab.action = g_unk_71726c8818;
    grab.other_action = grab.action;
    grab.send_actions = true;

    Matrix44 frame;
    {
        const Vector3& up = self->points.up;
        const Vector3& forward = self->points.forward;
        Vector3 side;
        side.x = up.y * forward.z - up.z * forward.y;
        side.y = up.z * forward.x - up.x * forward.z;
        side.z = up.x * forward.y - up.y * forward.x;
        fn_71000769f0(&frame, &side, &up, &forward, &self->points.owner_hold);
    }
    if (self->points.snap) {
        self->owner->SetTransform(TransformOf_l43f048(frame));
        if (UnkEffectSink* effects = self->owner->effects) {
            UnkEffectParams_b0117 params;
            params.field_0xc = 0;
            params.field_0x14 = 0;
            Clear_l43f048(params.field_0x18);
            Clear_l43f048(params.field_0x28);
            params.vtable = g_unk_7101a24db8 + 2;
            params.field_0x3d = 0;
            params.field_0x3f = 0;
            params.field_0x41 = 0;
            params.field_0x52 = 0;
            Clear_l43f048(params.field_0x44);
            params.field_0x38 = 1;
            fn_71010c7e6c(effects, &params, 0);
        }
    }
    self->owner->SetAngle(fn_7100076acc(reinterpret_cast<const Transform*>(&frame)));

    if (UnkWeakTarget* animation = self->owner->animation) {
        self->owner_link.object = self;
        self->owner_link.function = fn_7100443144;
        self->owner_link.Disconnect();
        self->owner_link.Connect(animation);
    }
    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_7101a362a8, false);

    ReflectedObject* movement = self->owner->movement;
    if (movement && !Is_l43f048<fn_71010c74e0>(movement))
        movement = nullptr;
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(movement), false);

    UnkGrabActor_l43f048* player = reinterpret_cast<UnkGrabActor_l43f048*>(fn_7100dec788(g_unk_7101d47310));
    player->vf_0xd0(self->points.target_hold, true);
    player->vf_0xd8(AngleOf_l43f048(self->points.back), true);
    if (UnkWeakTarget* animation = player->animation) {
        self->player_link.object = self;
        self->player_link.function = fn_710044315c;
        self->player_link.Disconnect();
        self->player_link.Connect(animation);
    }
    if (player->field_0x280)
        fn_7101156fe8(player->field_0x280);
    if (player->grab)
        fn_710113d940(player->grab, reinterpret_cast<UnkKraidGrab_b57a4*>(&grab), self->owner);
}
