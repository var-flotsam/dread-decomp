// Unit 2595 (tools/tu_map.py; no class name known): unless the unit's singleton flag is set and the game
// manager's effect player is busy, switches the game manager to the "INGAME" mode and runs its step.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkSingleton2595_b0225.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2595.h"
#include "game/UnkTU2656.h"
#include "types.h"

void fn_7100df2acc(UnkGameManager* manager);

void fn_7100f144d4() {
    UnkSingleton2595_b0225*& slot = reinterpret_cast<UnkSingleton2595_b0225*&>(g_unk_71729dc210);
    UnkSingleton2595_b0225* singleton = slot;
    if (!singleton) {
        singleton = static_cast<UnkSingleton2595_b0225*>(AllocateObject(sizeof(UnkSingleton2595_b0225), 0x3f));
        new (singleton) UnkSingleton2595_b0225();
        slot = singleton;
    }
    UnkGameManager* manager = g_unk_7101d47310;
    if (singleton->field_0x59) {
        if (fn_7101053a98(manager->field_0x1040))
            return;
        manager = g_unk_7101d47310;
    }
    fn_7100deac9c(manager,base::global::CRntString("INGAME"));
    fn_7100df2acc(g_unk_7101d47310);
}
