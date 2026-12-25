// CCharClassEventScenarioComponent's unit (1251): for each of the links at +0x108, takes a copy of it,
// resolves the copy, and enables or disables the linked entity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/UnkCallbackSet_7101a20950.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The resolved link's weak handle: its target at +0x10.
struct UnkScenarioLinkHandle_l7e4a00 {
    u8 pad_0x0[0x10];
    UnkEntityState* target;  // 0x10
};

struct UnkScenarioLinks_l7e4a00 {
    u8 pad_0x0[0x108];
    base::global::CRntVector<UnkCallbackSet_7101a20950> links;  // 0x108
};

inline UnkScenarioLinkHandle_l7e4a00* ScenarioLinkHandle_l7e4a00(UnkCallbackSet_7101a20950& link) {
    return reinterpret_cast<UnkScenarioLinkHandle_l7e4a00*>(link.owner);
}

// Resolves the link once (while its state is 1); true if it has a handle with a live target.
inline bool ResolveScenarioLink_l7e4a00(UnkCallbackSet_7101a20950& link) {
    if (link.field_0x30 == 1) {
        {
            UnkRefPtr ref = fn_710023b580(&link.callbacks);
            fn_7100234f78(reinterpret_cast<base::CountedRef*>(&link.owner),
                          reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.field_0x30 = 2;
    }
    if (!link.owner)
        return false;
    return ScenarioLinkHandle_l7e4a00(link)->target != nullptr;
}

void fn_71007e4a00(UnkScenarioLinks_l7e4a00* self, bool enable) {
    for (UnkCallbackSet_7101a20950* it = self->links.data, *end = it + self->links.count; it != end; ++it) {
        UnkCallbackSet_7101a20950 link(*it);
        if (ResolveScenarioLink_l7e4a00(link))
            fn_7100232864(ScenarioLinkHandle_l7e4a00(link)->target, enable);
    }
}
