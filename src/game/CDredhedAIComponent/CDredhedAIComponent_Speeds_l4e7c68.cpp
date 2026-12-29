// CDredhedAIComponent's unit (tools/tu_map.py 775): after the base speeds, with a target that is not on a
// magnet-spider pose track and is detected, casts a segment 800 units along the target's up axis; when it hits
// close enough below the target and by the AI's path, the second speed becomes 210. Without a target the two
// speeds become 260 and 300 when the owner's attack component says so.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCollisionHit48.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegment2D.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU108.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "reflected/CCharClassMagnetSpiderPoseTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTree;
struct UnkBox;
struct UnkUnit108List_A1_b73;
struct UnkUnit108Point_A1_b73;

// The AI's path: its points (12-byte entries) and whether it closes on itself.
struct UnkPath_l4e7c68 {
    CVector3D* data;
    u32 count;
    u8 pad_0xc[0x20];
    bool closed;  // 0x2c

    // The path's segments: one fewer than its points unless it is closed.
    u32 SegmentCount() const { return count - (!closed && count != 0); }
};

struct UnkDredhedOwnerAI_l4e7c68 {
    u8 pad_0x0[0x68];
    UnkPath_l4e7c68 path;  // 0x68
};

struct UnkDredhedAI_l4e7c68 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkDredhedSpeeds_l4e7c68 {
    f32 field_0x0;
    f32 field_0x4;
};

struct UnkZombieX_l49fff4;
struct UnkZombieXOut_l49fff4;
void fn_7101106ae8(UnkZombieX_l49fff4* self, UnkZombieXOut_l49fff4* out);

static inline CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

void fn_71004e7c68(UnkDredhedAI_l4e7c68* self, UnkDredhedSpeeds_l4e7c68* speeds) {
    fn_7101106ae8(reinterpret_cast<UnkZombieX_l49fff4*>(self), reinterpret_cast<UnkZombieXOut_l49fff4*>(speeds));
    if (UnkActor* target = fn_7100d7c990(self->owner)) {
        auto* animation = static_cast<UnkAnimationComponent*>(target->field_0x220);
        if (animation && fn_710117b348(animation, CCharClassMagnetSpiderPoseTrack::refl_GetClass()))
            return;
        if (target->field_0x208 && fn_71009e12d0(target->field_0x208)) {
            CVector2D from = {target->field_0x44, target->field_0x54};
            const base::math::Matrix44& m =
                fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(fn_7100d7c990(self->owner)->field_0x38));
            CVector2D up = {m.m[1], m.m[5]};
            UnkHitSegment2D segment(from, from - up * 800.0f);
            UnkNearestHitQuery<UnkCollisionHit48> query(Position(target));
            UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
            if (!fn_7100d5c518(tree, 0x80409, reinterpret_cast<const UnkBox*>(&segment), &query, 2))
                return;

            CVector3D floor;
            floor.x = query.hit.point.x;
            floor.y = query.hit.point.y;
            floor.z = query.hit.point.z;
            UnkPath_l4e7c68& path = static_cast<UnkDredhedOwnerAI_l4e7c68*>(self->owner->field_0x240)->path;
            if (path.SegmentCount() != 0) {
                f32 height = from.y - floor.y;
                CVector2D p;
                fn_710007b430(&p, &floor);
                bool on_path = fn_7100118b1c(reinterpret_cast<const UnkUnit108List_A1_b73*>(&path),
                                             reinterpret_cast<const UnkUnit108Point_A1_b73*>(&p),
                                             self->owner->field_0x37c);
                if (height <= 300.0f && on_path)
                    speeds->field_0x4 = 210.0f;
            }
            return;
        }
    }
    if (self->owner->field_0x278 && fn_7101136308(self->owner->field_0x278)) {
        speeds->field_0x0 = 260.0f;
        speeds->field_0x4 = 300.0f;
    }
}
