// CSpawnPointComponent unit (tools/tu_map.py): equality of two vectors of links (reflection:
// CRntVector<CGameLink<CActor>>, the type of the component's tXCellTransformTargets and
// tDynamicSpawnPositions). Each link is resolved first (game/CGameLink.h); links are equal when their
// targets are.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkRefObj_c3.h"
#include "game/UnkRef_c3.h"
#include "game/UnkTU1102.h"
#include "types.h"

struct CActor;

// Resolves `link` the way this function's copy does (fn_71003df480, fn_71006eb8cc) and returns its target.
static CActor* Get(CGameLink<CActor>& link) {
    if (link.state == 1) {
        {
            UnkRef_c3 ref = fn_71003df480(&link.callbacks);
            fn_71006eb8cc(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.state = 2;
    }
    return link.Target();
}

bool fn_710113192c(base::global::CRntVector<CGameLink<CActor>>* self, base::global::CRntVector<CGameLink<CActor>>* other) {
    if (self->count != other->count)
        return false;
    for (u64 i = 0; i < self->count; ++i) {
        CGameLink<CActor>& a = self->data[i];
        CGameLink<CActor>& b = other->data[i];
        CActor* target = Get(a);
        if (Get(b) != target)
            return false;
    }
    return true;
}
