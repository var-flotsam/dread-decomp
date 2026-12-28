// behaviortree::CQuetzoaFollowInPathAction's unit (tools/tu_map.py, unit 969): runs the node. Before the path is
// followed it only turns the owner to face the target; while following, it keeps a timer of how long the owner
// has faced one way and hands the navigation object the path's next point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CQuetzoaAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/UnkTUProperty.h"
#include "game/behaviortree/CQuetzoaFollowInPathAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

extern UnkTunable g_tunable_char_class_quetzoa_ai_component;

// CCharClassQuetzoaAIComponent's tunable: +0x24 is how long the owner may face away before it turns.
struct UnkQuetzoaTunable_l646b48 : UnkTunable {
    u8 pad_0x8[0x1c];
    f32 turnDelay;  // 0x24
};


// A point that may be unset.
struct UnkOptionalPoint_l646b48 {
    Vector3 value;
    bool set;

    void Clear() {
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        set = false;
    }
    void Set(const Vector3& point) {
        value = point;
        set = true;
    }
};

// The kind-1 block handed to the navigation object: a facing.
struct UnkFaceParams_l646b48 {
    void** vtable;
    UnkOptionalPoint_l646b48 facing;  // 0x8
    u8 pad_0x18[0x4];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    u64 field_0x20[2];
    bool field_0x30;
    u8 pad_0x31[0x3];
    u32 kind;  // 0x34
    u8 pad_0x38[0x4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkFaceParams_l646b48() {
        field_0x1c = false;
        field_0x20[0] = 0;
        field_0x20[1] = 0;
        field_0x30 = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        field_0x88 = false;
        kind = 1;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkFaceParams_l646b48() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }
};

// The kind-3 block handed to the navigation object: a point to go to, and a facing.
struct UnkGotoParams_l646b48 {
    void** vtable;
    UnkOptionalPoint_l646b48 facing;  // 0x8
    u8 pad_0x18[0x4];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    u64 field_0x20[2];
    bool field_0x30;
    u8 pad_0x31[0x3];
    u32 kind;  // 0x34
    u8 pad_0x38[0x8];
    bool field_0x40;
    u8 pad_0x41[0x7];
    bool field_0x48;
    u8 pad_0x49[0x7];
    bool field_0x50;
    u8 pad_0x51;
    bool field_0x52;
    u8 pad_0x53;
    UnkOptionalPoint_l646b48 point;  // 0x54

    UnkGotoParams_l646b48() {
        field_0x1c = false;
        field_0x20[0] = 0;
        field_0x20[1] = 0;
        field_0x30 = false;
        vtable = g_unk_7101a59f90 + 2;
        facing.Clear();
        kind = 0;
        field_0x40 = false;
        field_0x48 = false;
        field_0x50 = false;
        field_0x52 = false;
        point.Clear();
    }
};

// The owner's CQuetzoaAIComponent.
struct UnkQuetzoaAI_l646b48 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* charClass;  // 0x10
    u8 pad_0x18[0x14af4 - 0x18];
    Vector3 pathPoint;  // 0x14af4

    f32 TurnDelay() {
        ReflectedObject* cc = charClass;
        if (cc)
            fn_710009d50c(cc->refl_GetDynamicClass(), fn_7100648ce0());
        return static_cast<UnkQuetzoaTunable_l646b48&>(g_tunable_char_class_quetzoa_ai_component).turnDelay;
    }
};


struct UnkPathFollower_l646b48 {
    u8 pad_0x0[0x70];
    f32 direction;  // 0x70
};

struct UnkQuetzoaOwner_l646b48 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    UnkPathFollower_l646b48* pathFollower;  // 0x1f0
    u8 pad_0x1f8[0x240 - 0x1f8];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};
static_assert(__builtin_offsetof(UnkQuetzoaOwner_l646b48, navigation) == 0x298, "");

struct UnkQuetzoaFollowInPathAction_l646b48 {
    u8 pad_0x0[0x18];
    UnkQuetzoaOwner_l646b48* owner;  // 0x18
    u8 pad_0x20[0xc];
    f32 timer;  // 0x2c
    f32 side;   // 0x30
    bool following;  // 0x34
};

static inline f32 Sign_l646b48(f32 x) { return (f32)((x > 0.0f) - (x < 0.0f)); }

static inline UnkActor* Target_l646b48(UnkQuetzoaOwner_l646b48* owner) {
    return fn_7100d7c990(reinterpret_cast<UnkActor*>(owner));
}

static inline f32 PosX_l646b48(UnkQuetzoaOwner_l646b48* owner) { return owner->transform.m[3]; }

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
s32 fn_7100646b48(UnkQuetzoaFollowInPathAction_l646b48* self, f32 dt) {
    void* navigation = self->owner->navigation;
    UnkActor* target = Target_l646b48(self->owner);
    if (!navigation || !target)
        return 6;

    bool following = self->following;
    f32 facing = fn_710002614c(&self->owner->transform).m[2];
    if (!following) {
        if (__builtin_fabsf(facing) > 0.99f) {
            UnkFaceParams_l646b48 params;
            f32 side = target->field_0x44 - PosX_l646b48(self->owner) >= 0.0f ? 1.0f : -1.0f;
            params.facing.Set(Vector3{side, 0.0f, 0.0f});
            fn_71006f4b0c(navigation, &params, 0);
        }
        return 2;
    }

    if (self->side != Sign_l646b48(facing)) {
        f32 z = fn_710002614c(&self->owner->transform).m[2];
        self->timer = 0.0f;
        self->side = Sign_l646b48(z);
    } else {
        self->timer += dt;
    }

    ReflectedObject* object = self->owner->ai;
    if (object) {
        UnkQuetzoaAI_l646b48* ai = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100649630())
                                   ? static_cast<UnkQuetzoaAI_l646b48*>(object)
                                   : nullptr;
        UnkPathFollower_l646b48* path = self->owner->pathFollower;
        if (ai && path) {
            const Vector3 point = ai->pathPoint;
            if (__builtin_fabsf(point.x - PosX_l646b48(self->owner)) < 10.0f)
                fn_7101105e14(reinterpret_cast<UnkQuetzoaDodgeAI_A3_b76*>(ai), 0.0f);

            UnkGotoParams_l646b48 params;
            params.kind = 3;
            params.point.Set(point);
            f32 side = Sign_l646b48(Target_l646b48(self->owner)->field_0x44 - PosX_l646b48(self->owner));
            UnkQuetzoaAI_l646b48* quetzoa = static_cast<UnkQuetzoaAI_l646b48*>(object);
            if (side != Sign_l646b48(path->direction) && self->timer < quetzoa->TurnDelay() &&
                fn_710064b3f4(reinterpret_cast<UnkQuetzoaAI_l64b3f4*>(quetzoa))) {
                self->timer = 3.40282347e+38f;
            } else if (__builtin_fabsf(fn_710002614c(&self->owner->transform).m[6]) < 0.1f) {
                params.facing.Set(Vector3{side, 0.0f, 0.0f});
            }
            fn_71006f4b0c(navigation, &params, 0);
        }
    }
    return 2;
}
