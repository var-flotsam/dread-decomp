// CAbilityGhostAura unit: whether the aura may start now, from the sub-area manager's state, the
// owner's aim direction, speed and tracks, its movement mode and the game's effect player.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAimTunable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU437.h"
#include "types.h"
#include <math.h>

struct UnkManager {
    u8 unk_0x0[0x110];
    u32 ready;
};

struct UnkScreenFadeState_b48a3;
bool fn_7101053a1c(UnkScreenFadeState_b48a3* self, f32 t);
bool fn_7101053a74(void* effects);

struct UnkGhostAuraOwnerLink {
    u8 pad_0x0[0x30];
    UnkActor* actor;
};

struct UnkGhostAura {
    u8 pad_0x0[0xc0];
    UnkGhostAuraOwnerLink* owner;
    u8 pad_0xc8[0x448 - 0xc8];
    s32 state;
    u8 pad_0x44c[0x47c - 0x44c];
    f32 field_0x47c;
    u8 pad_0x480[0x4a1 - 0x480];
    u8 field_0x4a1;
};
static_assert(__builtin_offsetof(UnkGhostAura, state) == 0x448, "UnkGhostAura placeholder layout");
static_assert(__builtin_offsetof(UnkGhostAura, field_0x47c) == 0x47c, "UnkGhostAura placeholder layout");
static_assert(__builtin_offsetof(UnkGhostAura, field_0x4a1) == 0x4a1, "UnkGhostAura placeholder layout");

struct UnkGhostAuraAim {
    u8 pad_0x0[0x9ec];
    f32 x;
    f32 y;
    f32 z;
};

struct UnkGhostAuraSpeed {
    u8 pad_0x0[0x118];
    f32 speed;
};

struct UnkGhostAuraMode {
    u8 pad_0x0[0x10];
    s32 kind;
    u8 pad_0x14[0x1b4 - 0x14];
    f32 field_0x1b4;
};

#pragma pack(push, 4)
struct UnkGhostAuraMovement {
    u8 pad_0x0[0x2d08];
    UnkGhostAuraMode* current;
    u8 pad_0x2d10[0x2d18 - 0x2d10];
    u32 mode_count;
    UnkGhostAuraMode* modes[1];  // 0x2d1c, 4-byte aligned
};
#pragma pack(pop)
static_assert(__builtin_offsetof(UnkGhostAuraMovement, modes) == 0x2d1c, "UnkGhostAuraMovement placeholder layout");

// The angle limits of the tunable g_unk_71726b1438 read here.
struct __attribute__((packed)) UnkGhostAuraAngles {
    u8 pad_0x0[0xa4];
    f32 up_max;
    f32 side_max;
    u8 pad_0xac[0x4];
    f32 up_min;
    u8 pad_0xb4[0x4];
    f32 side_min;
};

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

static inline f32 AimAngle(f32 x, f32 y, f32 z) {
    if (IsNearZero(z))
        return 0.0f;
    return atan2f(y, fabsf(x));
}

static inline UnkGhostAuraMode* FindMode(UnkGhostAuraMovement* movement, s32 kind) {
    UnkGhostAuraMode** end = movement->modes + movement->mode_count;
    for (UnkGhostAuraMode** it = movement->modes; it != end; ++it) {
        if ((*it)->kind == kind)
            return *it;
    }
    return nullptr;
}

// A mode of kind 3 that is the current one must have a negative +0x1b4.
static inline bool ModeAllows(UnkGhostAuraMovement* movement) {
    UnkGhostAuraMode* mode = FindMode(movement, 3);
    if (mode && movement->current == mode)
        return mode->field_0x1b4 < 0.0f;
    return true;
}

bool fn_7100309204(UnkGhostAura* self) {
    if (self->state != 2 || self->field_0x4a1)
        return false;
    if (SubAreaManager()->ready != 1 && SubAreaManager()->ready != 0)
        return false;

    if (!self->owner)
        return false;
    UnkActor* actor = self->owner->actor;
    if (!actor)
        return false;
    const UnkGhostAuraAim* aim = static_cast<const UnkGhostAuraAim*>(actor->field_0x1d8);
    if (!aim)
        return false;

    f32 x = aim->x;
    f32 y = aim->y;
    f32 z = aim->z;
    const UnkGhostAuraAngles* limits = reinterpret_cast<const UnkGhostAuraAngles*>(&g_unk_71726b1438);
    f32 up_angle = AimAngle(x, y, z);
    bool up = z >= 0.33f && !IsNearZero(x) && up_angle <= limits->up_max && up_angle >= limits->up_min;
    f32 side_angle = AimAngle(x, y, z);
    bool side = !IsNearZero(x) && side_angle <= limits->side_max && side_angle >= limits->side_min;
    const UnkGhostAuraSpeed* motion = reinterpret_cast<const UnkGhostAuraSpeed*>(actor->field_0x200);
    bool fast = motion && motion->speed > 200.0f;
    bool allowed = up | (side & fast);

    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(actor->field_0x220);
    if (anim) {
        UnkTrackQuery query = {fn_7100d0b788(), nullptr, -1.0f};
        fn_710117b08c(anim, &query);
        allowed = allowed & (query.result == nullptr);
    }
    if (!allowed)
        return false;

    if (self->owner && self->owner->actor) {
        UnkGhostAuraMovement* movement = static_cast<UnkGhostAuraMovement*>(self->owner->actor->field_0x208);
        if (movement && !ModeAllows(movement))
            return false;
    }

    if (self->field_0x47c > 0.0f) {
        if (fn_7101053a0c(g_unk_7101d47310->field_0x1040))
            return false;
        if (fn_7101053a74(g_unk_7101d47310->field_0x1040))
            return false;
        if (fn_7101053a1c(reinterpret_cast<UnkScreenFadeState_b48a3*>(g_unk_7101d47310->field_0x1040), 0.06f))
            return false;
    }
    return true;
}
