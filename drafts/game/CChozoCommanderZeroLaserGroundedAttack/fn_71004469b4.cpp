// CChozoCommanderZeroLaserGroundedAttack's unit (tools/tu_map.py): the attack's update. Tracks the player's power
// bomb gun (+0x70), then steps the five states at +0x58 (aim, approach, turn, laser, wait), sending the owner's
// character class (+0x220) the matching requests; ends with the base update. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/Matrix44.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1730.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkStruct_710083e9d4;
struct UnkItem_710083e9d4;

struct UnkLaserGun_l4469b4 : base::reflection::ReflectedObject {
    bool vf_0x60() {
        return reinterpret_cast<bool (*)(UnkLaserGun_l4469b4*)>((*reinterpret_cast<void***>(this))[0x60 / 8])(this);
    }
};

struct UnkLaserPlayer_l4469b4 {
    u8 pad_0x0[0x2a8];
    UnkStruct_710083e9d4* guns;  // 0x2a8
};

struct UnkLaserPlayerLink_l4469b4 {
    u8 pad_0x0[0x10];
    UnkLaserPlayer_l4469b4* player;
};

struct UnkLaserTunables_l4469b4 {
    u8 pad_0x0[0xfc];
    f32 field_0xfc;
    f32 field_0x100;
    f32 field_0x104;
    f32 field_0x108;
    f32 field_0x10c;
};

struct UnkLaserQuery_l4469b4 {
    void** vtable;
    f32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u8 field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkLaserQuery_l4469b4() {
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        vtable = g_unk_7101a24b58 + 2;
        __builtin_memset(&field_0x8, 0, 13);
    }
};

struct UnkLaserAttack_l4469b4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkLaserTunables_l4469b4* tunables;  // 0x50
    u32 state;                           // 0x58
    f32 timer;                           // 0x5c
    s32 rounds;                          // 0x60
    u32 field_0x64;
    u32 field_0x68;
    u32 field_0x6c;
    u32 gunState;  // 0x70
    u8 pad_0x74[4];
    u8 list[8];  // 0x78
    u32 count;   // 0x80
};
static_assert(__builtin_offsetof(UnkLaserAttack_l4469b4, count) == 0x80, "layout");

extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726c8da8;
void** fn_7100443d5c(void* list, u32 index);
void fn_710042bb44(UnkLaserAttack_l4469b4* self, f32 dt);
void fn_7100426de4(UnkLaserAttack_l4469b4* self, u32 a, f32 b, f32 c, f32 d);

static inline const u64* PowerBombId() {
    return reinterpret_cast<const u64*>(reinterpret_cast<const char*>(&base::reflection::refl_GetSingleton()) + 0x4c8);
}

static inline bool PowerBombCharged() {
    auto* link = *reinterpret_cast<UnkLaserPlayerLink_l4469b4**>(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x29a0);
    if (!link || !link->player || !link->player->guns)
        return false;
    auto* gun = reinterpret_cast<UnkLaserGun_l4469b4*>(fn_710083e9d4(link->player->guns, PowerBombId(), false));
    if (!gun || !fn_710009d50c(gun->refl_GetDynamicClass(), fn_71008556fc()))
        return false;
    return gun->vf_0x60();
}

static inline u32 AsU32(f32 value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, 4);
    return bits;
}

static inline f32 AsF32(u32 bits) {
    f32 value;
    __builtin_memcpy(&value, &bits, 4);
    return value;
}

static inline f32 Sign(f32 x) {
    return (x > 0.0f) - (x < 0.0f);
}

static inline void SendMode(void* target, u64 hash, u64 kind, u32 modeValue, base::reflection::UnkReflTypeIdArg& mode,
                            base::reflection::UnkReflTypeIdArg& mask) {
    mode.id = modeValue;
    mask.id = UnkAll_SpitSend().value;
    CAnimationComponent_SendActionToTrack(target, hash, kind, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

// Takes over the position of the actor the owner follows (its own saved one without it).
static inline void FollowPosition(UnkLaserAttack_l4469b4* self) {
    UnkActor* actor = fn_7100d7c990(self->owner);
    const u32* x = actor ? reinterpret_cast<const u32*>(&actor->field_0x44) : &self->field_0x64;
    const u32* y = actor ? reinterpret_cast<const u32*>(&actor->field_0x54) : &self->field_0x68;
    const u32* z = actor ? reinterpret_cast<const u32*>(&actor->field_0x64) : &self->field_0x6c;
    u32 px = *x;
    u32 py = *y;
    u32 pz = *z;
    self->field_0x64 = px;
    self->field_0x68 = py;
    self->field_0x6c = pz;
}

void fn_71004469b4(UnkLaserAttack_l4469b4* self, f32 dt) {
    void* cls = self->owner->field_0x220;
    if (!cls)
        goto done;
    if (PowerBombCharged()) {
        if (self->gunState == 0)
            self->gunState = 1;
    } else if (self->gunState == 1) {
        self->gunState = 2;
    }
    switch (self->state) {
        // Declared before the first case label: no lifetime markers, so each request keeps a slot of its own.
        base::reflection::UnkReflTypeIdArg mode_last, mask_last;
        base::reflection::UnkReflTypeIdArg mode_more, mask_more;
        base::reflection::UnkReflTypeIdArg mode_wait, mask_wait;
        base::reflection::UnkReflTypeIdArg mode_turn, mask_turn;
        base::reflection::UnkReflTypeIdArg mode_laser, mask_laser;
    case 0:
        FollowPosition(self);
        fn_7100426de4(self, 1, 1.0f, self->tunables->field_0x10c, self->tunables->field_0x10c);
        break;
    case 4:
        self->timer = self->timer + dt;
        if (self->timer < self->tunables->field_0x104)
            break;
        self->timer = 0.0f;
        {
            UnkCollisionContainer* object = self->owner->field_0x2a0;
            if (object) {
                if (fn_71008640a4(object, &g_unk_71726c8da8))
                    fn_7100863a8c(object, &g_unk_71726c8da8);
            }
        }
        if (self->owner->field_0x280) {
            for (u32 i = 0; i < self->count; ++i) {
                if (void* entry = *fn_7100443d5c(self->list, i))
                    fn_7100146e60(static_cast<UnkSwitchObject*>(entry), 0);
            }
            self->count = 0;
        }
        self->state = 5;
        self->rounds = self->rounds - 1;
        if (self->rounds < 1) {
            SendMode(cls, 0xa0e3adfc96c07db9, 0xf4061ff25a2163d6, 1, mode_last, mask_last);
        } else {
            self->gunState = 0;
            SendMode(cls, 0x1d2e1272ac97bb00, 0xf4061ff25a2163d6, 1, mode_more, mask_more);
        }
        break;
    case 2:
        FollowPosition(self);
        fn_7100426de4(self, 1, 1.0f, self->tunables->field_0x10c, self->tunables->field_0x10c);
        break;
    case 3:
        if (self->gunState == 1) {
            self->timer = self->tunables->field_0x100 * 0.5f;
        } else if (self->timer < self->tunables->field_0x100) {
            if (self->timer > self->tunables->field_0x100 * 0.5f) {
                fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x3e52c28f7c89b5bdull, false);
            }
            self->timer = self->timer + dt;
        } else {
            self->state = 4;
            self->timer = 0.0f;
            SendMode(cls, 0xfd53502b1752e663, 0xf4061ff25a2163d6, 0, mode_wait, mask_wait);
            fn_7100426b54(reinterpret_cast<UnkChozoCommanderAttack*>(self), 0x705923660309e254ull, false);
        }
        break;
    case 1:
        if (self->timer < self->tunables->field_0xfc || self->gunState == 1) {
            self->timer = self->timer + dt;
            f32 ratio = self->timer / self->tunables->field_0xfc;
            f32 t = ratio > 0.0f ? (!(ratio >= 1.0f) ? ratio : 1.0f) : 0.0f;
            f32 value = self->tunables->field_0x10c;
            if (t < 1.0f) {
                f32 other = self->tunables->field_0x108;
                if (t < 0.0f)
                    value = other;
                else
                    value = value * t + other * (1.0f - t);
            }
            FollowPosition(self);
            fn_7100426de4(self, 0, dt, value, value);
        } else {
            UnkActor* owner = self->owner;
            self->timer = 0.0f;
            bool right = AsF32(self->field_0x64) >= owner->field_0x44;
            f32 dir = right ? 1.0f : -1.0f;
            if (Sign(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(owner->field_0x38)).m[2]) == Sign(dir)) {
                self->state = 3;
                SendMode(cls, 0xf261f65c993c5792, 0xf4061ff25a2163d6, 1, mode_laser, mask_laser);
            } else {
                self->state = 2;
                if (self->owner->field_0x298) {
                    UnkLaserQuery_l4469b4 query;
                    query.field_0x8 = dir;
                    query.field_0xc = 0;
                    query.field_0x10 = 0;
                    query.field_0x14 = 1;
                    fn_71006f4b0c(self->owner->field_0x298, &query, 0);
                }
                SendMode(cls, 0xb5ce19a18ce52788, 0xf4061ff25a2163d6, 1, mode_turn, mask_turn);
                fn_7100426de4(self, 1, 1.0f, self->tunables->field_0x10c, self->tunables->field_0x10c);
            }
        }
        break;
    }
done:
    fn_710042bb44(self, dt);
}
