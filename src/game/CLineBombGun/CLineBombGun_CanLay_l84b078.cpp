// CLineBombGun's unit (tools/tu_map.py unit 1307): whether a line bomb can be laid: the base check, the sub-area
// GUI cache's count for the tweak track's id, no live line bomb still settling, and ITEM_WEAPON_LINE_BOMB in the
// inventory.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBombGun.h"
#include "game/CBombMovement.h"
#include "game/CGun.h"
#include "game/CInventoryComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFanBombList_ovb0122.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2734.h"
#include "reflected/CCharClassTweakLineBombCharClassTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkInventory;

struct UnkLineBombMovement_l84b078 {
    u8 pad_0x0[0x488];
    bool field_0x488;
    u8 pad_0x489[0xf];
    f32 field_0x498;
};
static_assert(__builtin_offsetof(UnkLineBombMovement_l84b078, field_0x498) == 0x498, "layout");

struct UnkLineBombOwner_l84b078 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkLineBombGun_l84b078 {
    u8 pad_0x0[0x18];
    UnkLineBombOwner_l84b078* owner;  // 0x18
};

// The property's qualified id, built on first use.
static inline CGameBBPropID& Qid_l84b078(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline UnkSubAreaGuiCache* GuiCache_l84b078() {
    UnkSubAreaGuiCache* cache = g_unk_71727254f8;
    if (!cache) {
        cache = static_cast<UnkSubAreaGuiCache*>(AllocateObject(0x48, 0x3f));
        fn_710119d484(cache);
        g_unk_71727254f8 = cache;
    }
    return cache;
}

static inline bool HasItem_l84b078() {
    UnkInventory* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
    if (!inventory)
        return false;
    return fn_71011428bc(inventory, Qid_l84b078(g_unk_717275a7d8));
}

static inline UnkLineBombMovement_l84b078* AsLineBomb_l84b078(base::reflection::ReflectedObject* movement) {
    if (movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100aac8cc()))
        return reinterpret_cast<UnkLineBombMovement_l84b078*>(movement);
    return nullptr;
}

bool fn_710084b078(UnkLineBombGun_l84b078* self) {
    bool base_ok = fn_7100835a14(reinterpret_cast<UnkPrimaryGun_A4_b76*>(self));
    UnkTrackQuery query;
    query.cls = CCharClassTweakLineBombCharClassTrack::refl_GetClass();
    query.result = nullptr;
    query.value = -1.0f;
    bool no_track = true;
    if (self->owner) {
        if (UnkAnimationComponent* animation = self->owner->animation) {
            fn_710117b08c(animation, &query);
            no_track = query.result == nullptr;
        }
    }
    UnkSubAreaGuiCache* cache = GuiCache_l84b078();
    s32 count;
    if (!no_track)
        count = fn_710119db04(cache, &static_cast<CCharClassTweakLineBombCharClassTrack*>(query.result)->sCharClass);
    else
        count = fn_710119db04(cache, reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x0[0x1638]));
    bool counted = count > 0;

    bool allowed = base_ok && counted;
    if (allowed) {
        UnkFanBombList_ovb0122* list = fn_7100aa9ecc();
        UnkFanBombEntry_ovb0122** end = list->data + list->count;
        for (UnkFanBombEntry_ovb0122** it = list->data; it != end; ++it) {
            if (UnkFanBombEntry_ovb0122* entry = *it) {
                if (UnkLineBombMovement_l84b078* bomb = AsLineBomb_l84b078(entry->movement)) {
                    if (!bomb->field_0x488)
                        allowed = false;
                    else if (bomb->field_0x498 < 0.2f)
                        allowed = false;
                }
            }
        }
    }
    if (allowed)
        allowed = HasItem_l84b078();
    return allowed;
}
