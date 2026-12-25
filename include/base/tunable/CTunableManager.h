#pragma once

// base::tunable::CTunableManager, the global every CTunable* class registers its tunable object with (the
// class's reflection names it, and its one reflected member, hashTunables). It is created on first use: 0x58
// bytes, its reflected size, from the allocation function with flags 0x3f, then constructed by
// CTunableManager_Construct (data/names.csv), which every user calls as a plain function.
//
// The constructor builds the two dictionaries (the first with allocation flags 0x3e, the second with 5 and room
// for ten entries) and leaves the word between them unset; nothing gives the word a name. The second one's name
// and its value type are inferred from the functions that use it: fn_710013c218 finds or adds the set under a
// tunable's key (CTunable::key), which the minimap adds its callback to for the minimap tunable (fn_7100e8d8c4),
// and fn_710013c3c8 calls the set's callbacks with a property's name, as that tunable's property setters do once
// they have stored a new value (src/game_aca57c/fn_7100eaa7a8.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include <cstddef>

#include "base/DeferredSet.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace base::tunable {

class CTunable;

struct CTunableManager {
    // The registered tunables by "<category>|<short class name>".
    global::CRntSmallDictionary<global::CRntString, CTunable*> hashTunables;
    u64 field_0x28;  // unset by the constructor
    // The callbacks to call when a property of a tunable changes, by the tunable's key: each is given the
    // property's name.
    global::CRntSmallDictionary<global::CStrId, DeferredSet<DeferredCallback<global::CStrId>>> change_callbacks;
};
static_assert(sizeof(CTunableManager) == 0x58, "base::tunable::CTunableManager size");
static_assert(offsetof(CTunableManager, change_callbacks) == 0x30, "base::tunable::CTunableManager::change_callbacks");

}  // namespace base::tunable

void CTunableManager_Construct(base::tunable::CTunableManager* self);
// The one manager, null until something needs it.
extern base::tunable::CTunableManager* g_tunable_manager;

namespace base::tunable {

// The global manager, created (0x58 bytes) and constructed on first use.
inline CTunableManager* TunableManager() {
    CTunableManager* manager = g_tunable_manager;
    if (!manager) {
        manager = static_cast<CTunableManager*>(AllocateObject(0x58, 0x3f));
        CTunableManager_Construct(manager);
        g_tunable_manager = manager;
    }
    return manager;
}

}  // namespace base::tunable
