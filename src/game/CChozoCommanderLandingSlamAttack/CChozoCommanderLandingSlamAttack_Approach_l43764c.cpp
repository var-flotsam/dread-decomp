// CChozoCommanderLandingSlamAttack's unit: sends the owner's navigation object a go-to-point request above the
// target actor, its x kept inside the commander's arena and its y at least 100 over the floor, with
// fn_71004385c4 as the callback.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkSlamUpdate_A2_b75;
struct UnkSlamAttack_A2_b72;
void fn_71004385c4(UnkSlamAttack_A2_b72* self);

extern void* g_unk_7101a25b60[];

struct UnkSlamPoint_l43764c {
    f32 x;
    f32 y;
    f32 z;
};

// The two directions the request starts with, picked by the animation's state.
__attribute__((visibility("hidden"))) extern const UnkSlamPoint_l43764c g_unk_7101649510;
__attribute__((visibility("hidden"))) extern const UnkSlamPoint_l43764c g_unk_710164951c;

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkSlamPointTarget_l43764c {
    void** vtable;
    UnkSlamPoint_l43764c point;
};

struct UnkSlamGotoParams_l43764c {
    void** vtable;
    UnkSlamPoint_l43764c dir;  // 0x8
    bool field_0x14;
    u8 pad_0x15[0x7];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    void* context;  // 0x20
    void (*callback)(UnkSlamAttack_A2_b72*);  // 0x28
    bool has_callback;  // 0x30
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
    bool field_0x88;

    UnkSlamGotoParams_l43764c() {
        field_0x1c = false;
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x3c = false;
        value = base::reflection::refl_EmptyValue();
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x68 = false;
        field_0x6a = false;
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
        field_0x3d = false;
        field_0x3e = true;
    }
    ~UnkSlamGotoParams_l43764c() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    // Stores the object as the value: in place when the value already holds a compatible type.
    void SetValue(const CType* type, const void* object) {
        const CType* current = value.type;
        if (current && value.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr
                             : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&value, type, object);
        } else {
            fn_71000a1c60(&value);
            fn_71000a18d4(&value, type, object, false);
        }
    }
};

struct UnkSlamDef_l43764c {
    u8 pad_0x0[0xf0];
    f32 height;  // 0xf0
};

struct UnkSlamAttack_l43764c {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x4];
    bool started;  // 0x14
    u8 pad_0x15[0x3b];
    UnkSlamDef_l43764c* def;  // 0x50
};

// The commander's arena: its left edge, floor and right edge.
struct UnkCommanderArena_l43764c {
    f32 left;
    f32 floor;
    f32 right;
};

struct UnkCommanderAI_l43764c {
    u8 pad_0x0[0x15d1c];
    UnkCommanderArena_l43764c arena;
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710043764c(UnkSlamUpdate_A2_b75* update) {
    UnkSlamAttack_l43764c* self = reinterpret_cast<UnkSlamAttack_l43764c*>(update);
    self->started = true;
    UnkActor* target = fn_7100d7c990(self->owner);
    f32 x = target->field_0x44;
    f32 y = target->field_0x54;
    f32 z = target->field_0x64;

    UnkSlamGotoParams_l43764c params;
    params.dir = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(self->owner->field_0x220), 4) ? g_unk_7101649510
                                                                                                   : g_unk_710164951c;
    params.field_0x14 = true;
    params.field_0x3f = false;
    params.field_0x40 = true;
    params.field_0x38 = 50.0f;
    params.field_0x3c = true;

    y += self->def->height;
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    ReflectedObject* commander = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710044e708()) ? ai : nullptr;
    UnkCommanderArena_l43764c* arena = &reinterpret_cast<UnkCommanderAI_l43764c*>(commander)->arena;
    f32 floor = arena->floor + fn_7100977bec(static_cast<UnkFlagged*>(self->owner->field_0x218)) + 100.0f;
    y = y > floor ? y : floor;

    f32 left;
    f32 right;
    {
        UnkAIReach reach = fn_7100977b90(self->owner->field_0x218);
        f32 half = reach.radius * 0.5f;
        left = half + arena->left;
        right = arena->right - half;
    }
    UnkSlamPointTarget_l43764c point;
    point.vtable = g_unk_7101a25b60 + 2;
    point.point.z = z;
    params.field_0x88 = true;
    point.point.x = !(x <= left) ? (x >= right ? right : x) : left;
    point.point.y = y;
    params.SetValue(fn_7100701c54(), &point);

    params.context = self;
    params.callback = fn_71004385c4;
    params.has_callback = true;
    fn_71006f4b0c(self->owner->field_0x298, &params, 1);
}
