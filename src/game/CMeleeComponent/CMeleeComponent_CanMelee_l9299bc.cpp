// CMeleeComponent's unit: whether a melee may start now (never in scenario "s004_testvisual04"); also
// refreshes the flag +0xa4 from the CCharClassIgnoreMeleeTrack of the owner's animation.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "types.h"

using base::global::CStrId;

struct UnkMove_b152;

struct UnkMeleePlayerPart_l9299bc {
    u8 pad_0x0[0x7e4];
    bool field_0x7e4;
};

struct UnkMeleeMove_l9299bc {
    u8 pad_0x0[0x51b0];
    bool field_0x51b0;
};

struct UnkMeleeState_l9299bc {
    u8 pad_0x0[0x2288];
    u32 field_0x2288;
};

struct UnkMeleePlayer_l9299bc {
    u8 pad_0x0[0x200];
    UnkMeleePlayerPart_l9299bc* field_0x200;
    UnkMeleeMove_l9299bc* field_0x208;
    UnkMeleeState_l9299bc* field_0x210;
};
static_assert(__builtin_offsetof(UnkMeleePlayer_l9299bc, field_0x210) == 0x210, "layout");

struct UnkMeleeComponent_l9299bc {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x9c - 0x38];
    f32 field_0x9c;
    u8 pad_0xa0[0x4];
    u8 field_0xa4;
};
static_assert(__builtin_offsetof(UnkMeleeComponent_l9299bc, field_0xa4) == 0xa4, "layout");

struct UnkMovementTunable_l9299bc {
    u8 pad_0x0[0x3b];
    bool field_0x3b;
};

struct UnkMeleeTunables_l9299bc {
    u8 pad_0x0[0x30];
    f32 field_0x30;
};
struct UnkEnergyWaveTunables_ovb22 {
    u8 pad_0x0[0x34];
    f32 field_0x34;
};
extern UnkEnergyWaveTunables_ovb22 g_unk_71726aeb90;
struct UnkMelee3_ovb0041;

struct UnkMeleeTrack_l9299bc {
    u8 pad_0x0[0x18];
    u8 field_0x18;
};

char* fn_71009ed4dc(char* weapon);
bool fn_71009e69c4(UnkMove_b152* self);
bool fn_7100df34c8(UnkGameManager* self, void* a, void* b, void* c, void* d, bool e, bool f);

static inline bool IsPlayerReady_l9299bc(UnkMeleePlayer_l9299bc* player) {
    if (player->field_0x208 &&
        !(reinterpret_cast<u64>(fn_71009ed4dc(reinterpret_cast<char*>(player->field_0x208))) & 1))
        return false;
    if (!player->field_0x208) {
        UnkMeleeState_l9299bc* state = player->field_0x210;
        if (!state || (state->field_0x2288 | 1) == 3)
            return false;
        if (!fn_7100df34c8(g_unk_7101d47310, nullptr, nullptr, nullptr, nullptr, false, false))
            return false;
    }
    return true;
}

bool fn_71009299bc(UnkMelee3_ovb0041* component) {
    UnkMeleeComponent_l9299bc* self = reinterpret_cast<UnkMeleeComponent_l9299bc*>(component);
    static CStrId s_scenario("s004_testvisual04", true);
    if (*fn_7100de9bf8(g_unk_7101d47310) == s_scenario)
        return false;
    UnkMeleePlayer_l9299bc* player =
        reinterpret_cast<UnkMeleePlayer_l9299bc*>(fn_7100dec788(g_unk_7101d47310));
    bool allowed = IsPlayerReady_l9299bc(player);
    if (allowed) {
        const UnkMovementTunable_l9299bc& tunable =
            reinterpret_cast<const UnkMovementTunable_l9299bc&>(g_unk_7172a03d80);
        allowed = tunable.field_0x3b || !player->field_0x200->field_0x7e4;
    }
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (allowed && animation)
        allowed = !fn_710117b348(animation, fn_7100d0ebf8());
    if (allowed) {
        UnkMeleeMove_l9299bc* move = player->field_0x208;
        if (!move || !move->field_0x51b0 || !fn_71009e69c4(reinterpret_cast<UnkMove_b152*>(move))) {
            const f32 now = g_unk_7101d47310->field_0x2444;
            return !(self->field_0x9c + reinterpret_cast<const UnkMeleeTunables_l9299bc&>(g_unk_71726aeb90).field_0x30 >
                     now);
        }
        self->field_0xa4 = 1;
    }
    if (animation) {
        UnkTrackQuery query = {fn_7100d0ebf8(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        if (query.result)
            self->field_0xa4 = reinterpret_cast<UnkMeleeTrack_l9299bc*>(query.result)->field_0x18;
    }
    return false;
}
