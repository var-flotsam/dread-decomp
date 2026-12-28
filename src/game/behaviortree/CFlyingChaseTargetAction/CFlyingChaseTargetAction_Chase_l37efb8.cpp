// behaviortree::CFlyingChaseTargetAction's unit: the node's update. While the base update keeps running, the
// chase point's height follows the target but stays above the floor, the speed snaps to 1 once a height change
// has the owner facing the target, and the navigation is sent to the point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];

// The target of a goto-point request: a point (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l37efb8 {
    void** vtable;
    Vector3 point;  // 0x8

    explicit UnkPointTarget_l37efb8(const Vector3& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGotoParams_l37efb8 {
    void** vtable;
    f32 direction[3];    // 0x8
    bool has_direction;  // 0x14
    u8 pad_0x15[0x3];
    f32 speed;       // 0x18
    bool has_speed;  // 0x1c
    u8 pad_0x1d[0x3];
    void* context;            // 0x20
    void (*callback)(void*);  // 0x28
    bool has_callback;        // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool has_value;      // 0x88

    explicit UnkGotoParams_l37efb8(f32 speed_) {
        direction[0] = 0.0f;
        direction[1] = 0.0f;
        direction[2] = 0.0f;
        has_direction = false;
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        has_value = false;
        speed = speed_;
        field_0x34 = 1;
        has_speed = true;
        field_0x48 = 0;
        field_0x50 = 0;
    }
    ~UnkGotoParams_l37efb8() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};

struct UnkFlyingCharClass_l37efb8 {
    u8 pad_0x0[0x40c];
    f32 min_height;     // 0x40c
    f32 height_offset;  // 0x410
};

struct UnkFlyingAI_l37efb8 {
    u8 pad_0x0[0x1610];
    ReflectedObject* char_class;  // 0x1610
};

struct UnkFlyingChaseTargetAction_l37efb8 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x2c - 0x20];
    f32 speed;  // 0x2c
    u8 pad_0x30[0x3c - 0x30];
    Vector3 point;  // 0x3c
    u8 pad_0x48[0x60 - 0x48];
    u32 state;  // 0x60
    u8 pad_0x64[0xe0 - 0x64];
    f32 floor;  // 0xe0
};
static_assert(__builtin_offsetof(UnkFlyingChaseTargetAction_l37efb8, floor) == 0xe0, "layout");

s32 fn_710037a7e4(UnkFlyingChaseTargetAction_l37efb8* self);  // the base update

static inline Transform& XformOf(UnkActor* actor) {
    return *reinterpret_cast<Transform*>(actor->field_0x38);
}

static inline bool IsNear(f32 a, f32 b, f32 tolerance) {
    return a - tolerance <= b && a + tolerance >= b;
}

// The AI's character class, when it is a CCharClassAIComponent.
static inline UnkFlyingCharClass_l37efb8* CharClassOf(UnkFlyingAI_l37efb8* ai) {
    ReflectedObject* object = ai->char_class;
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c()))
        object = nullptr;
    return reinterpret_cast<UnkFlyingCharClass_l37efb8*>(object);
}

// Whether the owner faces the target along x.
static inline bool FacesTarget(UnkFlyingChaseTargetAction_l37efb8* self, UnkActor* target) {
    if (XformOf(self->owner).GetAngle().y > 0.0f && self->owner->field_0x44 < target->field_0x44)
        return true;
    return XformOf(self->owner).GetAngle().y < 0.0f && self->owner->field_0x44 > target->field_0x44;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
s32 fn_710037efb8(UnkFlyingChaseTargetAction_l37efb8* self) {
    f32 startHeight = self->owner->field_0x54;
    s32 status = fn_710037a7e4(self);
    if (status != 2)
        return status;

    auto* ai = self->owner ? static_cast<UnkFlyingAI_l37efb8*>(self->owner->field_0x240) : nullptr;
    UnkFlyingCharClass_l37efb8* charClass = nullptr;
    if (ai)
        charClass = CharClassOf(ai);
    UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
    UnkActor* target = self->owner ? fn_7100d7c990(self->owner) : nullptr;
    auto* animation = self->owner ? static_cast<UnkAnimationComponent*>(self->owner->field_0x220) : nullptr;
    void* facing = self->owner ? self->owner->field_0x218 : nullptr;
    if (target && charClass && ai && navigation && animation && facing) {
        Vector3 targetPosition = XformOf(target).GetTranslation();
        f32 floor = self->floor;
        Vector3 point = self->point;
        point.y = targetPosition.y;
        if (point.y - floor <= charClass->min_height)
            point.y = floor + charClass->height_offset;

        f32 speed = self->speed;
        if (!IsNear(speed, 1.0f, 0.001f) && fabsf(startHeight - point.y) >= 25.0f) {
            if (!fn_710117b348(animation, fn_7100d2b3a8()) || FacesTarget(self, target))
                speed = 1.0f;
        }

        if (self->state != 2) {
            UnkGotoParams_l37efb8 params(speed);
            UnkPointTarget_l37efb8 request(point);
            params.has_value = true;
            params.SetValue(fn_7100701c54(), &request);
            fn_71006f4b0c(navigation, &params, 0);
        }
        self->speed = speed;
        self->point = point;
    }
    return status;
}
