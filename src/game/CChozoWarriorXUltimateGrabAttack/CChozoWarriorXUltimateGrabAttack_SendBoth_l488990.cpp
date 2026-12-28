// CChozoWarriorXUltimateGrabAttack's unit: sends the value (0 for -1) under the hashes of an event kind to the
// owner's character class and then to the player's. Returns whether both applied.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkEffect;
struct UnkInventory;

__attribute__((visibility("hidden"))) extern const u64 g_unk_7101649920[];  // the owner's hash per kind
__attribute__((visibility("hidden"))) extern const u64 g_unk_71016498b8[];  // the player's hash per kind

struct UnkUltGrabManagerOwner_l488990 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;  // 0x270
};

struct UnkUltGrabTarget_l488990 {
    u8 pad_0x0[0x220];
    void* character;  // 0x220
};

struct UnkUltGrabValue_l488990 {
    u64 field_0x0;
    f32 value;
};

struct UnkUltGrab_l488990 {
    u8 pad_0x0[0x8];
    UnkUltGrabTarget_l488990* owner;  // 0x8
    u8 pad_0x10[0x121];
    bool field_0x131;
};
static_assert(__builtin_offsetof(UnkUltGrab_l488990, field_0x131) == 0x131, "layout");

static inline const CGameBBPropID& GetQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline bool HasMetroidnization() {
    UnkInventory* inventory =
        reinterpret_cast<UnkUltGrabManagerOwner_l488990*>(fn_7100defcd4(g_unk_7101d47310))->inventory;
    return inventory && fn_71011428bc(inventory, GetQualifiedId(g_unk_717275ab18));
}

// The owner's hash for a kind; false for the kinds it does not take.
static inline bool OwnerHash(s32 kind, u64& hash) {
    if (kind == 12 && HasMetroidnization()) {
        hash = 0x3490d5d956677171;
        return true;
    }
    if ((0x427ull >> kind) & 1)
        return false;
    hash = g_unk_7101649920[kind];
    return true;
}

// The player's hash for a kind; false for kinds 0 to 2.
static inline bool PlayerHash(const UnkUltGrab_l488990* self, s32 kind, u64& hash) {
    switch (kind) {
    case 12:
        if (HasMetroidnization()) {
            hash = 0xacfdc97860b564f3;
            return true;
        }
        break;
    case 11:
        if (self->field_0x131) {
            hash = 0x002efb08d3eb1224;
            return true;
        }
        break;
    case 6:
        if (self->field_0x131) {
            hash = 0x76481b88c94277ac;
            return true;
        }
        break;
    default:
        if (static_cast<u32>(kind) < 3)
            return false;
        hash = g_unk_71016498b8[kind];
        return true;
    }
    hash = g_unk_71016498b8[kind];
    return true;
}

bool fn_7100488990(UnkEffect* effect, u32 id, f32 time) {
    UnkUltGrab_l488990* self = reinterpret_cast<UnkUltGrab_l488990*>(effect);
    u64 owner_hash;
    if (!OwnerHash(id, owner_hash))
        return false;
    u64 player_hash;
    if (!PlayerHash(self, id, player_hash))
        return false;

    void* owner_target = self->owner->character;
    void* player_target =
        reinterpret_cast<UnkUltGrabTarget_l488990*>(fn_7100dec788(g_unk_7101d47310))->character;
    UnkUltGrabValue_l488990 param = {0, time != -1.0f ? time : 0.0f};

    const u64 track = 0xf4061ff25a2163d6;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 10;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    if (!CAnimationComponent_SendActionToTrack(owner_target, owner_hash, track, &mode, &g_action_blend_time_zero, &param,
                                               &mask))
        return false;

    base::reflection::UnkReflTypeIdArg player_mode;
    player_mode.id = 10;
    base::reflection::UnkReflTypeIdArg player_mask;
    player_mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(player_target, player_hash, track, &player_mode,
                                                 &g_action_blend_time_zero, &param, &player_mask);
}
