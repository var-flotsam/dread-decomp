// Unit 1102 (CXParasiteAIComponent hint): what the player gets for absorbing this X. A core X reports to its
// core; any other gives life, missiles or power bombs by its color (field_0x14724), less in easy mode's scale,
// except what the smart object the player is in blocks. Then the X's actor is removed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/CLifeComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkPlayerLifeTunable.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game/UnkXParasiteAI.h"
#include "types.h"

struct UnkCoreXAI_l4db05c;
void fn_71004db05c(UnkCoreXAI_l4db05c* self);
void* fn_71006eb2cc(void* h);
void* fn_71006eb3a8(void* h);

// The X's color, which decides what it gives.
enum UnkXColor_l6eac5c : u32 {
    X_YELLOW = 0,
    X_GREEN = 1,
    X_RED = 2,
    X_ORANGE = 3,
    X_UNK_4 = 4,  // gives what a red one does
};

struct UnkCoreLink_l6eac5c {
    u8 pad_0x0[0x10];
    UnkCoreXAI_l4db05c* core;  // 0x10
};

struct UnkSmartHolder_l6eac5c {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};
struct UnkSmartObject_l6eac5c {
    u8 pad_0x0[0xb0];
    UnkSmartHolder_l6eac5c* holder;  // 0xb0
};
struct UnkUsedLink_l6eac5c {
    u8 pad_0x0[0x10];
    void* owner;  // 0x10
};
struct UnkMovement_l6eac5c {
    u8 pad_0x0[0x7e8];
    UnkUsedLink_l6eac5c* used;  // 0x7e8
    u8 pad_0x7f0[0x2d08 - 0x7f0];
    u64 mode;  // 0x2d08
};
struct UnkLife_l6eac5c {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};
struct UnkAbsorber_l6eac5c {
    u8 pad_0x0[0x1b8];
    UnkLife_l6eac5c* life;  // 0x1b8
    u8 pad_0x1c0[0x208 - 0x1c0];
    UnkMovement_l6eac5c* movement;  // 0x208
    u8 pad_0x210[0x270 - 0x210];
    UnkInventory* inventory;  // 0x270
};

static inline UnkAbsorber_l6eac5c* Player_l6eac5c() {
    return reinterpret_cast<UnkAbsorber_l6eac5c*>(fn_7100dec788(g_unk_7101d47310));
}

// The object the player's smart object holds, or null.
static inline void* HeldObject_l6eac5c(UnkAbsorber_l6eac5c* player) {
    if (!player)
        return nullptr;
    UnkMovement_l6eac5c* movement = player->movement;
    if (!movement)
        return nullptr;
    UnkUsedLink_l6eac5c* used = movement->used;
    if (!used)
        return nullptr;
    if ((movement->mode == 0) | (used->owner == nullptr))
        return nullptr;
    auto* smart = static_cast<UnkSmartObject_l6eac5c*>(fn_71006eb114(used->owner));
    if (!smart)
        return nullptr;
    if (!smart->holder)
        return nullptr;
    return smart->holder->object;
}

static inline bool IsEasyMode_l6eac5c() {
    return fn_7100dffc58(g_unk_7101d47310) == 3;
}

static inline f32 RoundAway_l6eac5c(f32 value) {
    return value > 0.0f ? __builtin_ceilf(value) : __builtin_floorf(value);
}

static inline const CGameBBPropID& ItemId_l6eac5c(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline void GiveLife_l6eac5c(UnkAbsorber_l6eac5c* target, f32 amount) {
    UnkLife_l6eac5c* life = target->life;
    if (life && life->state != 2)
        fn_7101160348(life, RoundAway_l6eac5c(amount));
}

// Adds an amount of an item to the player's, up to its maximum.
static inline void GiveItem_l6eac5c(f32 amount, const CGameBBPropID& current_id, const CGameBBPropID& max_id) {
    if (UnkAbsorber_l6eac5c* player = Player_l6eac5c()) {
        if (UnkInventory* inventory = player->inventory) {
            f32 total = amount + fn_7101142928(inventory, current_id);
            f32 max = fn_7101142928(inventory, max_id);
            f32 clamped = total >= max ? max : total;
            f32 value = 0.0f;
            if (!(total <= 0.0f))
                value = clamped;
            fn_7101142a28(inventory, current_id, value, true, true, true, 0.0f);
        }
    }
}

void fn_71006eac5c(char* p) {
    UnkXParasiteAI* self = reinterpret_cast<UnkXParasiteAI*>(p);
    auto* link = reinterpret_cast<UnkCoreLink_l6eac5c*>(self->field_0x146d0);
    if (link && link->core) {
        fn_71004db05c(link->core);
    } else {
        bool no_power_bombs = false;
        bool no_life = false;
        bool no_missiles = false;
        if (void* held = HeldObject_l6eac5c(Player_l6eac5c())) {
            if (fn_71006eb1f0(held)) {
                no_life = true;
                no_missiles = true;
                no_power_bombs = true;
            } else {
                no_life = fn_71006eb2cc(held) != nullptr;
                no_missiles = fn_71006eb3a8(held) != nullptr;
            }
        }
        if (auto* target = reinterpret_cast<UnkAbsorber_l6eac5c*>(fn_7100d7c990(self->owner))) {
            switch (self->field_0x14724) {
            case X_RED:
            case X_UNK_4: {
                f32 missiles = 50.0f;
                f32 life = 500.0f;
                f32 power_bombs = 10.0f;
                if (IsEasyMode_l6eac5c()) {
                    f32 power_bomb_factor = g_tunable_player_life_component.fEasyModeDropAmountFactor_XRedPowerBomb;
                    f32 missile_factor = g_tunable_player_life_component.fEasyModeDropAmountFactor_XRedMissile;
                    f32 life_factor = g_tunable_player_life_component.fEasyModeDropAmountFactor_XRedLife;
                    power_bombs *= power_bomb_factor;
                    missiles *= missile_factor;
                    life *= life_factor;
                }
                if (!no_life)
                    GiveLife_l6eac5c(target, life);
                // The two flags are the wrong way round here, as in the original.
                if (!no_missiles)
                    GiveItem_l6eac5c(RoundAway_l6eac5c(power_bombs), ItemId_l6eac5c(g_unk_717275a258), ItemId_l6eac5c(g_unk_717275a298));
                if (!no_power_bombs)
                    GiveItem_l6eac5c(RoundAway_l6eac5c(missiles), ItemId_l6eac5c(g_unk_717275a1d8), ItemId_l6eac5c(g_unk_717275a218));
                break;
            }
            case X_YELLOW:
                if (!no_life) {
                    UnkLife_l6eac5c* life = target->life;
                    if (life && life->state != 2) {
                        f32 amount = 40.0f;
                        if (IsEasyMode_l6eac5c())
                            amount *= g_tunable_player_life_component.fEasyModeDropAmountFactor_XYellowLife;
                        fn_7101160348(life, RoundAway_l6eac5c(amount));
                    }
                }
                break;
            case X_GREEN:
                if (!no_missiles) {
                    f32 amount = 5.0f;
                    if (IsEasyMode_l6eac5c())
                        amount *= g_tunable_player_life_component.fEasyModeDropAmountFactor_XGreenMissile;
                    GiveItem_l6eac5c(RoundAway_l6eac5c(amount), ItemId_l6eac5c(g_unk_717275a1d8), ItemId_l6eac5c(g_unk_717275a218));
                }
                break;
            case X_ORANGE:
                if (!no_power_bombs) {
                    f32 amount = 3.0f;
                    if (IsEasyMode_l6eac5c())
                        amount *= g_tunable_player_life_component.fEasyModeDropAmountFactor_XOrangePowerBomb;
                    GiveItem_l6eac5c(RoundAway_l6eac5c(amount), ItemId_l6eac5c(g_unk_717275a258), ItemId_l6eac5c(g_unk_717275a298));
                }
                break;
            }
        }
    }
    fn_7100232c68(self->owner);
}
