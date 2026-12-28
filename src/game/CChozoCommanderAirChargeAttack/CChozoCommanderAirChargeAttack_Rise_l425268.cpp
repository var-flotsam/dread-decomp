// CChozoCommanderAirChargeAttack's unit (tools/tu_map.py, unit 643): the rise before the charge. The actor's
// navigation (+0x298) is sent to a point at the actor's own x and z, raised to the higher of the target's height
// and the AI component's ceiling.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkTakumakuComponent;
struct UnkFlagged;
struct UnkAirChargeAttack_A2_b75;

extern void* g_unk_7101a25b60[];
char* fn_71004263c0(char* p0);

struct UnkRisePlane {
    f32 x;
    f32 y;
};

// A direction copied as its plane part, then its depth.
struct UnkRiseVec {
    UnkRisePlane plane;
    f32 z;

    UnkRiseVec& operator=(const UnkRiseVec& other) {
        plane = other.plane;
        z = other.z;
        return *this;
    }
};

// The two directions the rise starts with, picked by the animation's state.
__attribute__((visibility("hidden"))) extern const UnkRiseVec g_unk_71016493f8;
__attribute__((visibility("hidden"))) extern const UnkRiseVec g_unk_7101649404;

struct UnkRiseAI {
    u8 pad_0x0[0x15d20];
    f32 ceiling;  // 0x15d20
};

struct UnkRiseActor {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
    u8 pad_0x68[0x218 - 0x68];
    UnkFlagged* movement;  // 0x218
    UnkTakumakuComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

struct UnkRiseAttack {
    u8 pad_0x0[8];
    UnkRiseActor* actor;
    u8 pad_0x10[4];
    bool field_0x14;
    u8 pad_0x15[0x58 - 0x15];
    u32 state;  // 0x58
};

// The point handed to the navigation (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkRisePoint {
    void** vtable;
    f32 x;
    f32 y;
    f32 z;
};

struct UnkRiseDir {
    UnkRiseVec value;
    bool set;
};

struct UnkRiseParams {
    void** vtable;
    UnkRiseDir dir;  // 0x8
    u8 pad_0x18[0x4];
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    UnkRiseAttack* owner;  // 0x20
    char* (*callback)(char*);  // 0x28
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
    UnkReflValue target;  // 0x70
    bool has_target;  // 0x88

    // CLEANUP(steering): fixed-store: the optional direction with its flag, and the pair at +0x48, are each zeroed in one run
    UnkRiseParams() {
        field_0x1c = false;
        __builtin_memset(&dir, 0, 13);
        owner = nullptr;
        callback = nullptr;
        vtable = g_unk_7101a25b38 + 2;
        has_callback = false;
        field_0x3c = false;
        field_0x40 = false;
        field_0x68 = false;
        field_0x6a = false;
        target = base::reflection::refl_EmptyValue();
        field_0x58 = false;
        has_target = false;
        field_0x34 = 1;
        field_0x3d = false;
        field_0x3e = true;
        __builtin_memset(field_0x48, 0, 16);
    }
    void SetDir(const UnkRiseVec& value) {
        dir.value = value;
        dir.set = true;
        field_0x3f = false;
        field_0x40 = true;
    }
    // Stores the point as the target: in place when the target already holds a compatible type.
    void SetTarget(const UnkRisePoint& point) {
        has_target = true;
        const CType* type = fn_7100701c54();
        const void* object = &point;
        const CType* current = target.type;
        if (current && target.by_reference == 0 &&
            (current == type ? type->m_copyAssign != nullptr
                             : fn_710009d52c(type, current))) {
            fn_71000a1cc8(&target, type, object);
        } else {
            fn_71000a1c60(&target);
            fn_71000a18d4(&target, type, object, false);
        }
    }
    ~UnkRiseParams() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target);
    }
};

static_assert(__builtin_offsetof(UnkRiseParams, field_0x1c) == 0x1c, "");
static_assert(__builtin_offsetof(UnkRiseParams, target) == 0x70, "");
static_assert(__builtin_offsetof(UnkRiseParams, has_target) == 0x88, "");

// CLEANUP(steering): fixed-store: the parameter block's constructor zeroes two groups of members in one run each
void fn_7100425268(UnkAirChargeAttack_A2_b75* attack) {
    UnkRiseAttack* self = reinterpret_cast<UnkRiseAttack*>(attack);
    self->field_0x14 = true;
    UnkRiseActor* actor = self->actor;
    f32 x = actor->x;
    f32 z = actor->z;
    UnkRiseActor* enemy = reinterpret_cast<UnkRiseActor*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(actor)));
    f32 y = enemy->y + fn_7100d7be08(enemy).y * 0.2f;

    UnkRiseParams params;
    params.SetDir(fn_7101178e6c(self->actor->animation, 4) ? g_unk_71016493f8 : g_unk_7101649404);
    params.field_0x38 = 20.0f;
    params.field_0x3c = true;

    ReflectedObject* o = self->actor->ai;
    UnkRiseAI* ai = reinterpret_cast<UnkRiseAI*>(
        fn_710009d50c(o->refl_GetDynamicClass(), fn_710044e708()) ? o : nullptr);
    f32 ceiling = ai->ceiling + fn_7100977bec(self->actor->movement) + 100.0f;

    UnkRisePoint point;
    point.vtable = g_unk_7101a25b60 + 2;
    point.x = x;
    point.y = y > ceiling ? y : ceiling;
    point.z = z;
    params.SetTarget(point);

    params.owner = self;
    params.callback = fn_71004263c0;
    params.has_callback = true;
    fn_71006f4b0c(self->actor->navigation, &params, 1);
    self->state = 1;
}
