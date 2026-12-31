// CGooshockerAIComponent unit (tools/tu_map.py unit 854): on a hit (any of the flags 0x20e of the
// info's +0xb4) while the owner's attack (+0x278) is active and its movement (+0x218) is in state 3,
// sets a pending move and sends the owner away from its target (fn_710059b0c0 with the normalised
// direction).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CAttackComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CGooplotAIComponent.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector3D;

struct UnkGooshockerAI_l59ee10 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    bool field_0x146c8;
    u8 pad_0x146c9[0x148e0 - 0x146c9];
    bool field_0x148e0;
    bool field_0x148e1;
};

struct UnkGooshockerHit_l59ee10 {
    u8 pad_0x0[0xb4];
    u16 flags;  // 0xb4
};

static inline void Normalize(CVector3D& v) {
    const f32 inv = InvLengthEps(v);
    v.x *= inv;
    v.y *= inv;
    v.z *= inv;
}

void fn_710059ee10(UnkGooshockerAI_l59ee10* self, const UnkGooshockerHit_l59ee10* hit) {
    UnkActor* owner = self->owner;
    if (!owner || !owner->field_0x278)
        return;
    void* movement = owner->field_0x218;
    bool attacking = fn_7101136308(owner->field_0x278);
    if (!movement || !attacking || fn_71010cc3a4(movement) != 3 || !(hit->flags & 0x20e))
        return;
    self->field_0x146c8 = false;
    self->field_0x148e1 = true;
    owner = self->owner;
    CVector3D from = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
    UnkActor* target = fn_7100d7c990(owner);
    CVector3D to = {target->field_0x44, target->field_0x54, target->field_0x64};
    CVector3D dir = from - to;
    Normalize(dir);
    self->field_0x148e0 = false;
    fn_710059b0c0(reinterpret_cast<UnkGooplotAI_l59b0c0*>(self), &dir, true, false);
}
