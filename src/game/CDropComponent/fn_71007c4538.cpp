#include "types.h"
#include "base/UnkAtExit.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CDropComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "base/UnkPooledStrId.h"
#include "game/UnkDroppableTunable.h"
#include "game/UnkTUProperty.h"

struct UnkDrop_b46a2;
struct UnkDropActor_b46a2;
void fn_71007c46b4(UnkDrop_b46a2* self, UnkDropActor_b46a2* actor, UnkInventory* inventory);

// The part of the object this function reads: the owner actor and a factor far into it.
struct UnkDrop_71007c4538 {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;  // 0x30
    u8 pad_0x38[0x146fc];
    f32 field_0x14734;  // 0x14734
};

// The drop component's tunable (g_unk_717271b668): the factor read here.
struct UnkDropTunable_71007c4538 : UnkTunable {
    u8 pad_0x8[0x34];
    f32 field_0x3c;  // 0x3c
};

// The item's qualified id, built on first use.
static inline const UnkQualifiedId& ItemBuiltQualifiedId(UnkPropertyEx<>& item) {
    UnkQualifiedId& id = ItemQualifiedId(item);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(item), base::global::CStrId::Empty());
    return id;
}

void fn_71007c4538(UnkDrop_71007c4538* self) {
    if (!self->field_0x30)
        return;
    UnkActor* actor = fn_7100d7c990(self->field_0x30);
    if (!actor)
        return;
    UnkInventory* inventory = actor->field_0x270;
    if (!inventory)
        return;
    // ITEM_WEAPON_POWER_BOMB
    if (!fn_71011428bc(inventory, ItemBuiltQualifiedId(g_unk_717275a818)))
        return;
    // ITEM_WEAPON_POWER_BOMB_CURRENT and ITEM_WEAPON_POWER_BOMB_MAX
    f32 current = fn_7101142928(inventory, ItemBuiltQualifiedId(g_unk_717275a258));
    f32 max = fn_7101142928(inventory, ItemBuiltQualifiedId(g_unk_717275a298));
    if (current == 0.0f) {
        fn_71007c46b4(reinterpret_cast<UnkDrop_b46a2*>(self), reinterpret_cast<UnkDropActor_b46a2*>(actor), inventory);
        return;
    }
    if (current >= max)
        self->field_0x14734 = self->field_0x14734 * static_cast<UnkDropTunable_71007c4538&>(g_unk_717271b668).field_0x3c;
}
