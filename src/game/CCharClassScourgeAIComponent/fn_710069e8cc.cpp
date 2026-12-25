// CCharClassScourgeAIComponent's unit (tools/tu_map.py unit 1033): a state code: 4 when the actor's
// collision maps the object at +0x60 of the fourth argument to the string id g_unk_7172704c38, 1 otherwise
// (the empty id stands in when there is no object or no collision).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCollisionComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkCollisionContainer;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172704c38;

struct UnkScourgeActor_l69e8cc {
    u8 pad_0x0[0x2a0];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkScourgeHit_l69e8cc {
    u8 pad_0x0[0x60];
    void* object;  // 0x60
};

// The id the actor's collision gives the object; the empty id without either.
static inline const CStrId& CollisionId(UnkScourgeActor_l69e8cc* actor, void* object) {
    if (object && actor->collision)
        return *fn_7100864018(actor->collision, object);
    return g_empty_str_id;
}

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
u32 fn_710069e8cc(void* self, UnkScourgeActor_l69e8cc* actor, void* arg, UnkScourgeHit_l69e8cc* hit) {
    const CStrId& id = hit ? CollisionId(actor, hit->object) : g_empty_str_id;
    return id.data == g_unk_7172704c38.data ? 4 : 1;
}
