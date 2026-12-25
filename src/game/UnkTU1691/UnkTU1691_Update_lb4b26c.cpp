// UnkTU1691: updates the boss rush screen's mode from its owner, looks up the report composition by name
// when it has none, then shows the practice title pop-up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkReportRef.h"
#include "game/UnkTU1691.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkPopUpGeneric_lb61748;

extern CStrId g_unk_7172765550;
extern CStrId g_unk_7172765548;

UnkReportRef* fn_7100b4c2e8(UnkReportRef* self, const UnkReportRef* other);
void fn_7100b4ccc0(char* p0);
bool fn_7100b61748(UnkPopUpGeneric_lb61748* self, UnkWeakTarget* focus, const base::global::CStrId* text0,
                   const base::global::CStrId* text1, const base::global::CStrId* text2);

struct UnkBossRushCallback_lb4b26c {
    void* object;
    void (*function)(char*);

    UnkBossRushCallback_lb4b26c(void* object, void (*function)(char*)) : object(object), function(function) {}
    UnkBossRushCallback_lb4b26c(const UnkBossRushCallback_lb4b26c& other)
        : object(other.object), function(other.function) {}
};

void fn_7100af5bcc(UnkWeakTarget* target, UnkBossRushCallback_lb4b26c callback);

struct UnkBossRushOwner_lb4b26c {
    u8 pad_0x0[0x244];
    u32 mode;  // 0x244
};

struct UnkBossRush_lb4b26c {
    u8 pad_0x0[0x10];
    u32 mode;  // 0x10
    u8 pad_0x14[4];
    UnkReportRef report;  // 0x18
    UnkBossRushOwner_lb4b26c* owner;  // 0x20
    u8 pad_0x28[0xd0 - 0x28];
    bool active;  // 0xd0
};

struct UnkGameManagerView_lb4b26c {
    u8 pad_0x0[0x2268];
    WeakHandle* popup;  // 0x2268
};

static inline UnkWeakTarget* TargetOf(const WeakHandle* handle) { return handle ? handle->target : nullptr; }

void fn_7100b4b26c(UnkBossRush_lb4b26c* self) {
    u32 mode = self->owner->mode;
    if (self->mode != mode) {
        self->mode = mode;
        g_unk_7172763fc4 = mode;
    }
    fn_7100b4b4a8(reinterpret_cast<char*>(self));
    if (!self->active)
        return;

    if (!TargetOf(self->report.handle)) {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CRntString name("bossrushreport");
        UnkGuiHandle handle = fn_71011b69d8(root, name);
        fn_7100b4c2e8(&self->report, reinterpret_cast<const UnkReportRef*>(&handle));
    }
    fn_7100af5bcc(TargetOf(self->report.handle), UnkBossRushCallback_lb4b26c(self, fn_7100b4ccc0));

    WeakHandle* popup = reinterpret_cast<UnkGameManagerView_lb4b26c*>(g_unk_7101d47310)->popup;
    UnkPopUpGeneric_lb61748* generic = reinterpret_cast<UnkPopUpGeneric_lb61748*>(TargetOf(popup));
    if (!generic)
        return;
    CStrId title(self->mode == 0 ? "#GUI_BOSSRUSH_BOSSRUSH_PRACTICE_TITLE" : "#GUI_BOSSRUSH_DREADRUSH_PRACTICE_TITLE",
                 true);
    fn_7100b61748(generic, TargetOf(self->report.handle), &title, &g_unk_7172765550, &g_unk_7172765548);
}
