// CShakernautDoubleGroundShockAttack unit (tools/tu_map.py unit 1041): switches the attack to a state and plays the
// state's animation. State 12, on a walking enemy, also turns the navigation along the enemy's ground segment and
// flips the direction the AI faces.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CEnemyMovement.h"
#include "game/CShakernautDoubleGroundShockAttack.h"
#include "game/UnkActor.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

extern CStrId g_unk_71727057f0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71727057f8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705800 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705808 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705810 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705818 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705820 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705828 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705830 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705838 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705840 __attribute__((visibility("hidden")));

struct UnkShakernautOwner_l6a5258 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};

struct UnkShakernautShockAttack_l6a5258 {
    void** vtable;
    UnkShakernautOwner_l6a5258* owner;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    u32 state;  // 0x30
    s32 field_0x34;
};

struct UnkMovement_l6a45e8 : ReflectedObject {
    u8 pad_0x8[0x971 - 0x8];
    u8 turned;  // 0x971
    u8 pad_0x972[0x9a0 - 0x972];
    CVector2D ground_start;  // 0x9a0
    CVector2D ground_end;    // 0x9a8
    u8 pad_0x9b0[0xa0c - 0x9b0];
    u8 inverted;  // 0xa0c
};
static_assert(__builtin_offsetof(UnkMovement_l6a45e8, inverted) == 0xa0c, "layout");

struct UnkShakernautAI_l6a45e8 : ReflectedObject {
    u8 pad_0x8[0x14810 - 0x8];
    CVector2D facing;  // 0x14810
};

// The kind-5 parameter block with its direction set.
struct UnkTurnParams_l6a45e8 {
    void** vtable;
    Vector3 dir;  // 0x8
    bool has_dir;   // 0x14
    u32 field_0x18;
    bool field_0x1c;
    void* field_0x20;
    void* field_0x28;
    bool field_0x30;
    u32 kind;  // 0x34
    bool field_0x38;
    bool field_0x39;
    bool field_0x3a;
    bool field_0x3b;
    bool field_0x3c;
    bool field_0x3d;

    explicit UnkTurnParams_l6a45e8(const Vector3& direction) {
        field_0x1c = false;
        field_0x20 = nullptr;
        field_0x28 = nullptr;
        field_0x30 = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = false;
        field_0x3b = false;
        field_0x3d = false;
        kind = 5;
        dir = direction;
        has_dir = true;
    }
};

struct UnkShakernautShockAttack_ovb0020;
struct UnkShakernautAttack_b65a4;
bool fn_71006a5040(UnkShakernautAttack_b65a4* self);

template <class T, const CClass* (*Class)()>
static inline T* CastTo(void* object) {
    auto* reflected = static_cast<ReflectedObject*>(object);
    return fn_710009d50c(reflected->refl_GetDynamicClass(), Class()) ? static_cast<T*>(reflected) : nullptr;
}

static inline UnkActor* Owner(UnkShakernautShockAttack_l6a5258* self) {
    return reinterpret_cast<UnkActor*>(self->owner);
}

// Plays a copy of the animation id (the copy is the caller's argument).
static inline void Play(UnkShakernautShockAttack_l6a5258* self, CStrId animation) {
    fn_71006a4d74(reinterpret_cast<UnkShakernautShockAttack_ovb0020*>(self), &animation, false);
}

// The unit direction of the ground under the enemy.
static inline Vector3 GroundDirection(UnkMovement_l6a45e8* movement) {
    CVector2D along = movement->ground_end - movement->ground_start;
    f32 length = Length(along);
    if (length != 0.0f)
        along = along * (1.0f / length);
    return Vector3(along.x, along.y, 0.0f);
}

// The direction the enemy moves in: along the ground, or against it.
static inline Vector3 MoveDirection(UnkMovement_l6a45e8* movement) {
    bool reversed = (movement->inverted != 0) ^ (movement->turned != 0);
    if (reversed)
        return -GroundDirection(movement);
    return GroundDirection(movement);
}

void fn_71006a45e8(UnkShakernautShockAttack_l6a5258* self, u32 state) {
    if (self->state == state)
        return;
    self->state = state;
    switch (state) {
    case 3:
        Play(self, g_unk_71727057f0);
        break;
    case 4:
        Play(self, g_unk_71727057f8);
        break;
    case 5:
        Play(self, g_unk_7172705800);
        break;
    case 6:
        Play(self, g_unk_7172705808);
        break;
    case 7:
        Play(self, g_unk_7172705810);
        break;
    case 8:
        Play(self, g_unk_7172705818);
        break;
    case 9:
        Play(self, g_unk_7172705820);
        break;
    case 10:
        Play(self, g_unk_7172705828);
        break;
    case 11:
        Play(self, g_unk_7172705830);
        break;
    case 12: {
        if (fn_71006a5040(reinterpret_cast<UnkShakernautAttack_b65a4*>(self))) {
            Play(self, g_unk_7172705838);
            break;
        }
        Play(self, g_unk_7172705840);
        UnkMovement_l6a45e8* movement = nullptr;
        if (Owner(self)->field_0x1f0)
            movement = CastTo<UnkMovement_l6a45e8, fn_71010c74e0>(Owner(self)->field_0x1f0);
        if (fn_71010cc3a4(movement) != 1)
            break;
        Vector3 direction = MoveDirection(movement);
        if (void* navigation = Owner(self)->field_0x298) {
            UnkTurnParams_l6a45e8 params(direction);
            fn_71006f4b0c(navigation, &params, 1);
        }
        auto* ai = CastTo<UnkShakernautAI_l6a45e8, fn_71006ad0a4>(Owner(self)->field_0x240);
        ai->facing.x = -ai->facing.x;
        ai->facing.y = -ai->facing.y;
        break;
    }
    }
}
