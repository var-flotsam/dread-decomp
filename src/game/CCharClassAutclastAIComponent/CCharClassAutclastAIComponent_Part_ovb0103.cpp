// CCharClassAutclastAIComponent's unit (tools/tu_map.py): one of two string ids of the game manager's id
// table (game/UnkGameManagerIdTable.h), +0x23b0 when the owner's AI (+0x218) is in state 4 (fn_71010cc3a4),
// +0x23a8 otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CEnemyMovement.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

struct UnkAutclastOwner_ovb0103 {
    u8 pad_0x0[0x218];
    void* ai;  // 0x218
};

static inline const CStrId* StateFourId_ovb0103() { return &GameManagerIdTable().field_0x23b0; }
static inline const CStrId* OtherStateId_ovb0103() { return &GameManagerIdTable().field_0x23a8; }

const CStrId* fn_71003ba3f4(void* self, UnkAutclastOwner_ovb0103* owner) {
    if (fn_71010cc3a4(owner->ai) == 4)
        return StateFourId_ovb0103();
    return OtherStateId_ovb0103();
}
