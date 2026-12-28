// behaviortree::CAutoolGoToRepairPointAction's unit: when the owner's AI component is an autool's, sends the
// owner's navigation (+0x298) a go-to-point request for the "v3WaypointPos" value, facing along the owner's
// matrix and calling back into the action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

namespace base::reflection { struct UnkTunable; }
extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;
extern void* g_unk_7101a25b60[];
char* fn_71003c29e4(char* p0);

// CTunableCharClassAutoolAIComponent: the word at +0x3c goes into the request.
struct UnkAutoolTunable_l3c2048 {
    u8 pad_0x0[0x3c];
    f32 field_0x3c;
};

struct UnkAutoolCharClass_l3c2048 {
    UnkAutoolTunable_l3c2048* Tunable() { return reinterpret_cast<UnkAutoolTunable_l3c2048*>(&g_tunable_char_class_autool_ai_component); }
};

// CAutoolAIComponent: its char class at +0x10.
struct UnkAutoolAI_l3c2048 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
};

struct UnkAutoolOwner_l3c2048 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x240 - 0x94];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};
static_assert(__builtin_offsetof(UnkAutoolOwner_l3c2048, navigation) == 0x298, "owner layout");

struct UnkAutoolGoToRepairPoint_l3c2048 {
    u8 pad_0x0[0x18];
    UnkAutoolOwner_l3c2048* owner;  // 0x18
};

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l3c2048 {
    void** vtable;
    base::math::CVector3D point;
};

// The goto-point request block handed to fn_71006f4b0c (the vtable-0x7101a25b38 kind).
struct UnkGotoParams_l3c2048 {
    void** vtable;
    f32 dir_x;           // 0x8
    f32 dir_y;           // 0xc
    f32 dir_z;           // 0x10
    bool has_direction;  // 0x14
    u8 pad_0x15[0x7];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    UnkAutoolGoToRepairPoint_l3c2048* context;  // 0x20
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

    UnkGotoParams_l3c2048() {
        field_0x1c = false;
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        dir_x = 0.0f;
        dir_y = 0.0f;
        dir_z = 0.0f;
        has_direction = false;
        field_0x3c = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x58 = false;
        value = base::reflection::refl_EmptyValue();
        has_value = false;
        field_0x34 = 1;
        field_0x3d = false;
        field_0x3e = true;
    }
    ~UnkGotoParams_l3c2048() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Asks to end up facing along `dir`.
    void SetDirection(const base::math::Vector3& dir) {
        f32 x = dir.x;
        f32 y = dir.y;
        f32 z = dir.z;
        dir_x = x;
        dir_y = y;
        dir_z = z;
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
static_assert(__builtin_offsetof(UnkGotoParams_l3c2048, value) == 0x70, "params layout");

static inline UnkAutoolCharClass_l3c2048* AsCharClass(ReflectedObject* obj) {
    if (!obj)
        return nullptr;
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71003c855c())
               ? reinterpret_cast<UnkAutoolCharClass_l3c2048*>(obj)
               : nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71003c2048(UnkAutoolGoToRepairPoint_l3c2048* self) {
    ReflectedObject* obj = self->owner->ai;
    if (!obj || !fn_710009d50c(obj->refl_GetDynamicClass(), fn_71003c2a94()))
        return;
    UnkAutoolAI_l3c2048* ai = reinterpret_cast<UnkAutoolAI_l3c2048*>(obj);
    void* navigation = self->owner->navigation;
    if (!navigation)
        return;

    base::math::CVector3D pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    {
        CStrId name("v3WaypointPos", true);
        CBehavior_LoadVector3DValue(reinterpret_cast<UnkSelf*>(self), &name, &pos);
    }

    UnkGotoParams_l3c2048 params;
    const base::math::Matrix44& m = self->owner->xform.GetMatrix();
    params.SetDirection(base::math::Vector3(m.m[2], m.m[6], m.m[10]));
    params.field_0x3f = false;
    params.field_0x40 = true;
    params.field_0x38 = AsCharClass(ai->char_class)->Tunable()->field_0x3c;
    params.field_0x3c = true;

    UnkPointTarget_l3c2048 target;
    target.vtable = g_unk_7101a25b60 + 2;
    target.point = pos;
    params.has_value = true;
    params.SetValue(fn_7100701c54(), &target);
    params.context = self;
    params.callback = fn_71003c29e4;
    params.has_callback = true;
    fn_71006f4b0c(navigation, &params, 1);
}
