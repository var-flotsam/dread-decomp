// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): resolves each link of the component's list at
// +0x68 and hands every target whose id (+0x48) is the given one to fn_710112ba48.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkRef_c3.h"
#include "game/UnkTU1102.h"
#include "types.h"

namespace base { namespace reflection { struct ReflectedObject; } }

// A link's target as this function reads it: its id at +0x48.
struct UnkSpawnGroupTarget_l11b138 {
    u8 pad_0x0[0x48];
    base::UnkStrIdMember id;  // 0x48
};

void fn_710112ba48(UnkSpawnGroupTarget_l11b138* target);

struct UnkSpawnGroupComponent_l11b138 {
    u8 pad_0x0[0x68];
    base::global::CRntVector<CGameLink<UnkSpawnGroupTarget_l11b138>> links;  // 0x68
};

// Resolves `link` once (fn_71003df480, fn_71006eb8cc) and returns its target.
static UnkSpawnGroupTarget_l11b138* Get(CGameLink<UnkSpawnGroupTarget_l11b138>& link) {
    if (link.state == 1) {
        {
            UnkRef_c3 ref = fn_71003df480(&link.callbacks);
            fn_71006eb8cc(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.state = 2;
    }
    return link.Target();
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710111b138(base::reflection::ReflectedObject* component, const base::UnkStrIdMember* id) {
    UnkSpawnGroupComponent_l11b138* self = reinterpret_cast<UnkSpawnGroupComponent_l11b138*>(component);
    for (CGameLink<UnkSpawnGroupTarget_l11b138>& link : self->links) {
        if (Get(link)->id == *id)
            fn_710112ba48(Get(link));
    }
}
