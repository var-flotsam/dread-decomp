// CProjectileMovement unit (tools/tu_map.py unit 1623): keeps a counted weak handle (+0x230) to
// `shooter` (none for null) and records the shooter's position, its transform's translation
// (include/game/UnkXformNode.h), or zero when the handle points at nothing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"

// The shooter as the position read sees it: its transform at +0x38.
struct UnkProjectileTargetXform_b46a3 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkProjectileMovement3_b46a3 {
    u8 pad_0x0[0x230];
    WeakHandle* shooter;  // 0x230
    u8 pad_0x238[0x28c];
    base::math::Vector3 last_shooter_pos;  // 0x4c4
};

void fn_7100ac397c(UnkProjectileMovement3_b46a3* self, UnkWeakTarget* shooter) {
    WeakHandle* h = shooter ? fn_7100d78378(shooter) : nullptr;
    AssignRef(&self->shooter, h);
    UnkWeakTarget* t = h ? h->target : nullptr;
    self->last_shooter_pos = t ? reinterpret_cast<UnkProjectileTargetXform_b46a3*>(t)->xform.GetTranslation()
                              : base::math::Vector3(0.0f, 0.0f, 0.0f);
}
