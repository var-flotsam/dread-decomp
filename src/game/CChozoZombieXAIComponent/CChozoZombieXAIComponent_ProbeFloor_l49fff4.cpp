// CChozoZombieXAIComponent's unit: after the base update, probes the collision tree from the target down along
// the owner's up axis (800 units); a floor hit within 10 of the AI's path points sets the output value to 700.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionHit48.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTree;
struct UnkBox;
struct UnkUnit108List_A1_b73;
struct UnkUnit108Point_A1_b73;

// The AI's path: its points (12-byte entries) and whether it closes on itself.
struct UnkPath_l49fff4 {
    CVector3D* data;
    u32 count;
    u8 pad_0xc[0x20];
    bool closed;  // 0x2c

    // The path's segments: one fewer than its points unless it is closed.
    u32 SegmentCount() const { return count - (!closed && count != 0); }
};

struct UnkZombieAI_l49fff4 {
    u8 pad_0x0[0x68];
    UnkPath_l49fff4 path;  // 0x68
};

struct UnkZombieX_l49fff4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkZombieXOut_l49fff4 {
    u32 field_0x0;
    f32 value;  // 0x4
};

void fn_7101106ae8(UnkZombieX_l49fff4* self, UnkZombieXOut_l49fff4* out);

static inline CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

void fn_710049fff4(UnkZombieX_l49fff4* self, UnkZombieXOut_l49fff4* out) {
    fn_7101106ae8(self, out);
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target || !target->field_0x208 || fn_71009e12d0(target->field_0x208))
        return;

    CVector2D from = {target->field_0x44, target->field_0x54};
    const base::math::Matrix44& m =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(fn_7100d7c990(self->owner)->field_0x38));
    CVector2D up = {m.m[1], m.m[5]};
    UnkHitSegment2D segment(from, from - up * 800.0f);
    UnkNearestHitQuery<UnkCollisionHit48> query(Position(target));
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
        return;

    CVector3D floor = query.hit.point;
    UnkPath_l49fff4& path = static_cast<UnkZombieAI_l49fff4*>(self->owner->field_0x240)->path;
    if (path.SegmentCount() != 0) {
        CVector2D p;
        fn_710007b430(&p, &floor);
        if (fn_7100118b1c(reinterpret_cast<const UnkUnit108List_A1_b73*>(&path),
                          reinterpret_cast<const UnkUnit108Point_A1_b73*>(&p), 10.0f))
            out->value = 700.0f;
    }
}
