// CFlockingSwarmControllerComponent unit: removes the swarm's tile blockers from the owner's collision
// container (fn_7100863e04) and empties the list, then empties each entry list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCollisionComponent.h"
#include "game/UnkActor.h"
#include "types.h"

// A fixed-capacity list whose elements live in raw storage after the count.
struct UnkTileBlockers_l7384cc {
    u32 count;
    u8 storage[16 * sizeof(UnkCollisionObject*)];

    UnkCollisionObject** Data() { return reinterpret_cast<UnkCollisionObject**>(storage); }
    UnkCollisionObject** begin() { return Data(); }
    UnkCollisionObject** end() { return Data() + count; }
};

struct UnkEntry;

struct UnkFlockingSwarm_l7384cc {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;
    u8 pad_0x38[0x140 - 0x38];
    base::global::CRntVector<base::global::CRntVector<UnkEntry*>> groups;  // 0x140
    u8 pad_0x168[0x3e0 - 0x168];
    UnkTileBlockers_l7384cc blockers;
};
static_assert(__builtin_offsetof(UnkFlockingSwarm_l7384cc, blockers) == 0x3e0, "layout");

// Empties each list, keeping the lists.
static inline void EmptyGroups_l7384cc(base::global::CRntVector<base::global::CRntVector<UnkEntry*>>& groups) {
    base::global::CRntVector<UnkEntry*>* group = groups.begin();
    base::global::CRntVector<UnkEntry*>* end = groups.end();
    while (group != end)
        group++->Clear();
}

void fn_71007384cc(UnkFlockingSwarm_l7384cc* self) {
    if (self->field_0x30->field_0x2a0) {
        for (UnkCollisionObject* blocker : self->blockers)
            fn_7100863e04(self->field_0x30->field_0x2a0, blocker);
        self->blockers.count = 0;
    }
    EmptyGroups_l7384cc(self->groups);
}
