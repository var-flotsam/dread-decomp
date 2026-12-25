// UnkTU811 (CEmmyAIComponent's unit): what the E.M.M.I. does when it is defeated. It runs the base handler,
// marks "<scenario>#<owner>" (and "<scenario>#CentralUnit" on the central unit scenario) in the counters
// singleton, resets its light, and reports the scenario's record to the inventory and the report board.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CProgressStatsManager/CTunableProgressStatManager.h"
#include "game/UnkGameManager.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2569.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern base::global::CStrId g_unk_71726e20b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20b8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20c0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20c8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20d8 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20e0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e20f0 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e2100 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e2108 __attribute__((visibility("hidden")));

struct UnkCounters_b0166;
struct UnkInventory_7101147868;
void CInventoryComponent_AppendSamusInventoryRecord(UnkInventory_7101147868* self,
                                                    CRntVector<UnkRecord_7101147868>* records);

struct UnkEmmyBrain_l554740 {
    virtual const base::reflection::CType* GetClass();
};

struct UnkEmmyOwner_l554740 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x220 - 0x38];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkEmmyBrain_l554740* brain;  // 0x240
};

struct UnkEmmyPlayer_l554740 {
    u8 pad_0x0[0x270];
    UnkInventory_7101147868* inventory;  // 0x270
};

struct UnkEmmyAI_l554740 {
    u8 pad_0x0[0x30];
    UnkEmmyOwner_l554740* owner;  // 0x30
    u8 pad_0x38[0x2a020 - 0x38];
    base::math::CVector4D light;  // 0x2a020
    u8 pad_0x2a030[0x2a36c - 0x2a030];
    f32 field_0x2a36c;
};
static_assert(__builtin_offsetof(UnkEmmyAI_l554740, light) == 0x2a020, "");
static_assert(__builtin_offsetof(UnkEmmyAI_l554740, field_0x2a36c) == 0x2a36c, "");

struct UnkReportBoard_l554740 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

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
        board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l554740());
        g_unk_71726bc568 = board;
    }
    return board;
}

static inline const CRntString& Str(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline CRntString Cat(const CRntString& a, const char* b) { return CRntString_ConcatCString(&a, b); }
static inline CRntString Cat(const CRntString& a, const CRntString& b) { return CRntString_Concat(&a, &b); }

static inline void Mark(UnkCounters_b0166* counters, CStrId name) { fn_7100ec78e8(counters, &name); }

// The report kind of a scenario (32 bits of it); negative when it has none.
inline s64 ReportKind_l554740(UnkEmmyAI_l554740* self, CStrId scenario) {
    s64 kind;
    if (scenario == g_unk_71726e20d0) {
        kind = 0x17;
        if (UnkEmmyBrain_l554740* brain = self->owner->brain) {
            if (fn_710009d50c(brain->GetClass(), fn_71004fa488()))
                kind = 0x16;
        }
    } else if (scenario == g_unk_71726e20d8) {
        kind = 0x18;
    } else if (scenario == g_unk_71726e20e0) {
        kind = 0x19;
    } else if (scenario == g_unk_71726e20f0) {
        kind = 0x1a;
    } else if (scenario == g_unk_71726e2100) {
        kind = 0x1b;
    } else {
        kind = -1;
    }
    return static_cast<s32>(kind);
}

static inline void MarkCentralUnit(const CStrId& scenario) {
    Mark(Counters(), CStrId(Cat(Str(scenario), "#CentralUnit"), true));
}

void fn_7100554740(void* component, void* defeat) {
    UnkEmmyAI_l554740* self = static_cast<UnkEmmyAI_l554740*>(component);
    fn_710110cca4(self, defeat);
    const CStrId* scenario = fn_7100de9bf8(g_unk_7101d47310);
    UnkCounters_b0166* counters = Counters();
    Mark(counters, CStrId(Cat(Cat(Str(*scenario), "#"), Str(self->owner->name)), true));
    if (scenario->data == g_unk_71726e2108.data)
        MarkCentralUnit(*scenario);

    {
        base::math::CVector4D light;
        light.x = 0.0f;
        light.y = 0.0f;
        light.z = 0.0f;
        light.w = 1.0f;
        fn_710007b518(&self->light, &light);
    }
    self->field_0x2a36c = 0.15f;
    if (self->owner->animation)
        fn_710117ab64(self->owner->animation, true, &g_unk_71726e20b0);

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return;
    UnkInventory_7101147868* inventory = reinterpret_cast<UnkEmmyPlayer_l554740*>(player)->inventory;
    if (ReportKind_l554740(self, *fn_7100de9bf8(g_unk_7101d47310)) < 0)
        return;

    CRntVector<UnkRecord_7101147868> records(0xf);
    fn_71003af880(&records, UnkRecord_7101147868(g_unk_71726e20c8,
                                                 ReportKind_l554740(self, *fn_7100de9bf8(g_unk_7101d47310))));
    fn_7101148b6c(inventory, &records);
    CInventoryComponent_AppendSamusInventoryRecord(inventory, &records);
    fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), true, g_unk_71726e20b8, g_unk_71726e20c0,
                  reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
    records.Free();
}
