// CCharClassPlayTimelineEventByPlayerSuit (unit from tools/tu_map.py, the name from reflection): when
// all four timeline ids (+0x10 none, +0x18 varia, +0x20 gravity, +0x28 hyper) are set, the actor
// has a timeline component (+0x2e8) and the event's mode condition holds (fn_7100bc9f90), picks the
// id of the best suit the player's inventory holds (ITEM_*_SUIT amounts above zero; no id when
// there is no player or inventory) and sets it to the value of the track's action (+0x70), or to
// the mask of all timeline layers when there is no track or action.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

template <u32 Offset>
struct UnkModeCondition;
struct UnkModeActor;
bool fn_7100bc9f90(const UnkModeCondition<0x30>* self, UnkModeActor* actor);

struct UnkPlayer;
struct UnkInventory;

struct UnkPlayTimelineBySuitEvent_b60 {
    u8 unk_0x0[0x10];
    base::global::StringPoolEntry* ids[4];
};

struct UnkPlayTimelineBySuitTarget_b60 {
    UnkActor* actor;
    UnkTrack* track;
};

struct UnkSuitPlayer_b60 {
    u8 unk_0x0[0x270];
    UnkInventory* inventory;
};

struct UnkTrackActionValue_b60d {
    u8 unk_0x0[0x70];
    u32 value;
};

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId_b60(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

void CCharClassPlayTimelineEventByPlayerSuit_PlayTimelineOfBestOwnedSuit(UnkPlayTimelineBySuitEvent_b60* self, UnkPlayTimelineBySuitTarget_b60* target) {
    if (self->ids[0] == &g_string_pool->empty || self->ids[1] == &g_string_pool->empty ||
        self->ids[2] == &g_string_pool->empty || self->ids[3] == &g_string_pool->empty)
        return;
    UnkActor* actor = target->actor;
    if (!actor)
        return;
    auto* timeline = static_cast<UnkTimelineComponent*>(actor->field_0x2e8);
    if (!timeline)
        return;
    if (!fn_7100bc9f90(reinterpret_cast<const UnkModeCondition<0x30>*>(self),
                       reinterpret_cast<UnkModeActor*>(actor)))
        return;
    auto* player = reinterpret_cast<UnkSuitPlayer_b60*>(fn_7100dec788(g_unk_7101d47310));
    u64 key = static_cast<u64>(-1);
    if (player) {
        if (UnkInventory* inventory = player->inventory) {
            f32 varia = fn_7101142928(inventory, ItemId_b60(g_unk_717275a498));
            f32 gravity = fn_7101142928(inventory, ItemId_b60(g_unk_717275a458));
            f32 hyper = fn_7101142928(inventory, ItemId_b60(g_unk_717275a418));
            base::global::StringPoolEntry* const* id;
            if (hyper > 0.0f)
                id = &self->ids[3];
            else if (gravity > 0.0f)
                id = &self->ids[2];
            else if (varia > 0.0f)
                id = &self->ids[1];
            else
                id = &self->ids[0];
            key = (*id)->Key();
        }
    }
    const u32* value;
    if (target->track && fn_710070d500(target->track)) {
        value = &reinterpret_cast<UnkTrackActionValue_b60d*>(fn_710070d500(target->track))->value;
    } else {
        value = &base::global::timeline::AllLayers().bits;
        asm("" : "+r"(value));  // the original takes the static's address after its guard
    }
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = *value;
    fn_7100a2cb7c(timeline, &key, &mask.id, false, -1.0f);
}
