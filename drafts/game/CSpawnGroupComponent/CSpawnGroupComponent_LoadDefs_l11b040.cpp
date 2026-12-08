// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): resolves each link of the component's list at
// +0x68 and has every target whose type (+0x48) is the given id load its definition (fn_710112b96c).
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkRef_c3.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU1102.h"
#include "types.h"

namespace base { namespace reflection { struct ReflectedObject; } }

using base::global::CStrId;

struct UnkSpawnDefHolder_b52 {
    u8 pad_0x0[0x48];
    base::global::CStrId type;  // 0x48
    UnkSpawnDefRef_b52 def;     // 0x50
};

void fn_710112b96c(UnkSpawnDefHolder_b52* self);

struct UnkSpawnGroupComponent_l11b040 {
    u8 pad_0x0[0x68];
    base::global::CRntVector<CGameLink<UnkSpawnDefHolder_b52>> links;  // 0x68
};

// Resolves `link` once (fn_71003df480, fn_71006eb8cc) and returns its handle's target.
static UnkSpawnDefHolder_b52* Get(CGameLink<UnkSpawnDefHolder_b52>& link) {
    if (link.state == 1) {
        {
            UnkRef_c3 ref = fn_71003df480(&link.callbacks);
            fn_71006eb8cc(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.state = 2;
    }
    return static_cast<CGameLinkHandle<UnkSpawnDefHolder_b52>*>(link.handle.ptr)->target;
}

void fn_710111b040(base::reflection::ReflectedObject* component, const CStrId* id) {
    UnkSpawnGroupComponent_l11b040* self = reinterpret_cast<UnkSpawnGroupComponent_l11b040*>(component);
    for (CGameLink<UnkSpawnDefHolder_b52>& link : self->links) {
        if (Get(link)->type == *id) {
            if (UnkSpawnDefHolder_b52* target = link.Target())
                fn_710112b96c(target);
            else
                fn_710112b96c(nullptr);
        }
    }
}
