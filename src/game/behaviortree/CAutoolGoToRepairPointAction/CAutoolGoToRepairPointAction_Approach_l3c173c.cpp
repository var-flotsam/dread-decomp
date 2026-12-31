// behaviortree::CAutoolGoToRepairPointAction's unit: picks the repair animations for the side the smart object
// ("v3SmartObjectPos") is on, sends the navigation (+0x298) to the point the entry animation's motion starts
// from, facing the object's side, and levels the owner's rotation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAnimationComponent.h"
#include "game/UnkMat4f.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU54.h"
#include "game/UnkTimeline.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

namespace base::reflection { struct UnkTunable; }
extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;
extern void* g_unk_7101a25b60[];
char* fn_71003c29e4(char* p0);

struct UnkStruct_7101176ea8;
struct UnkMotionTracks;

// CTunableCharClassAutoolAIComponent: the word at +0x3c goes into the request.
struct UnkAutoolTunable_l3c173c {
    u8 pad_0x0[0x3c];
    f32 field_0x3c;
};

struct UnkAutoolCharClass_l3c173c {
    UnkAutoolTunable_l3c173c* Tunable() { return reinterpret_cast<UnkAutoolTunable_l3c173c*>(&g_tunable_char_class_autool_ai_component); }
};

// CAutoolAIComponent: its char class, and the flag that picks between two of the animations.
struct UnkAutoolAI_l3c173c {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x14771 - 0x18];
    bool field_0x14771;
};
static_assert(__builtin_offsetof(UnkAutoolAI_l3c173c, field_0x14771) == 0x14771, "AI layout");

struct UnkAutoolOwner_l3c173c {
    u8 pad_0x0[0x38];
    u8 xform_0x38[0x40];  // the Transform (game/UnkXformNode.h), with its cache below
    Vector3 angle_0x78;
    Vector3 scale_0x84;
    u32 flags_0x90;
    u8 pad_0x94[0x220 - 0x94];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0x18];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
    u8 pad_0x2a0[0x120];
    bool field_0x3c0;

    Transform* Xform() { return reinterpret_cast<Transform*>(xform_0x38); }
    Vector3 GetAngle() {
        if (!(flags_0x90 & 2)) {
            angle_0x78 = fn_7100079b18(Xform(), angle_0x78.z);
            flags_0x90 |= 2;
        }
        return angle_0x78;
    }
    void SetAngle(const Vector3& angle) {
        Xform()->SetAngle(angle);
        field_0x3c0 = true;
    }
};
static_assert(__builtin_offsetof(UnkAutoolOwner_l3c173c, navigation) == 0x298, "owner layout");
static_assert(__builtin_offsetof(UnkAutoolOwner_l3c173c, field_0x3c0) == 0x3c0, "owner layout");

struct UnkAutoolGoToRepairPoint_l3c173c {
    u8 pad_0x0[0x18];
    UnkAutoolOwner_l3c173c* owner;  // 0x18
    u8 pad_0x20[0x380];
    u64 enter_animation;   // 0x3a0
    u64 repair_animation;  // 0x3a8
};
static_assert(__builtin_offsetof(UnkAutoolGoToRepairPoint_l3c173c, enter_animation) == 0x3a0, "action layout");

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l3c173c {
    void** vtable;
    Vector3 point;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGotoParams_l3c173c {
    void** vtable;
    Vector3 dir;         // 0x8
    bool has_direction;  // 0x14
    u8 pad_0x15[0x7];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    UnkAutoolGoToRepairPoint_l3c173c* context;  // 0x20
    char* (*callback)(char*);                   // 0x28
    bool has_callback;                          // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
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
    bool has_value;      // 0x88

    UnkGotoParams_l3c173c() {
        field_0x1c = false;
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        has_direction = false;
        field_0x3c = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        value = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        has_value = false;
        field_0x34 = 1;
        field_0x3d = false;
        field_0x3e = true;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
    }
    ~UnkGotoParams_l3c173c() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Asks to end up facing along `direction`.
    void SetDirection(const Vector3& direction) {
        dir = direction;
        has_direction = true;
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
static_assert(__builtin_offsetof(UnkGotoParams_l3c173c, value) == 0x70, "params layout");

template <const base::reflection::CClass* (*Getter)()>
static inline ReflectedObject* Cast(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), Getter()) ? object : nullptr;
}

// The frame with its first axis along `forward`, upright.
static inline UnkMat4f FrameAlong(const Vector3& forward) {
    Vector3 up(0.0f, 1.0f, 0.0f);
    return fn_7100079c60(&forward, &up);
}

// CLEANUP(steering): barrier: keeps the address of the owner member in a register across the calls
void fn_71003c173c(UnkAutoolGoToRepairPoint_l3c173c* self) {
    UnkAutoolAI_l3c173c* ai = reinterpret_cast<UnkAutoolAI_l3c173c*>(Cast<fn_71003c2a94>(self->owner->ai));
    Vector3 position = self->owner->Xform()->GetTranslation();

    CVector3D object;
    object.x = 0.0f;
    object.y = 0.0f;
    object.z = 0.0f;
    {
        CStrId name("v3SmartObjectPos", true);
        CBehavior_LoadVector3DValue(reinterpret_cast<UnkSelf*>(self), &name, &object);
    }

    // The side the object is on: beside the owner, above it or below it.
    // Keeps the owner member's address a value of its own across the calls.
    asm("" : : "r"(&self->owner));
    const base::math::Matrix44& m = self->owner->Xform()->GetMatrix();
    Vector3 forward(m.m[2], m.m[6], m.m[10]);
    if (__builtin_fabsf(object.x - position.x) > __builtin_fabsf(object.y - position.y)) {
        self->enter_animation = 0xf6b1cf9ae2a0ed37;
        self->repair_animation = 0x53e18b7229c1d78a;
        if (object.x > position.x)
            forward = Vector3(1.0f, 0.0f, 0.0f);
        else
            forward = Vector3(-1.0f, 0.0f, 0.0f);
    } else if (object.y > position.y) {
        self->enter_animation = 0x08f20d3ec457861a;
        if (ai->field_0x14771)
            self->repair_animation = 0xc408aa7f5161fff7;
        else
            self->repair_animation = 0x5a13305b7ee82a97;
    } else {
        self->enter_animation = 0x6590ae1b8d9fc9b6;
        self->repair_animation = 0x15aa42b142b0b02f;
    }

    // How far the entry animation moves the owner, in that direction's frame.
    UnkMat4f frame = FrameAlong(forward);
    fn_7100077bbc(&frame);
    UnkTimeline* timeline =
        static_cast<UnkTimeline*>(fn_7101176e0c(self->owner->animation, self->enter_animation, ~0ull));
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    {
        UnkMotionTracks* tracks = timeline->tracks;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    }
    Vector3 offset = motion.xform.GetTranslation();
    offset = TransformPointByMatrixWithPerspectiveDivide(&frame, &offset);

    UnkGotoParams_l3c173c params;
    params.SetDirection(forward);
    params.field_0x3f = false;
    params.field_0x40 = true;
    params.field_0x38 =
        reinterpret_cast<UnkAutoolCharClass_l3c173c*>(Cast<fn_71003c855c>(ai->char_class))->Tunable()->field_0x3c;
    params.field_0x3c = true;

    {
        UnkPointTarget_l3c173c target;
        target.vtable = g_unk_7101a25b60 + 2;
        target.point = Vector3(object.x - offset.x, object.y - offset.y, object.z - offset.z);
        params.has_value = true;
        params.SetValue(fn_7100701c54(), &target);
    }
    params.context = self;
    params.callback = fn_71003c29e4;
    params.has_callback = true;
    fn_71006f4b0c(self->owner->navigation, &params, 1);

    const f32 yaw = self->owner->GetAngle().y;
    self->owner->SetAngle(Vector3(0.0f, yaw, 0.0f));
}
