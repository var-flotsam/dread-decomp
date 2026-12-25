// UnkTU1176 unit (CCentralUnitComponent): drains the player's central unit energy items, then resets the
// owner's energy effects, sends its class a request and notifies the active ability and the owner's
// +0x2b0 component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1176.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkInventory;
struct UnkEnergyWaveFxComp_b49;

struct UnkDrainNotify_l7738c8;

struct UnkDrainPlayer_l7738c8 {
    u8 pad_0x0[0x220];
    void* field_0x220;
    UnkEnergyWaveFxComp_b49* fx;  // 0x228
    u8 pad_0x230[0x270 - 0x230];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x2b0 - 0x278];
    UnkDrainNotify_l7738c8* field_0x2b0;
};

struct UnkDrainAbility_l7738c8 {
    void** vtable;
    void vf_0xa0(bool flag) {
        reinterpret_cast<void (*)(UnkDrainAbility_l7738c8*, bool)>(vtable[0xa0 / 8])(this, flag);
    }
};

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId_l7738c8(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

void fn_71007738c8() {
    auto* player = reinterpret_cast<UnkDrainPlayer_l7738c8*>(fn_7100dec788(g_unk_7101d47310));
    if (player && player->inventory && fn_71011428bc(player->inventory, ItemId_l7738c8(g_unk_717275ac18))) {
        fn_71011406b4(player->inventory, ItemId_l7738c8(g_unk_717275ac18), 0, true, true, true, 0.0f);
        fn_71011406b4(player->inventory, ItemId_l7738c8(g_unk_717275ac58), 0, true, true, true, 0.0f);
    }
    auto* owner = reinterpret_cast<UnkDrainPlayer_l7738c8*>(fn_7100defcd4(g_unk_7101d47310));
    if (!owner)
        return;
    if (owner->fx) {
        fn_71011738f8(owner->fx, g_unk_710164aa98, 1);
        fn_71011738f8(owner->fx, g_unk_710164aaa0, 0);
    }
    if (void* target = owner->field_0x220) {
        base::reflection::UnkReflTypeIdArg value;
        value.id = 0x80;
        AnimTimeRef start;  // frame 2
        start.origin = kAnimTimeAbsolute;
        start.unit = kAnimTimeFrames;
        start.value = 2.0f;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        CAnimationComponent_SendActionToTrack(target, 0xa218d351a57ec697, 0x5d523009b8f43e5f, &value, &g_action_blend_time_default, &start, &mask);
    }
    static_cast<UnkDrainAbility_l7738c8*>(fn_7100df5460(g_unk_7101d47310))->vf_0xa0(true);
    if (owner->field_0x2b0)
        fn_710034ff84(owner->field_0x2b0, 2);
}
