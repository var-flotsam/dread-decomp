// CBombGun's unit (tools/tu_map.py): whether a bomb can be dropped (as src/game/CPowerBombGun/CPowerBombGun_CanFire_ovb0130.cpp):
// the base check (fn_7100857344), then the sub-area GUI cache's count for the bomb tweak track's id (or the
// id table's id at +0x980 when the owner's animation has no such track), less the Kraid fight's count
// (+0x149f0 of the Kraid AI the global behaviour-tree manager's actor reports), is above zero and the
// inventory has ITEM_WEAPON_BOMB.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBombGun.h"
#include "game/CInventoryComponent.h"
#include "game/CPrimaryGun.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2734.h"
#include "reflected/CCharClassTweakBombCharClassTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkInventory;
// As src/game/CMissileBaseGun/CMissileBaseGun_Ammo_ovb0103.cpp declares them.

static inline CGameBBPropID& Qid_ovb0266(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline UnkSubAreaGuiCache* GuiCache_ovb0266() {
    UnkSubAreaGuiCache* cache = g_unk_71727254f8;
    if (!cache) {
        cache = static_cast<UnkSubAreaGuiCache*>(AllocateObject(0x48, 0x3f));
        fn_710119d484(cache);
        g_unk_71727254f8 = cache;
    }
    return cache;
}

struct UnkBombGunOwner_b0266 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkBombGun_b0266 {
    u8 pad_0x0[0x18];
    UnkBombGunOwner_b0266* owner;  // 0x18
};

struct UnkKraidActor_b0266 {
    u8 pad_0x0[0x240];
    base::reflection::ReflectedObject* ai;  // 0x240
};

struct UnkKraidHolder_b0266 {
    u8 pad_0x0[0x10];
    UnkKraidActor_b0266* actor;  // 0x10
};

struct UnkKraidAI_b0266 {
    u8 pad_0x0[0x149f0];
    s32 field_0x149f0;  // 0x149f0
};

bool fn_7100830d38(UnkBombGun_b0266* self) {
    bool base_ok = fn_7100857344(self);
    UnkTrackQuery query;
    query.cls = fn_7100d2d1d8();
    query.result = nullptr;
    query.value = -1.0f;
    bool no_track = true;
    if (self->owner) {
        if (UnkAnimationComponent* animation = self->owner->animation) {
            fn_710117b08c(animation, &query);
            no_track = query.result == nullptr;
        }
    }
    UnkSubAreaGuiCache* cache = GuiCache_ovb0266();
    s32 count;
    if (!no_track)
        count = fn_710119db04(cache, &static_cast<CCharClassTweakBombCharClassTrack*>(query.result)->sCharClass);
    else
        count = fn_710119db04(cache, &GameManagerIdTable().field_0x980);
    if (!base_ok)
        return false;
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    if (UnkKraidHolder_b0266* holder = *reinterpret_cast<UnkKraidHolder_b0266**>(manager + 0x100)) {
        if (UnkKraidActor_b0266* actor = holder->actor) {
            if (base::reflection::ReflectedObject* ai = actor->ai) {
                if (fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005fac74()))
                    count = count - reinterpret_cast<UnkKraidAI_b0266*>(ai)->field_0x149f0;
            }
        }
    }
    if (count < 1)
        return false;
    UnkInventory* inventory = static_cast<UnkInventory*>(fn_7100df55e4(g_unk_7101d47310));
    if (!inventory)
        return false;
    return fn_71011428bc(inventory, Qid_ovb0266(g_unk_717275a4d8));
}
