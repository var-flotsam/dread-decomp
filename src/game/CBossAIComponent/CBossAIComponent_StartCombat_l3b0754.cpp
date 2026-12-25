// CBossAIComponent's unit (tools/tu_map.py unit 549): updates the boss's combat start. While inactive, hands the
// camera back when the settings ask for it and the boss is not busy; once active, unlocks the doors and (unless
// the mode flags forbid it) hands the game manager "<owner name>_startcombat" with the lazily resolved target's
// name, and the combat id when it is not empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/UnkBossAI_l3b0754.h"
#include "game/UnkGameManager.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU57.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::StringPoolEntry;

struct UnkBossDoorAI_ovb0102;
struct UnkCameraOwner;
void CBossAIComponent_LockDoors(UnkBossDoorAI_ovb0102* self, bool locked);

// The id's text, counting the read.
static inline const char* const& TextOf(StringPoolEntry* const& id) {
    ++id->reads;
    // The callee takes the entry's own pointer by reference (as `tag.data` below), not a converted copy.
    return reinterpret_cast<const char* const&>(id->string.data);
}

// The id's whole string, counting the read.
static inline const CRntString& StringOf(StringPoolEntry* const& id) {
    ++id->reads;
    return id->String();
}

void CBossAIComponent_OnStartCombat(UnkBossAI_l3b0754* self) {
    bool active = self->active;
    self->field_0x148dc = 0;
    if (!active) {
        if (self->settings->field_0x513 && !self->IsBusy())
            fn_71003ad174(reinterpret_cast<UnkCameraOwner*>(self), 0);
        return;
    }
    self->field_0x148e0 = false;
    if (!self->settings->field_0x50c)
        fn_71003b0300(self);
    CBossAIComponent_LockDoors(reinterpret_cast<UnkBossDoorAI_ovb0102*>(self), false);
    if (g_unk_71726bc570->field_0xb8)
        return;
    UnkBossTarget_l3b0754* target = self->Target();
    if (target && target->actor && fn_7100dfbe3c(g_unk_7101d47310)) {
        CRntString tag(StringOf(self->owner->name));
        CRntString_AppendCString(&tag, "_startcombat");
        if (self->combat_id != &g_string_pool->empty)
            fn_7100dfc344(g_unk_7101d47310, TextOf(self->combat_id), reinterpret_cast<const char* const&>(tag.data),
                          StringOf(self->Target()->actor->name), true);
        else
            fn_7100dfaf88(g_unk_7101d47310, &tag, StringOf(self->Target()->actor->name), true);
    }
}
