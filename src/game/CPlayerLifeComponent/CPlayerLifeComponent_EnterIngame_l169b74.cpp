// CPlayerLifeComponent's unit (tools/tu_map.py unit 2716): switches the game to the INGAME gui, hides the
// menu's hud flag, then reports the scenario as a record list to the report board and bumps a counter.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkRecord_7101147868.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2571.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

extern CStrId g_unk_7172a0a1b0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1c8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1d0 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a0a1d8 __attribute__((visibility("hidden")));

struct UnkCounters2571;
struct UnkReporter_lec4454;
struct UnkReportEntry_lec4454;
struct UnkIdHolder_ovb0245;
void fn_7100dfee18(UnkGameManager*);
void fn_710118d308(void* gui);
s64 fn_7100ec4ef8(void* self, UnkIdHolder_ovb0245* key);
bool fn_7100ec4454(UnkReporter_lec4454* self, u32 kind, CStrId a, CStrId b,
                   CRntVector<UnkReportEntry_lec4454>* extra);
void fn_7100ec6a24(UnkCounters2571* self, u32 index, u32 amount);

struct UnkPlayerLifeSelf_l169b74 {
    u8 pad_0x0[0x64];
    bool field_0x64;
};

struct UnkReportBoard_l169b74 {
    CRntVector<UnkRecord_7101147868> records{0xf};
    bool flag_0x28 = true;
};

static inline void* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (fn_71000839a0(0x30, 0x3f)) UnkReportBoard_l169b74());
        g_unk_71726bc568 = board;
    }
    return board;
}

static inline UnkCounters2571* Counters() {
    u8* counters = g_unk_71726bc558;
    if (!counters) {
        counters = static_cast<u8*>(fn_71000839a0(0x10, 0x3f));
        fn_7100ec65fc(counters);
        g_unk_71726bc558 = counters;
    }
    return reinterpret_cast<UnkCounters2571*>(counters);
}

static inline s64 ScenarioIndex(void* board, CStrId scenario) {
    return fn_7100ec4ef8(board, reinterpret_cast<UnkIdHolder_ovb0245*>(&scenario));
}

void fn_7101169b74(UnkPlayerLifeSelf_l169b74* self) {
    fn_7100dfee18(g_unk_7101d47310);
    if (void* gui = fn_7100deab70(g_unk_7101d47310, CRntString("INGAME"))) {
        fn_710118d308(gui);
        self->field_0x64 = true;
        if (UnkIngameMenu* menu = fn_7100deac84(g_unk_7101d47310))
            fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(menu->field_0x2d0), false);
    }

    CRntVector<UnkRecord_7101147868> records(0xf);
    fn_71003af880(&records, UnkRecord_7101147868(g_unk_7172a0a1b0, s64(2)));
    fn_71003af880(&records,
                  UnkRecord_7101147868(g_unk_7172a0a1c8, ScenarioIndex(Board(), *fn_7100de9bf8(g_unk_7101d47310))));
    fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), 5, g_unk_7172a0a1d0, g_unk_7172a0a1d8,
                  reinterpret_cast<CRntVector<UnkReportEntry_lec4454>*>(&records));
    fn_7100ec6a24(Counters(), 0, 1);
    records.Free();
}
