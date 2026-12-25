// CChozoCommanderBeamBurstAttack's unit: the burst's preparation. Picks the shooting time (long on a coin toss
// unless the previous burst asked for the short one), then sends the owner's navigation object (+0x298) a
// go-to-point request between the owner and its target, inside the arena, with fn_710042a7dc as the callback.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAIReach.h"
#include "game/UnkActor.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

extern "C" int rand();

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;
using base::reflection::UnkTunable;

void fn_7100424b54(UnkChozoCommanderAttack* self);
void fn_710042a7dc();

extern UnkTunable g_tunable_char_class_chozo_commander_beam_burst_attack;
extern void* g_unk_7101a25b60[];

struct UnkBurstVec2_l42880c {
    f32 x;
    f32 y;
};

// A direction in the plane with its depth.
struct UnkBurstDir_l42880c {
    UnkBurstVec2_l42880c plane;
    f32 depth;

    void Set(const UnkBurstDir_l42880c& other) {
        plane = other.plane;
        depth = other.depth;
    }
};

// The two directions the request starts with, picked by the animation's state.
__attribute__((visibility("hidden"))) extern const UnkBurstDir_l42880c g_unk_7101649418;
__attribute__((visibility("hidden"))) extern const UnkBurstDir_l42880c g_unk_7101649424;

// CTunableCharClassChozoCommanderBeamBurstAttack, as far as the burst reads it.
struct UnkBurstTunable_l42880c {
    u8 pad_0x0[0x24];
    f32 height_to_start_attack;  // 0x24 fHeihtToStartAttack
    u8 pad_0x28[0x18];
    f32 time_shooting;       // 0x40 fTimeShooting
    f32 time_shooting_long;  // 0x44 fTimeShootingLong
};

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkBurstPointTarget_l42880c {
    void** vtable;
    f32 x;
    f32 y;
    f32 z;

    UnkBurstPointTarget_l42880c(f32 x_, f32 y_, f32 z_) : vtable(g_unk_7101a25b60 + 2), x(x_), y(y_), z(z_) {}
};

struct UnkBurstCallback_l42880c {
    void* context;
    void (*function)();
};

struct UnkBurstPair_l42880c {
    u64 first;
    u64 second;
};

struct UnkBurstGotoParams_l42880c {
    void** vtable;
    UnkBurstDir_l42880c dir;  // 0x8
    bool field_0x14;
    u8 pad_0x15[0x7];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    UnkBurstCallback_l42880c callback;  // 0x20
    bool has_callback;                  // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    UnkBurstPair_l42880c field_0x48;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkBurstGotoParams_l42880c() {
        field_0x1c = false;
        callback = UnkBurstCallback_l42880c();
        vtable = g_unk_7101a25b38 + 2;
        has_callback = false;
        field_0x68 = false;
        field_0x6a = false;
        value = base::reflection::refl_EmptyValue();
        field_0x48 = UnkBurstPair_l42880c();
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
        field_0x3d = false;
        field_0x3e = true;
    }
    ~UnkBurstGotoParams_l42880c() {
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

// CChozoCommanderAIComponent, as far as the burst reads it: the arena's left edge, floor and right edge.
struct UnkBurstArena_l42880c {
    f32 left;
    f32 floor;
    f32 right;
};

struct UnkBurstAI_l42880c {
    u8 pad_0x0[0x15d1c];
    UnkBurstArena_l42880c arena;  // 0x15d1c
};

struct UnkBeamBurstPrepare_l42880c {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x4];
    bool field_0x14;
    u8 pad_0x15[0x43];
    u32 state;  // 0x58
    u8 pad_0x5c[0x4];
    void* component;  // 0x60
    bool short_next;  // 0x68
    u8 pad_0x69[0xf];
    f32 shooting_time;  // 0x78
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710042880c(UnkBeamBurstPrepare_l42880c* self) {
    fn_7100424b54(reinterpret_cast<UnkChozoCommanderAttack*>(self));
    self->component = nullptr;
    const UnkBurstTunable_l42880c& tunable =
        reinterpret_cast<const UnkBurstTunable_l42880c&>(g_tunable_char_class_chozo_commander_beam_burst_attack);
    self->shooting_time = tunable.time_shooting;
    if (!self->short_next) {
        f32 draw = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
        if (draw < 0.5f)
            self->shooting_time = tunable.time_shooting_long;
    } else {
        self->short_next = false;
    }
    self->field_0x14 = true;

    UnkActor* owner = self->owner;
    f32 owner_x = owner->field_0x44;
    f32 owner_z = owner->field_0x64;
    UnkActor* target = fn_7100d7c990(owner);
    f32 target_x = target->field_0x44;
    f32 target_z = target->field_0x64;
    f32 x = (owner_x + target_x) * 0.5f;
    f32 z = (target_z + owner_z) * 0.5f;

    UnkBurstGotoParams_l42880c params;
    bool flipped = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(self->owner->field_0x220), 4);
    params.dir.Set(flipped ? g_unk_7101649418 : g_unk_7101649424);
    params.field_0x14 = true;
    params.field_0x40 = true;
    params.field_0x38 = 20.0f;
    params.field_0x3f = false;
    params.field_0x3c = true;

    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    f32 left;
    ReflectedObject* commander = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710044e708()) ? ai : nullptr;
    UnkBurstArena_l42880c* arena = &reinterpret_cast<UnkBurstAI_l42880c*>(commander)->arena;
    f32 y = arena->floor + tunable.height_to_start_attack;
    f32 right;
    {
        f32 half = fn_7100977b90(self->owner->field_0x218).radius * 0.5f;
        right = arena->right - half;
        left = arena->left + half;
    }
    UnkBurstPointTarget_l42880c point(x <= left ? left : (x >= right ? right : x), y, z);
    params.field_0x88 = true;
    params.SetValue(fn_7100701c54(), &point);

    params.callback.context = self;
    params.callback.function = fn_710042a7dc;
    params.has_callback = true;
    fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    self->state = 0;
    fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0xdc61630bd3a4ca6f, false);
}
