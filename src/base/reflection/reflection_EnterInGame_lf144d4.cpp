// Unit 2595: switches the game manager to the "INGAME" mode and runs its step, unless the unit's singleton has
// its flag set and the manager's effect player is busy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkSingleton2595_b0225.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2595.h"
#include "game/UnkTU2656.h"
#include "types.h"

using base::global::CRntString;

void fn_7100df2acc(UnkGameManager* manager);

static inline UnkSingleton2595_b0225* Singleton2595() {
    UnkSingleton2595_b0225*& slot = reinterpret_cast<UnkSingleton2595_b0225*&>(g_unk_71729dc210);
    UnkSingleton2595_b0225* singleton = slot;
    if (!singleton) {
        singleton = static_cast<UnkSingleton2595_b0225*>(AllocateObject(sizeof(UnkSingleton2595_b0225), 0x3f));
        new (singleton) UnkSingleton2595_b0225();
        slot = singleton;
    }
    return singleton;
}

void fn_7100f144d4() {
    if (Singleton2595()->field_0x59) {
        if (!fn_7101053a98(g_unk_7101d47310->field_0x1040)) {
            fn_7100deac9c(g_unk_7101d47310, CRntString("INGAME"));
            fn_7100df2acc(g_unk_7101d47310);
        }
    } else {
        fn_7100deac9c(g_unk_7101d47310, CRntString("INGAME"));
        fn_7100df2acc(g_unk_7101d47310);
    }
}
