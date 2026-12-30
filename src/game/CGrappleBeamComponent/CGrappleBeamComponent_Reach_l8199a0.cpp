// CGrappleBeamComponent unit: works out how far back along the beam the owner reaches (cut short by the
// collision tree when the reach is checked) and hands the beam's ends to the beam update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "game/CGrappleBeamComponent.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionHit_7101a20ed8.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitSegmentDelta2D.h"
#include "game/UnkNearestHitQuery.h"
#include "game/UnkTU2510.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkGun_b44a2;
void fn_71008350e0(UnkGun_b44a2* self, UnkActor* actor, f32* distance, bool* found);
extern UnkGun_b44a2 g_tunable_gun;

struct UnkTree;
struct UnkBox;

struct UnkGrappleLink_l8199a0 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkGrappleBeam_l8199a0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[8];
    Vector3 dir;  // 0x40
    u8 pad_0x4c[0x230 - 0x4c];
    UnkGrappleLink_l8199a0* link;  // 0x230
};

inline Vector3 operator*(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_71008199a0(UnkGrappleBeam_l8199a0* self) {
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (!tree)
        return;

    f32 distance = 0.0f;
    bool checked = false;
    fn_71008350e0(&g_tunable_gun, self->link ? self->link->actor : nullptr, &distance, &checked);

    const Vector3 position = Position(self->owner);
    Vector3 end = position - distance * self->dir;
    Vector3 origin = position;

    if (checked) {
        UnkHitSegmentDelta2D segment(CVector2D{origin.x, origin.y}, CVector2D{end.x, end.y});
        // The segment query's callback object: the closest hit so far and the segment's origin.
        UnkNearestHitQuery<UnkCollisionHit_7101a20ed8> query(CVector3D{origin.x, origin.y, origin.z});
        if (fn_7100d5c518(tree, 0x80401, reinterpret_cast<const UnkBox*>(&segment), &query, 2)) {
            distance = query.hit.fraction * distance;
            end.x = query.hit.point.x;
            end.y = query.hit.point.y;
        }
    }
    fn_7100819e90(self, &end, &origin, false, distance, distance, distance);
}
