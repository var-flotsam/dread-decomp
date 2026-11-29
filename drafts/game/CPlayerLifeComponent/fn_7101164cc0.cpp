#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/CGrabComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "base/UnkPooledStrId.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTUProperty.h"

extern const u64 g_unk_710164d068;
extern const u64 g_unk_710164d070;

// The part of the player's life component this function reads.
struct Unk0_7101164cc0 {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;  // 0x30
    u8 pad_0x38[0x1c];
    f32 field_0x54;  // 0x54
};

// Whether the inventory lacks the hyper suit (false without an inventory).
static inline bool LacksHyperSuit(UnkInventory* inventory) {
    if (!inventory)
        return false;
    UnkQualifiedId& id = ItemQualifiedId(g_unk_717275a418);
    if (id.id.data == &g_unk_7101d47108->empty)
        fn_7100ae9a10(&id, ItemSource(g_unk_717275a418), base::global::CStrId::Empty());
    return !fn_71011428bc(inventory, id);
}

void fn_7101164cc0(Unk0_7101164cc0* self) {
    bool show = LacksHyperSuit(static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310)));
    if (void* grab = self->field_0x30->field_0x260) {
        if (fn_710113d83c(grab))
            show = false;
    }
    if (show && self->field_0x54 <= 50.0f) {
        if (self->field_0x54 <= 25.0f) {
            fn_7100d7c94c(self->field_0x30, &g_unk_710164d068);
            fn_7100d7c828(self->field_0x30, &g_unk_710164d070, false);
        } else {
            fn_7100d7c94c(self->field_0x30, &g_unk_710164d070);
            fn_7100d7c828(self->field_0x30, &g_unk_710164d068, false);
        }
    } else {
        fn_7100d7c94c(self->field_0x30, &g_unk_710164d068);
        fn_7100d7c94c(self->field_0x30, &g_unk_710164d070);
    }
}
