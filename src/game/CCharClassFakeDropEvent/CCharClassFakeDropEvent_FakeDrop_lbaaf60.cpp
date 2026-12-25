// CCharClassFakeDropEvent unit: gives the player a fake drop, adding scaled missile ammo to the inventory and
// healing the life component, then refreshes the missile gun.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCharClassFakeDropEvent.h"
#include "game/CInventoryComponent.h"
#include "game/CLifeComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/CMissileBaseGun.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkDroppableTunable.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkPlayerLifeTunable.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkFakeDrop_lbaaf60 {
    u8 pad_0x0[0xc];
    s32 life;      // 0xc
    s32 missiles;  // 0x10
};

struct UnkFakeDropPlayer_lbaaf60 {
    u8 pad_0x0[0x1b8];
    void* life;  // 0x1b8
    u8 pad_0x1c0[0xb0];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x30];
    void* guns_owner;  // 0x2a8
};

static inline const CGameBBPropID& ItemId_lbaaf60(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

void fn_7100baaf60(UnkFakeDrop_lbaaf60* self) {
    UnkFakeDropPlayer_lbaaf60* player = reinterpret_cast<UnkFakeDropPlayer_lbaaf60*>(fn_7100dec788(g_unk_7101d47310));
    if ((player != nullptr) & (self->missiles >= 1)) {
        if (UnkInventory* inventory = player->inventory) {
            f32 amount = g_tunable_droppable_billboard.fMissileAmount;
            amount = fn_7100dffc58(g_unk_7101d47310) == 3 ? amount * g_tunable_player_life_component.fEasyModeDropAmountFactor_Missile : amount;
            f32 current = fn_7101142928(inventory, ItemId_lbaaf60(g_unk_717275a1d8));
            f32 scaled = amount * (f32)self->missiles;
            f32 whole = scaled > 0 ? __builtin_ceilf(scaled) : __builtin_floorf(scaled);
            f32 total = current + whole;
            f32 max = fn_7101142928(inventory, ItemId_lbaaf60(g_unk_717275a218));
            f32 clamped = total >= max ? max : total;
            f32 value = 0.0f;
            if (!(total <= 0.0f))
                value = clamped;
            fn_7101142a28(inventory, ItemId_lbaaf60(g_unk_717275a1d8), true, true, true, value, 0.0f);
            void* gun = fn_7100bab1e8(player->guns_owner, &GameManagerIdTable().field_0x4c0);
            if (gun)
                fn_710084f8c4(gun);
        }
    }
    if ((player != nullptr) & (self->life >= 1)) {
        if (void* life = player->life) {
            f32 amount = g_tunable_droppable_billboard.fLifeAmount;
            amount = fn_7100dffc58(g_unk_7101d47310) == 3 ? amount * g_tunable_player_life_component.fEasyModeDropAmountFactor_Life : amount;
            f32 scaled = amount * (f32)self->life;
            f32 whole = scaled > 0 ? __builtin_ceilf(scaled) : __builtin_floorf(scaled);
            fn_7101160348(life, whole);
        }
    }
}
