// CPickableItemComponent's unit: the pickup message. Nothing happens for an item with no message. A tank (its
// kind at +0x170 contains "tank") whose item the player already has, by the id its name gives without "_MAX"
// and "_CURRENT" (else its own ids at +0x98 or +0xa0), shows the item's other message (+0x88); a life shard
// adds one to the player's shards and shows the message for the shard count. The component's slot 0x1a8 is
// told whether it was new and the message is shown.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/CPlaythrough.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkAmiiboCallback_laf0d38.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU0.h"
#include "game/UnkTU112.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StrIdBase;

void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);

f32 fn_7101142988(UnkInventory* inventory, const CGameBBPropID& item, f32 fallback);

struct UnkPickableItem_l9d0e28;

// What is called back when the message has been shown.
void fn_71009d45cc();

// The item's description.
struct UnkPickableInfo_l9d0e28 {
    u8 pad_0x0[0x60];
    CStrId message;           // 0x60
    CStrId shardMessages[4];  // 0x68: by the shard count
    CStrId ownedMessage;      // 0x88
};

struct UnkPickableItem_l9d0e28 {
    void** vtable;
    u8 pad_0x8[0x88];
    UnkPickableInfo_l9d0e28* info;  // 0x90
    CStrId itemId;                  // 0x98
    CStrId name;                    // 0xa0
    u8 pad_0xa8[0x81];
    bool checkTank;  // 0x129
    u8 pad_0x12a[0x46];
    CStrId kind;  // 0x170

    void vf_0x1a8(bool isNew) {
        reinterpret_cast<void (*)(UnkPickableItem_l9d0e28*, bool)>(vtable[0x1a8 / 8])(this, isNew);
    }
};
static_assert(__builtin_offsetof(UnkPickableItem_l9d0e28, kind) == 0x170, "item layout");

struct UnkPickableLife_l9d0e28 {
    u8 pad_0x0[0x318];
    f32 shards;  // 0x318
};

struct UnkPickablePlayer_l9d0e28 {
    u8 pad_0x0[0x1c0];
    UnkPickableLife_l9d0e28* life;  // 0x1c0
    u8 pad_0x1c8[0xa8];
    UnkInventory* inventory;  // 0x270
};

struct UnkPickableGuiHolder_l9d0e28 {
    u8 pad_0x0[0x10];
    UnkAmiiboMessages_laf0d38* messages;  // 0x10
};

struct UnkPickableGame_l9d0e28 {
    u8 pad_0x0[0x2258];
    UnkPickableGuiHolder_l9d0e28* holder;  // 0x2258
};

inline bool IsEmpty_71009d0e28(const CStrId& id) { return id.data == &g_string_pool->empty; }

// The id's string, counting the read.
static inline const CRntString& StringOf_71009d0e28(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Whether the id's text contains `part` (an empty id contains nothing).
static inline bool Contains_71009d0e28(CStrId id, const char* part) {
    if (IsEmpty_71009d0e28(id)) {
        ++g_string_pool->empty.reads;
        return false;
    }
    return CRntString_Contains(&StringOf_71009d0e28(id), part);
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId_71009d0e28(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

// Whether the player has the item `id` names.
static inline bool Has_71009d0e28(UnkInventory* inventory, const CStrId& id) {
    alignas(UnkStrIdHandle) char storage[sizeof(UnkStrIdHandle)];
    UnkStrIdHandle& h = *reinterpret_cast<UnkStrIdHandle*>(storage);
    fn_7100ae986c(&h, id);
    bool has = fn_71011428bc(inventory, reinterpret_cast<const CGameBBPropID&>(h));
    h.id.~CStrId();
    return has;
}

void fn_71009d0e28(UnkPickableItem_l9d0e28* self) {
    if (IsEmpty_71009d0e28(self->info->message))
        return;
    auto* player = reinterpret_cast<UnkPickablePlayer_l9d0e28*>(fn_7100dec788(g_unk_7101d47310));
    CStrId message = self->info->message;
    bool isNew = true;
    if (self->checkTank && Contains_71009d0e28(self->kind, "tank")) {
        if (UnkInventory* inventory = player->inventory) {
            UnkTunableLine line(StringOf_71009d0e28(self->name));
            line = ReplaceAllSubstrings(line.Str(), "_MAX", g_empty_text);
            line = ReplaceAllSubstrings(line.Str(), "_CURRENT", g_empty_text);
            // The id the name gives, built in place and destroyed by hand.
            alignas(CStrId) char storage[sizeof(CStrId)];
            CStrId_ConstructFromRntString(reinterpret_cast<StrIdBase*>(storage), *line.Str(), true);
            CStrId& id = *reinterpret_cast<CStrId*>(storage);
            if (!fn_7100ae09a4(g_unk_71726ad550, id)) {
                id = self->itemId;
                if (IsEmpty_71009d0e28(id))
                    id = self->name;
            }
            if (!IsEmpty_71009d0e28(id) && !Has_71009d0e28(inventory, id)) {
                message = self->info->ownedMessage;
                isNew = false;
            }
            id.~CStrId();
        }
    }
    if (self->itemId == CStrId("fLifeShards", true)) {
        if (UnkInventory* inventory = player->inventory) {
            f32 shards = fn_7101142988(inventory, ItemId_71009d0e28(g_unk_717275a0d8), 0.0f) + 1.0f;
            fn_7101142a28(inventory, ItemId_71009d0e28(g_unk_717275a0d8), shards, true, true, true, 0.0f);
        }
        if (UnkPickableLife_l9d0e28* life = player->life) {
            switch ((static_cast<s32>(life->shards) + 1) % 4) {
            case 0:
                message = self->info->shardMessages[3];
                break;
            case 1:
                message = self->info->shardMessages[0];
                break;
            case 2:
                message = self->info->shardMessages[1];
                break;
            case 3:
                message = self->info->shardMessages[2];
                break;
            }
        }
    }
    self->vf_0x1a8(isNew);
    auto* game = reinterpret_cast<UnkPickableGame_l9d0e28*>(g_unk_7101d47310);
    UnkAmiiboMessages_laf0d38* messages = game->holder ? game->holder->messages : nullptr;
    fn_7100b5fd9c(messages, message,
                  UnkAmiiboCallback_laf0d38(reinterpret_cast<UnkAmiiboComposition_laf0d38*>(self),
                                            reinterpret_cast<void (*)(UnkAmiiboComposition_laf0d38*)>(fn_71009d45cc)),
                  false, false);
}
