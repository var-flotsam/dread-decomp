// The transform node of include/game/UnkXformNode.h, translation unit 282 of data/tu_map.csv
// (0x7100205bc4-0x710020694c, no class hint; its constructors and setters are the per-function
// sources in src/game_s1/). Holds fn_7100206078, which moves the node's target along a velocity.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU244.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

// The node's virtual slots used here: its position (0x98) and an update taking a time step (0x20).
struct UnkXformNodeVtbl_7100206078 {
    u8 pad_0x0[0x20];
    void (*vf_0x20)(UnkXformNode* self, f32 dt);
    u8 pad_0x28[0x70];
    base::math::Vector3 (*vf_0x98)(UnkXformNode* self);
};

static inline UnkXformNodeVtbl_7100206078* UnkVtbl(UnkXformNode* self) {
    return *reinterpret_cast<UnkXformNodeVtbl_7100206078**>(self);
}

// Hands the target the node's position and `to`, marks the node and updates it twice with no time.
static inline void UnkMoveTo(UnkXformNode* self, const base::math::Vector3& to) {
    UnkXformTarget* target = self->target_0x108;
    base::math::Vector3 from = UnkVtbl(self)->vf_0x98(self);
    fn_71001ba980(target, &from);
    fn_71001ba864(self->target_0x108, &to);
    self->flag_0xfb = 1;
    UnkVtbl(self)->vf_0x20(self, 0.0f);
    UnkVtbl(self)->vf_0x20(self, 0.0f);
}

// Moves the node's target from its position by ten times `velocity`.
void fn_7100206078(UnkXformNode* self, const base::math::Vector3* velocity) {
    UnkMoveTo(self, *velocity * 10.0f + UnkVtbl(self)->vf_0x98(self));
}
