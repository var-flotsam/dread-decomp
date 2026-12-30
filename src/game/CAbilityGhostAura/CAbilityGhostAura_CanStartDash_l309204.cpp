// CAbilityGhostAura unit: whether the dash may start now, from the sub-area manager's state, the owner's aim
// direction, speed and tracks, its movement's state and the game's effect player.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkGhostAura_b0040;
struct UnkScreenFadeState_b48a3;
bool fn_7101053a1c(UnkScreenFadeState_b48a3* self, f32 t);
bool fn_7101053a74(void* effects);

struct UnkStartSubArea_l309204 {
    u8 pad_0x0[0x110];
    s32 field_0x110;
};

struct UnkStartAim_l309204 {
    u8 pad_0x0[0x9ec];
    f32 x;
    f32 y;
    f32 z;
};

struct UnkStartMotion_l309204 {
    u8 pad_0x0[0x118];
    f32 speed;
};

struct UnkStartPose_l309204 {
    u8 pad_0x0[0x10];
    u32 id;
    u8 pad_0x14[0x1b4 - 0x14];
    f32 field_0x1b4;
};

struct UnkStartMovement_l309204 {
    u8 pad_0x0[0x2d08];
    UnkStartPose_l309204* current;
    u8 pad_0x2d10[8];
    base::UnkCountedArray<UnkStartPose_l309204*, 15> poses;  // 0x2d18
};
static_assert(__builtin_offsetof(UnkStartMovement_l309204, poses) == 0x2d18, "layout");

struct UnkStartActor_l309204 {
    u8 pad_0x0[0x1d8];
    UnkStartAim_l309204* aim;  // 0x1d8
    u8 pad_0x1e0[0x20];
    UnkStartMotion_l309204* motion;      // 0x200
    UnkStartMovement_l309204* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkStartLink_l309204 {
    u8 pad_0x0[0x30];
    UnkStartActor_l309204* actor;
};

struct UnkStart_l309204 {
    u8 pad_0x0[0xc0];
    UnkStartLink_l309204* link;  // 0xc0
    u8 pad_0xc8[0x448 - 0xc8];
    s32 state;  // 0x448
    u8 pad_0x44c[0x47c - 0x44c];
    f32 delay;  // 0x47c
    u8 pad_0x480[0x4a1 - 0x480];
    bool door_open;  // 0x4a1
};
static_assert(__builtin_offsetof(UnkStart_l309204, door_open) == 0x4a1, "layout");

// The angles the owner may aim at, of the aim's tunables.
struct __attribute__((packed)) UnkStartAngles_l309204 {
    u8 pad_0x0[0xa4];
    f32 up_max;    // 0xa4
    f32 side_max;  // 0xa8
    u8 pad_0xac[0x4];
    f32 up_min;  // 0xb0
    u8 pad_0xb4[0x4];
    f32 side_min;  // 0xb8
};

static inline UnkStartSubArea_l309204* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkStartSubArea_l309204*>(manager);
}

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

static inline f32 AimAngle(f32 x, f32 y, f32 z) {
    if (IsNearZero(z))
        return 0.0f;
    return atan2f(y, fabsf(x));
}

// Whether the owner aims up, or to the side while it moves fast.
static inline bool Allows(bool up, bool side, bool fast) {
    return up || (side && fast);
}

bool fn_7100309204(UnkGhostAura_b0040* aura) {
    UnkStart_l309204* self = reinterpret_cast<UnkStart_l309204*>(aura);
    if (self->state != 2 || self->door_open)
        return false;
    if (SubAreaManager()->field_0x110 != 1 && SubAreaManager()->field_0x110 != 0)
        return false;

    if (!self->link)
        return false;
    UnkStartActor_l309204* actor = self->link->actor;
    if (!actor)
        return false;
    const UnkStartAim_l309204* aim = actor->aim;
    if (!aim)
        return false;

    f32 x = aim->x;
    f32 y = aim->y;
    f32 z = aim->z;
    const UnkStartAngles_l309204* angles = reinterpret_cast<const UnkStartAngles_l309204*>(&g_tunable_aim);
    f32 up_angle = AimAngle(x, y, z);
    bool up = z >= 0.33f && !IsNearZero(x) && up_angle <= angles->up_max && up_angle >= angles->up_min;
    f32 side_angle = AimAngle(x, y, z);
    bool side = !IsNearZero(x) && side_angle <= angles->side_max && side_angle >= angles->side_min;
    const UnkStartMotion_l309204* motion = actor->motion;
    bool fast = motion && motion->speed > 200.0f;
    bool allowed = Allows(up, side, fast);

    if (UnkAnimationComponent* animation = actor->animation) {
        UnkTrackQuery query = {fn_7100d0b788(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        if (!(allowed && query.result == nullptr))
            return false;
    } else if (!allowed) {
        return false;
    }

    int can_start = true;
    if (self->link && self->link->actor && self->link->actor->movement) {
        UnkStartMovement_l309204* movement = self->link->actor->movement;
        bool found = false;
        for (UnkStartPose_l309204** it = movement->poses.begin(); it != movement->poses.end() && !found; ++it) {
            UnkStartPose_l309204* pose = *it;
            if (pose->id == 3) {
                found = true;
                if ((pose != nullptr) & (movement->current == pose))
                    can_start = !(pose->field_0x1b4 >= 0.0f);
            }
        }
    }
    if (can_start == 0)
        return can_start;
    if (can_start && self->delay > 0.0f) {
        if (fn_7101053a0c(g_unk_7101d47310->field_0x1040))
            return false;
        if (fn_7101053a74(g_unk_7101d47310->field_0x1040))
            return false;
        if (fn_7101053a1c(reinterpret_cast<UnkScreenFadeState_b48a3*>(g_unk_7101d47310->field_0x1040), 0.06f))
            return false;
    }
    return true;
}
