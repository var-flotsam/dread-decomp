// behaviortree::CEmmyChaseAction's unit: when the owner's EMMI AI component accepts (its +0x278 method), sends its
// navigation object a go-to-point parameter block holding the AI's chase point as a reflected SPointTarget, with
// this action and fn_71005140ac as the callback. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAIComponent.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

extern void* g_unk_7101a25b60[];
void fn_71005140ac(void* action);

struct UnkEmmyAI_l51327c;

struct UnkEmmyAIVtable_l51327c {
    const CType* (*get_class)(UnkEmmyAI_l51327c* self);
    void* pad_0x8[0x4e];
    bool (*vf_0x278)(UnkEmmyAI_l51327c* self, bool* out);
};

struct UnkPoint_l51327c {
    u32 x;
    u32 y;
    u32 z;
};

struct UnkEmmyAI_l51327c {
    UnkEmmyAIVtable_l51327c* vtable;
    u8 pad_0x8[0x14b5a - 0x8];
    bool field_0x14b5a;
    bool field_0x14b5b;
    u8 pad_0x14b5c[0x14ba8 - 0x14b5c];
    UnkPoint_l51327c point;  // 0x14ba8
};

struct UnkOwner_l51327c {
    u8 pad_0x0[0x240];
    UnkEmmyAI_l51327c* ai;  // 0x240
};

struct UnkChaseAction_l51327c {
    u8 pad_0x0[0x18];
    UnkOwner_l51327c* owner;  // 0x18
};

// A CAIGotoPointNavigationState::SPointTarget (vtable 0x7101a25b60) as it is built on the stack.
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
    void* callback_target;  // 0x20
    void (*callback)(void*);  // 0x28
    bool field_0x30;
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
        field_0x30 = false;
        callback_target = nullptr;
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
        field_0x18 = 1.0f;
        field_0x34 = 1;
        field_0x1c = true;
        field_0x48 = 0;
        field_0x50 = 0;
    }
    ~UnkGotoParams_l51327c() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Stores `object` of class `type` in the value: in place when it already holds a compatible type,
    // else by rebuilding it.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? *reinterpret_cast<void* const*>(reinterpret_cast<const char*>(type) + 0x48) != nullptr
                             : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};

bool fn_710051327c(UnkChaseAction_l51327c* self) {
    UnkEmmyAI_l51327c* ai = self->owner->ai;
    if (ai && !fn_710009d50c(ai->vtable->get_class(ai), fn_710053b934()))
        ai = nullptr;
    bool out = false;
    bool ok = ai->vtable->vf_0x278(ai, &out);
    if (ok) {
        UnkNavigation* navigation = ai ? fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(ai)) : nullptr;
        const UnkPoint_l51327c* point = &ai->point;
        UnkGotoParams_l51327c params;
        UnkPointTarget_l51327c target;
        target.vtable = g_unk_7101a25b60 + 2;
        target.point = *point;
        params.field_0x88 = true;
        params.SetValue(fn_7100701c54(), &target);
        params.field_0x69 = ai->field_0x14b5a && ai->field_0x14b5b;
        params.field_0x6a = true;
        params.field_0x3d = true;
        params.field_0x3e = true;
        params.field_0x3f = true;
        params.field_0x40 = true;
        params.field_0x30 = true;
        params.callback_target = self;
        params.callback = fn_71005140ac;
        fn_71006f4b0c(navigation, &params, 1);
    }
    return ok;
}
