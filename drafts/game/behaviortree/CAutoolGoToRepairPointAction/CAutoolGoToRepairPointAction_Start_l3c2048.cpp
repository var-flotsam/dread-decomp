// behaviortree::CAutoolGoToRepairPointAction's unit: when the owner's AI component is an autool's, sends the
// owner's navigation (+0x298) a go-to-point request for the "v3WaypointPos" value, facing along the owner's
// matrix and calling back into the action. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CTypedValue.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::CTypedValue;
using base::reflection::ReflectedObject;

namespace base::reflection { struct UnkTunable; }
extern base::reflection::UnkTunable g_tunable_char_class_autool_ai_component;
extern void* g_unk_7101a25b60[];
char* fn_71003c29e4(char* p0);

// CTunableCharClassAutoolAIComponent: the word at +0x3c goes into the request.
struct UnkAutoolTunable_l3c2048 {
    u8 pad_0x0[0x3c];
    u32 field_0x3c;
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

// CAIGotoPointNavigationState::SPointTarget: a reflected point.
struct UnkPointTarget_l3c2048 {
    void** vtable;
    base::math::CVector3D pos;

    explicit UnkPointTarget_l3c2048(const base::math::CVector3D& p) : vtable(&g_unk_7101a25b60[2]), pos(p) {}
};

// A direction that may be unset, cleared as 13 bytes.
struct UnkOptDir_l3c2048 {
    base::math::CVector3D value;
    bool set;

    void Clear() { __builtin_memset(this, 0, 13); }
};

struct UnkCallback_l3c2048 {
    void* object;
    void* function;
};

// A reflected value the block owns: empty at first, destroyed with the block.
struct UnkValue_l3c2048 : CTypedValue {
    UnkValue_l3c2048() {
        data = nullptr;
        type = nullptr;
        kind = 2;
        by_reference = 1;
    }
    ~UnkValue_l3c2048() { fn_71000a1c60(this); }

    // Holds `object` of type `t`: in place when the value already holds a compatible type, else rebuilt.
    void Set(const CType* t, const void* object) {
        const CType* current = type;
        if (current && by_reference == 0 &&
            (current == t ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(t) + 0x48) != nullptr
                          : fn_710009d52c(t, current))) {
            fn_71000a1cc8(this, t, object);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, t, object, false);
        }
    }
};

// The go-to-point parameter block (vtable g_unk_7101a25b38).
struct UnkGoToParams_l3c2048 {
    void** vtable;
    UnkOptDir_l3c2048 dir;  // 0x8
    u8 pad_0x18[4];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    UnkCallback_l3c2048 callback;  // 0x20
    bool has_callback;             // 0x30
    u8 pad_0x31[3];
    u32 kind;        // 0x34
    u32 field_0x38;
    bool field_0x3c;
    u8 field_0x3d;
    bool field_0x3e;
    u8 field_0x3f;
    bool field_0x40;
    u8 pad_0x41[7];
    u8 field_0x48[16];
    u8 field_0x58;
    u8 pad_0x59[0xf];
    u8 field_0x68;
    u8 pad_0x69;
    u8 field_0x6a;
    u8 pad_0x6b[5];
    UnkValue_l3c2048 target;  // 0x70
    bool field_0x88;

    UnkGoToParams_l3c2048() {
        field_0x1c = 0;
        callback.object = nullptr;
        callback.function = nullptr;
        has_callback = false;
        vtable = &g_unk_7101a25b38[2];
        field_0x3c = false;
        field_0x40 = false;
        field_0x68 = 0;
        field_0x6a = 0;
        field_0x58 = 0;
        field_0x88 = false;
        kind = 1;
        field_0x3d = 0;
        field_0x3e = true;
        dir.Clear();
        __builtin_memset(field_0x48, 0, 16);
    }
    ~UnkGoToParams_l3c2048() { vtable = &g_unk_7101a25b38[2]; }
};
static_assert(__builtin_offsetof(UnkGoToParams_l3c2048, target) == 0x70, "params layout");

static inline UnkAutoolCharClass_l3c2048* AsCharClass(ReflectedObject* obj) {
    if (!obj)
        return nullptr;
    return fn_710009d50c(obj->refl_GetDynamicClass(), fn_71003c855c())
               ? reinterpret_cast<UnkAutoolCharClass_l3c2048*>(obj)
               : nullptr;
}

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

    UnkGoToParams_l3c2048 params;
    const base::math::Matrix44& m = self->owner->xform.GetMatrix();
    params.dir.value.x = m.m[2];
    params.dir.value.y = m.m[6];
    params.dir.value.z = m.m[10];
    params.dir.set = true;
    params.field_0x3f = 0;
    params.field_0x40 = true;
    UnkAutoolCharClass_l3c2048* char_class = AsCharClass(ai->char_class);
    params.field_0x3c = true;
    params.field_0x38 = char_class->Tunable()->field_0x3c;
    params.field_0x88 = true;
    UnkPointTarget_l3c2048 target(pos);
    params.target.Set(fn_7100701c54(), &target);
    params.callback.object = self;
    params.callback.function = reinterpret_cast<void*>(fn_71003c29e4);
    params.has_callback = true;
    fn_71006f4b0c(navigation, &params, 1);
}
