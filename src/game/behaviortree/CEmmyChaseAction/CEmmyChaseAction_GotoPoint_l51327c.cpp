// behaviortree::CEmmyChaseAction's unit: when the owner's EMMI AI component accepts, sends its navigation object a
// go-to-point request for the AI's chase point, with this action as the callback's context.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAIComponent.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];
char* fn_71005140ac(char* p0);

struct UnkEmmyAI_l51327c;

struct UnkEmmyAIVtable_l51327c {
    const CType* (*get_class)(UnkEmmyAI_l51327c* self);
    void* pad_0x8[0x4e];
    bool (*vf_0x278)(UnkEmmyAI_l51327c* self, bool* out);
};

struct UnkPoint_l51327c {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkAttackFlags_l51327c {
    bool field_0x0;
    bool field_0x1;
};

struct UnkEmmyAI_l51327c {
    UnkEmmyAIVtable_l51327c* vtable;
    u8 pad_0x8[0x14b5a - 0x8];
    UnkAttackFlags_l51327c flags;  // 0x14b5a
    u8 pad_0x14b5c[0x14ba8 - 0x14b5c];
    UnkPoint_l51327c point;  // 0x14ba8
};

struct UnkOwner_l51327c {
    u8 pad_0x0[0x240];
    UnkEmmyAI_l51327c* ai;  // 0x240
};

// The members this function reads of UnkEmmyChaseAction3_ovb0001.
struct UnkGotoAction_l51327c {
    u8 pad_0x0[0x18];
    UnkOwner_l51327c* owner;  // 0x18
};

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkPointTarget_l51327c {
    void** vtable;
    UnkPoint_l51327c point;
};

struct UnkGotoParams_l51327c {
    void** vtable;
    u8 field_0x8[13];
    u8 pad_0x15[0x3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    void* context;                // 0x20
    void (*callback)(void*);      // 0x28
    bool has_callback;            // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    u8 pad_0x38[0x4];
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    bool field_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkGotoParams_l51327c() {
        __builtin_memset(field_0x8, 0, 13);
        has_callback = false;
        context = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        value = base::reflection::refl_EmptyValue();
        field_0x3c = false;
        field_0x3e = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
        field_0x18 = 1.0f;
        field_0x1c = true;
        field_0x48 = 0;
        field_0x50 = 0;
    }
    ~UnkGotoParams_l51327c() {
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

// CLEANUP(steering): fixed-store: the order of the request's vtable and member stores (UnkGotoParams_l51327c)
bool fn_710051327c(UnkEmmyChaseAction3_ovb0001* self) {
    UnkEmmyAI_l51327c* component = reinterpret_cast<UnkGotoAction_l51327c*>(self)->owner->ai;
    UnkEmmyAI_l51327c* ai =
        component && fn_710009d50c(component->vtable->get_class(component), fn_710053b934()) ? component : nullptr;
    bool out = false;
    bool accepted = ai->vtable->vf_0x278(ai, &out);
    if (accepted) {
        const UnkAttackFlags_l51327c& flags = ai->flags;
        UnkNavigation* navigation;
        const UnkPoint_l51327c* point;
        if (ai) {
            navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai));
            point = &ai->point;
        } else {
            navigation = nullptr;
            point = &ai->point;
        }
        UnkGotoParams_l51327c params;
        UnkPointTarget_l51327c target;
        target.vtable = g_unk_7101a25b60 + 2;
        target.point.x = point->x;
        target.point.y = point->y;
        target.point.z = point->z;
        params.field_0x88 = true;
        params.SetValue(fn_7100701c54(), &target);
        params.field_0x69 = flags.field_0x0 && flags.field_0x1;
        params.field_0x6a = true;
        params.field_0x3d = true;
        params.field_0x3e = true;
        params.field_0x3f = true;
        params.field_0x40 = true;
        params.context = self;
        params.callback = reinterpret_cast<void (*)(void*)>(fn_71005140ac);
        params.has_callback = true;
        fn_71006f4b0c(navigation, &params, 1);
    }
    return accepted;
}
