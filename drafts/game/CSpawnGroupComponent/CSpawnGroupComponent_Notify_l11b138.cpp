// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): resolves each link of the component's list at
// +0x68 and hands every target whose id (+0x48) is the given one to fn_710112ba48.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkRef_c3.h"
#include "game/UnkTU1102.h"
#include "types.h"

namespace base { namespace reflection { struct ReflectedObject; } }

struct CActor;

void fn_710112ba48(char* p0);

// A link's target as this function reads it: its id at +0x48.
struct UnkSpawnGroupTarget_l11b138 {
    u8 pad_0x0[0x48];
    base::UnkStrIdMember id;  // 0x48
};

struct UnkSpawnGroupComponent_l11b138 {
    u8 pad_0x0[0x68];
    base::global::CRntVector<CGameLink<CActor>> links;  // 0x68
};

// Resolves `link` once (fn_71003df480, fn_71006eb8cc).
static void Resolve(CGameLink<CActor>& link) {
    if (link.state == 1) {
        {
            UnkRef_c3 ref = fn_71003df480(&link.callbacks);
            fn_71006eb8cc(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.state = 2;
    }
}

void fn_710111b138(base::reflection::ReflectedObject* component, const base::UnkStrIdMember* id) {
    UnkSpawnGroupComponent_l11b138* self = reinterpret_cast<UnkSpawnGroupComponent_l11b138*>(component);
    for (CGameLink<CActor>& link : self->links) {
        Resolve(link);
        if (reinterpret_cast<UnkSpawnGroupTarget_l11b138*>(link.Target())->id == *id)
            fn_710112ba48(reinterpret_cast<char*>(link.Target()));
    }
}
