// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): has every linked target of the component's list
// whose type is the given id load its definition (fn_710112b96c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkRef_c3.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2704.h"
#include "types.h"

namespace base { namespace reflection { struct ReflectedObject; } }

using base::global::CStrId;

struct UnkSpawnDefHolder_b52 {
    u8 pad_0x0[0x48];
    base::global::CStrId type;  // 0x48
    UnkSpawnDefRef_b52 def;     // 0x50
};

struct UnkSpawnGroupComponent_l11b040 {
    u8 pad_0x0[0x68];
    base::global::CRntVector<CGameLink<UnkSpawnDefHolder_b52>> links;  // 0x68
};

// Resolves `link` (fn_71003df480, fn_71006eb8cc) and returns its target.
static inline UnkSpawnDefHolder_b52* Get(CGameLink<UnkSpawnDefHolder_b52>& link) {
    if (link.state == 1) {
        {
            UnkRef_c3 ref = fn_71003df480(&link.callbacks);
            fn_71006eb8cc(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.state = 2;
    }
    return link.Target();
}

void fn_710111b040(base::reflection::ReflectedObject* component, const CStrId* id) {
    UnkSpawnGroupComponent_l11b040* self = reinterpret_cast<UnkSpawnGroupComponent_l11b040*>(component);
    if (self->links.count == 0)
        return;
    CGameLink<UnkSpawnDefHolder_b52>* it = self->links.data;
    CGameLink<UnkSpawnDefHolder_b52>* end = it + self->links.count;
    do {
        if (Get(*it)->type == *id)
            fn_710112b96c(Get(*it));
        ++it;
    } while (it != end);
}
