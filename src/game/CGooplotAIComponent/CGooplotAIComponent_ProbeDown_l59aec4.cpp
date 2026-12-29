// CGooplotAIComponent (tools/tu_map.py unit 851): probes the collision tree straight down from the owner's
// position, 10 units past its radius at +0x37c, and gives the hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitRef_l59aec4.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkHitVec_l59aec4.h"
#include "game/UnkHit_l59aec4.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkGooplotCollision_l59aec4 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkGooplotOwner_l59aec4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkGooplotCollision_l59aec4* collision;  // 0x218
    u8 pad_0x220[0x37c - 0x220];
    f32 radius;  // 0x37c
};
static_assert(__builtin_offsetof(UnkGooplotOwner_l59aec4, radius) == 0x37c, "layout");

struct UnkGooplotAI_l59aec4 {
    u8 pad_0x0[0x30];
    UnkGooplotOwner_l59aec4* owner;  // 0x30
};

bool fn_710059aec4(UnkGooplotAI_l59aec4* self, UnkHit_l59aec4* out_hit) {
    UnkGooplotOwner_l59aec4* owner = self->owner;
    f32 length = owner->radius + 10.0f;
    const CVector2D up{0.0f, 0.9999f};
    const CVector2D down{-up.x, -up.y};
    const CVector2D step{length * down.x, length * down.y};
    base::math::Vector3 pos = owner->xform.GetTranslation();
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkHitSegment2D segment(CVector2D{pos.x, pos.y}, CVector2D{pos.x + step.x, pos.y + step.y});
    u32 mask = owner->collision->mask;
    UnkNearestHitQuery<UnkHit_l59aec4> query(CVector3D{pos.x, pos.y, pos.z});
    if (!fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return false;
    *out_hit = query.hit;
    return true;
}
