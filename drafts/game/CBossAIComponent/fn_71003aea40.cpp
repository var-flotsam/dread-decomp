// CBossAIComponent unit: the boss's defeat step. After the base step it notes the current area in the visited
// counters, hands the game manager "<name>_Fake_Boss_Defeated" or "<name>_Boss_Defeated", restores the team,
// music and player state, and reports the area and the inventory as records. Names and layouts are placeholders.
#include <cstdio>
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/CProgressStatsManager/CTunableProgressStatManager.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU57.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkCounters_b0166;
struct UnkSelf_3afca0;
struct UnkRenderItemPair_b64a2;
struct UnkInventory_7101147868;
struct UnkTeamManager;
struct UnkWeakTarget;

s64 fn_71003af37c(UnkBossAIComponent* self, CStrId id, bool flag);
void fn_71003af880(CRntVector<UnkRecord_7101147868>* self, UnkRecord_7101147868&& value);
void fn_7101148b6c(UnkInventory_7101147868* self, CRntVector<UnkRecord_7101147868>* records);
void CInventoryComponent_AppendSamusInventoryRecord(UnkInventory_7101147868* self,
                                                    CRntVector<UnkRecord_7101147868>* records);
void CBossAIComponent_DispatchInventoryItemOnKilled(UnkSelf_3afca0* self);
void fn_710035d558(UnkRenderItemPair_b64a2* self);
void fn_71011a7730(UnkTeamManager* self, UnkWeakTarget* target);

struct UnkReportSettings_l3aea40;
void fn_7100ec4454(UnkReportSettings_l3aea40* self, bool flag, CStrId a, CStrId b,
                   CRntVector<UnkRecord_7101147868>* records);

extern CStrId g_unk_71726bc5a8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726bc5b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726bc5b8 __attribute__((visibility("hidden")));
extern u8 g_unk_71726bc5a0[] __attribute__((visibility("hidden")));

struct UnkReportSettings_l3aea40 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool enabled = true;
};

struct UnkBossOwner_l3aea40 {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct UnkBossFlags_l3aea40 {
    u8 pad_0x0[0x50c];
    bool field_0x50c;
    u8 pad_0x50d[2];
    bool field_0x50f;
    u8 pad_0x510;
    bool field_0x511;
    bool field_0x512;
    u8 pad_0x513[0xe];
    bool field_0x521;
    bool field_0x522;
};

struct UnkBossAI_l3aea40 {
    u8 pad_0x0[0x30];
    UnkBossOwner_l3aea40* owner;
    u8 pad_0x38[0x147e8 - 0x38];
    bool field_0x147e8;
    u8 pad_0x147e9[0x148f0 - 0x147e9];
    u8 life_bar[0x18];  // 0x148f0
    UnkBossFlags_l3aea40* flags;  // 0x14908

    UnkRenderItemPair_b64a2* LifeBar() { return reinterpret_cast<UnkRenderItemPair_b64a2*>(life_bar); }
};
static_assert(__builtin_offsetof(UnkBossAI_l3aea40, flags) == 0x14908, "layout");

struct UnkAmmoFlag_l3aea40 {
    u8 pad_0x0[0x6c];
    bool field_0x6c;
};

struct UnkPlayer_l3aea40 {
    u8 pad_0x0[0x1b8];
    UnkAmmoFlag_l3aea40* field_0x1b8;
    u8 pad_0x1c0[0x18];
    UnkInputComponent* field_0x1d8;
    u8 pad_0x1e0[0x270 - 0x1e0];
    UnkInventory_7101147868* field_0x270;
    u8 pad_0x278[0x2a8 - 0x278];
    char* field_0x2a8;
};

static inline UnkPlayer_l3aea40* Player() {
    return reinterpret_cast<UnkPlayer_l3aea40*>(fn_7100dec788(g_unk_7101d47310));
}

// The id's whole string, counting the read.
static inline const CRntString& StringOf(StringPoolEntry* const& id) {
    ++id->reads;
    return id->String();
}

static inline u8* Counters() {
    u8* t = g_unk_71726bc558;
    if (!t) {
        t = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(t);
        g_unk_71726bc558 = t;
    }
    return t;
}

static inline void MarkVisited(u8* counters, const char* name) {
    CStrId id(name, true);
    fn_7100ec78e8(reinterpret_cast<UnkCounters_b0166*>(counters), &id);
}

static inline void* SetupManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return manager;
}

static inline void* MusicManager() {
    void* instance = g_unk_71726bc560;
    if (!instance) {
        instance = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(instance);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(instance);
    }
    return instance;
}

void fn_71003aea40(UnkBossAIComponent* base, void* arg) {
    UnkBossAI_l3aea40* self = reinterpret_cast<UnkBossAI_l3aea40*>(base);
    fn_710110cca4(base, arg);
    const CStrId* area = fn_7100de9bf8(g_unk_7101d47310);
    s64 stage = fn_71003af37c(base, *area, false);
    if (stage != -1) {
        switch (stage) {
        case 0xc:
            MarkVisited(Counters(), "s070_basesanc#ChozoRobotSoldiers");
            break;
        case 0xd:
            MarkVisited(Counters(), "s040_aqua#ChozoRobotSoldiers");
            break;
        default:
            u8* counters = Counters();
            CRntString prefix = CRntString_ConcatCString(&StringOf(area->data), "#");
            CRntString key = CRntString_Concat(&prefix, &StringOf(self->owner->name.data));
            CStrId id(key, true);
            fn_7100ec78e8(reinterpret_cast<UnkCounters_b0166*>(counters), &id);
            break;
        }
    }

    if (self->flags->field_0x50c) {
        char name[128];
        sprintf(name, "%s%s", self->owner->name.Text(), "_Fake_Boss_Defeated");
        CStrId id(name, true);
        fn_7100eea3fc(SetupManager(), &id, false, false);
        return;
    }

    if (!self->flags->field_0x50f) {
        char* team = g_unk_71726b2398;
        if (!team) {
            team = static_cast<char*>(AllocateObject(0x108, 0x3f));
            fn_71011a664c(team);
            g_unk_71726b2398 = team;
        }
        fn_71011a7730(reinterpret_cast<UnkTeamManager*>(team), nullptr);
    }

    if (self->field_0x147e8)
        fn_7100fdb9e0(reinterpret_cast<UnkMgr_0xf18*>(MusicManager()), 6, 0, -1.0f, 0.5f);

    if (UnkPlayer_l3aea40* player = Player()) {
        if (self->flags->field_0x511 && player->field_0x1d8) {
            fn_7100872460(player->field_0x1d8, true, false, g_unk_71726bc5a0);
            if (Player()) {
                if (char* gun = Player()->field_0x2a8)
                    fn_7100839b00(gun, false);
            }
        }
        if (self->flags->field_0x512 && player->field_0x1b8)
            player->field_0x1b8->field_0x6c = true;

        s64 index = fn_71003af37c(base, *fn_7100de9bf8(g_unk_7101d47310), false);
        if (index >= 0) {
            UnkInventory_7101147868* inventory = player->field_0x270;
            CRntVector<UnkRecord_7101147868> records(0xf);
            fn_71003af880(&records, UnkRecord_7101147868(g_unk_71726bc5b8, index));
            fn_7101148b6c(inventory, &records);
            CInventoryComponent_AppendSamusInventoryRecord(inventory, &records);

            UnkReportSettings_l3aea40* settings =
                reinterpret_cast<UnkReportSettings_l3aea40*>(g_unk_71726bc568);
            if (!settings) {
                settings = static_cast<UnkReportSettings_l3aea40*>(AllocateObject(0x30, 0x3f));
                new (settings) UnkReportSettings_l3aea40;
                g_unk_71726bc568 = reinterpret_cast<UnkSettings_b0158*>(settings);
            }
            fn_7100ec4454(settings, true, g_unk_71726bc5a8, g_unk_71726bc5b0, &records);
            records.Free();
        }
    }

    if (self->flags->field_0x522)
        CBossAIComponent_DispatchInventoryItemOnKilled(reinterpret_cast<UnkSelf_3afca0*>(self));
    char name[128];
    sprintf(name, "%s%s", self->owner->name.Text(), "_Boss_Defeated");
    {
        CStrId id(name, true);
        fn_7100eea3fc(SetupManager(), &id, self->flags->field_0x521, false);
    }
    fn_710035d558(self->LifeBar());
}
