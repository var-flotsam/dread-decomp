// CTakumakuDashAttack's unit (tools/tu_map.py, unit 1075): the attack's start: after the base step, keeps
// the owner's Takumaku AI component (+0x30), resets the state, timers and flags, listens to the owner's
// animation (+0x220) through the link at +0x40, then faces the owner's navigation (+0x298) and movement
// (+0x218) along one of two constant directions (mirrored when the dash animation is a turn track).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationLink.h"
#include "game/UnkAttack.h"
#include "game/UnkTakumakuDir_b58.h"
#include "game/UnkTimeline.h"
#include "game/UnkVec3fOps.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/nn/time.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

// The facing request of kind 5 handed to the navigation (fn_71006f4b0c).
struct UnkTakumakuFacing_l6cea10 {
    void** vtable;
    Vector3 dir;  // 0x8
    bool has_dir;  // 0x14
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20[2];
    bool field_0x30;
    u8 pad_0x31[3];
    u32 kind;  // 0x34
    bool field_0x38;
    bool field_0x39;
    u8 pad_0x3a;
    bool field_0x3b;
    u8 pad_0x3c;
    bool field_0x3d;

    explicit UnkTakumakuFacing_l6cea10(const Vector3& d) {
        field_0x1c = false;
        field_0x20[0] = 0;
        field_0x20[1] = 0;
        field_0x30 = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
        dir = d;
        has_dir = true;
        field_0x38 = true;
        field_0x39 = true;
    }
};

// The facing request handed to the movement (fn_71010c7e6c).
struct UnkTakumakuTurn_l6cea10 {
    void** vtable;
    u32 field_0x8;
    bool has_0x8;  // 0xc
    u8 pad_0xd[3];
    f32 field_0x10;
    bool has_0x10;  // 0x14
    u8 pad_0x15[3];
    Vector3 dir;  // 0x18
    bool has_dir;  // 0x24
    u8 pad_0x25[3];
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u8 pad_0x35[3];
    u32 kind;  // 0x38

    explicit UnkTakumakuTurn_l6cea10(const Vector3& d) {
        has_0x8 = false;
        has_0x10 = false;
        vtable = g_unk_7101a24b80 + 2;
        kind = 0;
        field_0x28 = {};
        field_0x34 = false;
        dir = d;
        has_dir = true;
    }
};

struct UnkTakumakuEntry_l6cea10 {
    u8 pad_0x0[0x30];
    void* key;  // 0x30
};

struct UnkTakumakuInit_l6cea10;

void fn_71006d0e18(UnkTakumakuInit_l6cea10* self);

struct UnkTakumakuInit_l6cea10 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    ReflectedObject* ai;  // 0x30
    s32 state;  // 0x38
    s32 next;  // 0x3c
    UnkAnimationLink link;  // 0x40
    f32 countdown;  // 0x60
    bool in_front;  // 0x64
    u8 pad_0x65[3];
    f32 distance;  // 0x68
    f32 field_0x6c;  // 0x6c
    f32 field_0x70;  // 0x70
    bool field_0x74;  // 0x74
    bool started;  // 0x75
    bool field_0x76;  // 0x76

    UnkTakumakuEntry_l6cea10** vf_0xb0() {
        return reinterpret_cast<UnkTakumakuEntry_l6cea10** (*)(UnkTakumakuInit_l6cea10*)>(vtable[0xb0 / 8])(this);
    }
};

// The object when it is a CTakumakuAIComponent.
static inline ReflectedObject* AsTakumakuAI(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71006d3ba8()) ? object : nullptr;
}

// Whether the timeline has a track of class `cls`.
static inline bool HasTrack(UnkTimeline* entry, const base::reflection::CClass* cls) {
    return fn_710006ba58(&entry->events, cls);
}

void fn_71006cea10(UnkTakumakuInit_l6cea10* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    ReflectedObject* ai = self->owner ? static_cast<ReflectedObject*>(self->owner->field_0x240) : nullptr;
    self->ai = AsTakumakuAI(ai);
    UnkActor* owner = self->owner;
    void* animation = owner ? owner->field_0x220 : nullptr;
    void* navigation = owner ? owner->field_0x298 : nullptr;
    void* movement = owner ? owner->field_0x218 : nullptr;
    self->state = 0;
    self->next = 1;
    self->countdown = -1.0f;
    self->in_front = false;
    self->distance = 0.0f;
    self->field_0x6c = -1.0f;
    self->field_0x70 = -1.0f;
    if (animation) {
        self->link.context = self;
        self->link.callback = reinterpret_cast<void (*)()>(fn_71006d0e18);
        self->link.Attach(static_cast<UnkWeakTarget*>(animation));
    }
    self->field_0x74 = false;
    self->started = false;
    self->field_0x76 = false;
    const auto* xform = reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38);
    Vector3 facing = fn_710002614c(xform).m[2] >= 0.0f ? reinterpret_cast<const Vector3&>(g_unk_710164a7a0)
                                                       : reinterpret_cast<const Vector3&>(g_unk_710164a7ac);
    UnkTimeline* entry = static_cast<UnkTimeline*>(
        fn_7101176d34(static_cast<UnkStruct_7101176ea8*>(animation), (*self->vf_0xb0())->key));
    if (entry && HasTrack(entry, fn_7100d2b3a8()))
        facing = -facing;
    if (navigation) {
        UnkTakumakuFacing_l6cea10 request(facing);
        fn_71006f4b0c(navigation, &request, 1);
    }
    if (movement) {
        UnkTakumakuTurn_l6cea10 request(facing);
        fn_71010c7e6c(static_cast<UnkEffectSink*>(movement), &request, 0);
    }
}
