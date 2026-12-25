// CBossAIComponent's unit (tools/tu_map.py unit 549): what the component does when the boss is defeated. It runs the
// base handler, marks "<scenario>#<owner>" in the counters singleton, clears the team, the music and the player's
// input, sends the game report records for the boss and requests the setup "<owner>_Boss_Defeated" (only
// "<owner>_Fake_Boss_Defeated" when the boss's handling is disabled).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstdio>
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CProgressStatsManager/CTunableProgressStatManager.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBossAIComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2569.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU441.h"
#include "game/UnkTU57.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

extern CStrId g_unk_71726bc5a8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726bc5b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726bc5b8 __attribute__((visibility("hidden")));
extern u8 g_unk_71726bc5a0[] __attribute__((visibility("hidden")));

struct UnkCounters_b0166;
struct UnkInventory_7101147868;
void CInventoryComponent_AppendSamusInventoryRecord(UnkInventory_7101147868* self,
                                                    CRntVector<UnkRecord_7101147868>* records);
struct UnkSelf_3afca0;
void CBossAIComponent_DispatchInventoryItemOnKilled(UnkSelf_3afca0* self);
struct UnkTeamManager;
struct UnkWeakTarget;
void fn_71011a7730(UnkTeamManager* self, UnkWeakTarget* target);

struct UnkBossOwner_l3aea40 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

// The boss's definition (CCharClassBossAIComponent).
struct UnkBossDef_l3aea40 {
    u8 pad_0x0[0x50c];
    bool handling_disabled;  // 0x50c
    u8 pad_0x50d[0x2];
    bool field_0x50f;
    u8 pad_0x510;
    bool remove_player_input;       // 0x511: bRemovePlayerInputOnDeath
    bool set_player_invulnerable;  // 0x512: bSetPlayerInvulnerableWithReactionOnDeath
    u8 pad_0x513[0xe];
    bool field_0x521;
    bool field_0x522;
};

struct UnkBossAI_l3aea40 {
    u8 pad_0x0[0x30];
    UnkBossOwner_l3aea40* owner;  // 0x30
    u8 pad_0x38[0x147e8 - 0x38];
    bool field_0x147e8;
    u8 pad_0x147e9[0x148f0 - 0x147e9];
    u8 life_bar[0x18];        // 0x148f0
    UnkBossDef_l3aea40* def;  // 0x14908
};
static_assert(__builtin_offsetof(UnkBossAI_l3aea40, def) == 0x14908, "layout");

// The report kind for a scenario's id, -1 for none.
s64 fn_71003af37c(UnkBossAIComponent* self, CStrId scenario, bool flag);
// The same call with the address of the id's copy, which is how a string id goes by value.
using ReportKindFn = s64 (*)(UnkBossAIComponent* self, const CStrId* scenario, bool flag);

// A counted copy of a scenario's id, passed on by its address.
struct UnkScenarioArg_l3aea40 {
    StringPoolEntry* data;

    UnkScenarioArg_l3aea40(const CStrId& id) : data(id.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkScenarioArg_l3aea40(const UnkScenarioArg_l3aea40&) = delete;

    const CStrId* Id() const { return reinterpret_cast<const CStrId*>(this); }

    // Gives back the reference to `held`, the string this was built with.
    void Release(StringPoolEntry* held) {
        if (StringPool* pool = g_string_pool) {
            if (held && &pool->empty != held) {
                if (--held->ref_count == 0) {
                    StringPool_Release(pool, held);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// The lookup only reads its copy of the id, so the string to release is the one the copy started with.
static inline s64 ReportKind(UnkBossAI_l3aea40* self, UnkScenarioArg_l3aea40 scenario) {
    StringPoolEntry* held = scenario.data;
    s64 kind = reinterpret_cast<ReportKindFn>(&fn_71003af37c)(reinterpret_cast<UnkBossAIComponent*>(self), scenario.Id(), false);
    scenario.Release(held);
    return kind;
}

struct UnkBossPlayerLife_l3aea40 {
    u8 pad_0x0[0x6c];
    bool invulnerable;  // 0x6c
};

struct UnkBossPlayer_l3aea40 {
    u8 pad_0x0[0x1b8];
    UnkBossPlayerLife_l3aea40* life;  // 0x1b8
    u8 pad_0x1c0[0x18];
    UnkInputComponent* input;  // 0x1d8
    u8 pad_0x1e0[0x270 - 0x1e0];
    UnkInventory_7101147868* inventory;  // 0x270
    u8 pad_0x278[0x2a8 - 0x278];
    char* gun;  // 0x2a8
};

// The report board (0x30 bytes): the records and a flag.
struct UnkReportBoard_l3aea40 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

// ---- the singletons, created on first use ----

static inline UnkCounters_b0166* Counters() {
    u8* counters = g_unk_71726bc558;
    if (!counters) {
        counters = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(counters);
        g_unk_71726bc558 = counters;
    }
    return reinterpret_cast<UnkCounters_b0166*>(counters);
}

static inline UnkSettings_b0158* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l3aea40());
        g_unk_71726bc568 = board;
    }
    return board;
}

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

static inline UnkTeamManager* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManager*>(manager);
}

static inline UnkMgr_0xf18* MusicManager() {
    UnkMgr_0xf18* manager = g_unk_71726bc560;
    if (!manager) {
        manager = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(manager);
        g_unk_71726bc560 = manager;
    }
    return manager;
}

static inline UnkBossPlayer_l3aea40* Player() {
    return reinterpret_cast<UnkBossPlayer_l3aea40*>(fn_7100dec788(g_unk_7101d47310));
}

// ---- strings ----

// The id's text as a string, counting the read.
static inline const CRntString& Str(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline CRntString Cat(const CRntString& a, const char* b) { return CRntString_ConcatCString(&a, b); }
static inline CRntString Cat(const CRntString& a, const CRntString& b) { return CRntString_Concat(&a, &b); }

static inline void Mark(UnkCounters_b0166* counters, const CStrId& name) { fn_7100ec78e8(counters, &name); }

static inline void Request(UnkManager* manager, const CStrId& setup, bool persistent, bool force) {
    fn_7100eea3fc(manager, &setup, persistent, force);
}

void fn_71003aea40(UnkBossAIComponent* component, void* event) {
    UnkBossAI_l3aea40* self = reinterpret_cast<UnkBossAI_l3aea40*>(component);
    fn_710110cca4(self, event);
    const CStrId& scenario = *fn_7100de9bf8(g_unk_7101d47310);
    s64 kind = ReportKind(self, scenario);
    if (kind != -1) {
        switch (kind) {
        case 0xc:
            Mark(Counters(), CStrId("s070_basesanc#ChozoRobotSoldiers", true));
            break;
        case 0xd:
            Mark(Counters(), CStrId("s040_aqua#ChozoRobotSoldiers", true));
            break;
        default:
            Mark(Counters(), CStrId(Cat(Cat(Str(scenario), "#"), Str(self->owner->name)), true));
            break;
        }
    }

    if (self->def->handling_disabled) {
        char setup[128];
        sprintf(setup, "%s%s", self->owner->name.Text(), "_Fake_Boss_Defeated");
        Request(SubAreaManager(), CStrId(setup, true), false, false);
        return;
    }

    if (!self->def->field_0x50f)
        fn_71011a7730(TeamManager(), nullptr);
    if (self->field_0x147e8)
        fn_7100fdb9e0(MusicManager(), 6, false, -1.0f, 0.5f);

    if (UnkBossPlayer_l3aea40* player = Player()) {
        if (self->def->remove_player_input && player->input) {
            fn_7100872460(player->input, true, false, g_unk_71726bc5a0);
            if (Player()) {
                if (char* gun = Player()->gun)
                    fn_7100839b00(gun, false);
            }
        }
        if (self->def->set_player_invulnerable && player->life)
            player->life->invulnerable = true;

        s64 report = ReportKind(self, *fn_7100de9bf8(g_unk_7101d47310));
        if (report >= 0) {
            UnkInventory_7101147868* inventory = player->inventory;
            CRntVector<UnkRecord_7101147868> records(0xf);
            fn_71003af880(&records, UnkRecord_7101147868(g_unk_71726bc5b8, report));
            fn_7101148b6c(inventory, &records);
            CInventoryComponent_AppendSamusInventoryRecord(inventory, &records);
            fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), true, g_unk_71726bc5a8, g_unk_71726bc5b0,
                          reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
            records.Free();
        }
    }

    if (self->def->field_0x522)
        CBossAIComponent_DispatchInventoryItemOnKilled(reinterpret_cast<UnkSelf_3afca0*>(self));

    {
        char setup[128];
        sprintf(setup, "%s%s", self->owner->name.Text(), "_Boss_Defeated");
        Request(SubAreaManager(), CStrId(setup, true), self->def->field_0x521, false);
    }
    fn_710035d558(reinterpret_cast<UnkRenderItemPair_b64a2*>(self->life_bar));
}
