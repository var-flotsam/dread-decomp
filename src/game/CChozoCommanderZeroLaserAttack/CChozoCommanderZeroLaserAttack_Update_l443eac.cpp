// CChozoCommanderZeroLaserAttack unit (tools/tu_map.py unit 659): the attack's update. After the base
// update, steps the timer at +0x58 and runs the state at +0x90: aim (0), charge (1, stretched when the
// player's power bomb is active) and fire (2).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CChozoCommanderBeamBurstAttack.h"
#include "game/CChozoCommanderZeroLaserAttack.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1730.h"
#include "game_s2/UnkChozoCommanderAttack.h"
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkStruct_710083e9d4;
struct UnkItem_710083e9d4;

struct UnkZeroLaserTunable_l443eac {
    u8 pad_0x0[0xf8];
    f32 field_0xf8;   // earliest time to fire
    f32 field_0xfc;   // latest time to fire
    f32 field_0x100;  // charge time
    f32 field_0x104;  // fire time
    u8 pad_0x108[0x8];
    f32 field_0x110;  // height tolerance
};

struct UnkZeroLaserAttack_l443eac : UnkChozoCommanderAttack {
    u8 pad_0x10[0x40];
    UnkZeroLaserTunable_l443eac* tunable;  // 0x50
    f32 timer;                             // 0x58
    u8 pad_0x5c[0x4];
    f32 charge_time;                       // 0x60
    u8 pad_0x64[0x4];
    u8 switches[0x8];                      // 0x68
    u32 switch_count;                      // 0x70
    u8 pad_0x74[0x1c];
    s32 state;                             // 0x90
    f32 target_y;                          // 0x94
};
static_assert(__builtin_offsetof(UnkZeroLaserAttack_l443eac, state) == 0x90, "layout");

struct UnkZeroLaserGun_l443eac : base::reflection::ReflectedObject {
    bool vf_0x60() {
        return reinterpret_cast<bool (*)(UnkZeroLaserGun_l443eac*)>((*reinterpret_cast<void***>(this))[0x60 / 8])(this);
    }
};

struct UnkZeroLaserPlayer_l443eac {
    u8 pad_0x0[0x2a8];
    UnkStruct_710083e9d4* guns;  // 0x2a8
};

struct UnkZeroLaserPlayerLink_l443eac {
    u8 pad_0x0[0x10];
    UnkZeroLaserPlayer_l443eac* player;
};

struct UnkZeroLaserAttack_b47;
struct UnkBurstStart_ovb0135;

void fn_710044450c(UnkZeroLaserAttack_l443eac* self);
extern __attribute__((visibility("hidden"))) base::global::CStrId g_unk_71726c8ad0;

static inline const u64* PowerBombId() {
    return reinterpret_cast<const u64*>(&GameManagerIdTable().field_0x4c8);
}

// CLEANUP(steering): offset-form: the game manager's player link at +0x29a0, read at its offset
static inline bool PowerBombActive() {
    auto* link = *reinterpret_cast<UnkZeroLaserPlayerLink_l443eac**>(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x29a0);
    if (!link || !link->player || !link->player->guns)
        return false;
    auto* gun = reinterpret_cast<UnkZeroLaserGun_l443eac*>(fn_710083e9d4(link->player->guns, PowerBombId(), false));
    if (!gun || !fn_710009d50c(gun->refl_GetDynamicClass(), fn_71008556fc()))
        return false;
    return gun->vf_0x60();
}

// CLEANUP(steering): offset-form: PowerBombActive's read of the game manager's player link
void fn_7100443eac(UnkZeroLaserAttack_l443eac* self, f32 dt) {
    fn_7100424b5c(self, dt);
    UnkActor* owner = self->field_0x8;
    void* animation = owner->field_0x220;
    if (!animation)
        return;
    switch (self->state) {
    case 0: {
        self->timer += dt;
        UnkZeroLaserTunable_l443eac* tunable = self->tunable;
        if ((self->timer >= tunable->field_0xf8 &&
             fabsf(self->target_y - owner->field_0x44) < tunable->field_0x110) ||
            self->timer >= tunable->field_0xfc) {
            fn_7100444378(reinterpret_cast<UnkZeroLaserAttack_b47*>(self));
            return;
        }
        fn_710044450c(self);
        fn_7100426de4(reinterpret_cast<UnkBurstStart_ovb0135*>(self), dt, 3.14159265f, 3.14159265f, false);
        return;
    }
    case 1:
        self->timer += dt;
        base::reflection::UnkReflTypeIdArg fire_mode;
        base::reflection::UnkReflTypeIdArg fire_mask;
        if (self->charge_time == self->tunable->field_0x100 && PowerBombActive())
            self->charge_time = self->tunable->field_0x100 + 0.5f;
        if (self->timer > self->charge_time * 0.5f)
            fn_7100426b54(self, 0x3e52c28f7c89b5bdull, false);
        if (self->timer >= self->charge_time) {
            self->state = 2;
            fn_7100426b54(self, 0x705923660309e254ull, false);
            fire_mode.id = 1;
            fire_mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x58f1b9e563ecb0d4ull, 0xf4061ff25a2163d6ull, &fire_mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &fire_mask);
            self->timer = 0.0f;
        }
        break;
    case 2:
        self->timer += dt;
        base::reflection::UnkReflTypeIdArg done_mode;
        base::reflection::UnkReflTypeIdArg done_mask;
        if (!(self->timer >= self->tunable->field_0x104))
            break;
        done_mode.id = 1;
        done_mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(animation, 0xb2b8083b594484caull, 0xf4061ff25a2163d6ull, &done_mode,
                                              &g_action_blend_time_default, &g_anim_time_ref_start, &done_mask);
        UnkCollisionContainer* collision = self->field_0x8->field_0x2a0;
        if (collision) {
            if (fn_71008640a4(collision, &g_unk_71726c8ad0))
                fn_7100863a8c(collision, &g_unk_71726c8ad0);
        }
        if (self->field_0x8->field_0x280) {
            for (u32 i = 0; i < self->switch_count; ++i) {
                if (void* entry = *fn_7100443d5c(self->switches, i))
                    fn_7100146e60(static_cast<UnkSwitchObject*>(entry), false);
            }
            self->switch_count = 0;
        }
        break;
    }
}
