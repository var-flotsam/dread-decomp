// CCharacterMovement (tools/tu_map.py unit 1445, fn_71009754a4 to fn_710097aa78). This file holds
// the downward collision probe fn_7100977e50: from the centre of the owner's bounding box (lifted
// to at most a step height above its bottom) it casts a segment along a direction through the
// collision tracker of the game manager's +0x608 (fn_7100d5c518) and accepts the first hit whose
// normal faces the direction closely enough.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkProjected2D.h"
#include "game/CCharacterMovement.h"
#include "game/UnkBox3.h"
#include "game/UnkCollisionHit_ovb0198u.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkCollisionShape_71009e4988.h"
#include "types.h"

using base::math::CVector3D;

// The tree query (src/game_hi/fn_7100d5c518.cpp, whose names for the tree and the box these are).
struct UnkTree;
struct UnkBox;

struct UnkCharacterMovement {
    u8 pad_0x0[0x158];
    UnkCollisionShape_71009e4988* shape;  // 0x158: its vf_0x28 gives its bounding box under the transform at its +0x8
};

// Casts the probe and, on an accepted hit (dot(dir, normal) <= max_dot), copies it to out_hit and
// its point, relative to the bottom of the bounding box, to out_point.
bool fn_7100977e50(UnkCharacterMovement* self, f32 max_dot, f32 extra, f32 step, f32 back, u32 mask,
                   const CVector3D* pos, CVector3D* out_point, UnkCollisionHit* out_hit, const CVector3D* dir) {
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;

    UnkBox3 bounds = self->shape->GetBounds(self->shape->transform);
    CVector3D center = (bounds.min + bounds.max) * 0.5f;
    const f32 bottom = bounds.min.y;
    const CVector3D offset = *dir * back;
    const f32 top = bottom + step;
    center.y = center.y < top ? center.y : top;
    const CVector3D origin = center + *pos;
    const f32 length = center.y - bottom + extra;
    const CVector3D start = offset + origin;
    const CVector3D delta = *dir * length - offset;

    UnkNearestHitQuery<UnkCollisionHit_ovb0198u> query(start);
    UnkHitSegment2D segment(UnkProjected2D(start), UnkProjected2D(delta + start));

    bool result;
    if (tree == nullptr || !fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
        result = false;
    } else {
        auto* out = reinterpret_cast<UnkCollisionHit_ovb0198u*>(out_hit);
        // The hit as seen from the other side: the id kept only when flag 0 says it is set, the
        // second vector the reversed normal, flags 0x21 added.
        UnkCollisionHit_ovb0198u hit(query.hit, UnkCollisionHit_ovb0198u::Reversed());
        const CVector3D facing = *dir;
        const f32 d = facing.x * hit.normal.x + facing.y * hit.normal.y + facing.z * hit.normal.z;
        result = d <= max_dot;
        if (result) {
            if (out != nullptr)
                *out = hit;
            if (out_point != nullptr)
                *out_point = reinterpret_cast<const CVector3D&>(hit.point) + CVector3D{0.0f, -bounds.min.y, 0.0f};
        }
    }
    return result;
}
