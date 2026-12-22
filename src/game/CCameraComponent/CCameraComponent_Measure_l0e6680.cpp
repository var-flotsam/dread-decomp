// Unit 2691 (camera component): casts from a point to the left and right along the camera area's collision
// shape and reports the width between the two hits and the room ahead and behind in the facing direction.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkQueryBox.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkWorld;
struct UnkShape_7100d56604;
UnkFlags_d56604 fn_7100d56604(UnkWorld* self, const UnkQueryBox* box, UnkShape_7100d56604* shape,
                              const UnkMtx34* xf, void* arg, u32 arg2);

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

// A ray from a point to a far target, with its direction.
struct UnkRay_l0e6680 {
    CVector2D from;
    CVector2D to;
    CVector2D dir;
    UnkRay_l0e6680(const CVector2D& start, f32 targetX)
        : from{start.x, start.y}, to{targetX, 0.0f}, dir{to.x - from.x, to.y - from.y} {}
};

// What the ray hit (vtable g_unk_7101a22c60).
struct UnkRayHit_l0e6680 {
    void** vtable;
    s32 field_0x8;
    CVector3D point;
    CVector3D normal;
    f32 field_0x24;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    UnkRayHit_l0e6680()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), point{0, 0, 0}, normal{0, 0, 0}, field_0x24(0), field_0x28(0),
          field_0x2c(0), field_0x30(0), field_0x34(0) {}
};

struct UnkCameraCollider_l0e6680 {
    u8 pad_0x0[0x158];
    UnkShape* shape;  // 0x158
};

struct UnkCameraArea_l0e6680 {
    u8 pad_0x0[0x10];
    UnkCameraCollider_l0e6680* collider;  // 0x10
};

struct UnkCamera_l0e6680 {
    u8 pad_0x0[0xc38];
    UnkCameraArea_l0e6680* area;  // 0xc38
};

static inline UnkFlags_d56604 Cast(UnkShapeTester_A5_b68* tester, const UnkRay_l0e6680& ray, UnkShape* shape,
                                   const base::math::Matrix44& xf, UnkRayHit_l0e6680* hit) {
    return fn_7100d56604(reinterpret_cast<UnkWorld*>(tester), reinterpret_cast<const UnkQueryBox*>(&ray),
                         reinterpret_cast<UnkShape_7100d56604*>(shape), reinterpret_cast<const UnkMtx34*>(&xf), hit,
                         2);
}

bool fn_71010e6680(UnkCamera_l0e6680* self, const CVector3D* position, const f32* facing, f32* ahead, f32* behind,
                   f32* width) {
    UnkCameraArea_l0e6680* area = self->area;
    if (area) {
        UnkCameraCollider_l0e6680* collider = area->collider;
        if (collider) {
            CVector2D pos;
            fn_710007b430(&pos, position);
            UnkShape* shape = collider->shape;
            UnkShapeTester_A5_b68* tester = Tester();
            base::math::Matrix44 xf = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider));

            UnkRay_l0e6680 left(pos, -100000.0f);
            UnkRayHit_l0e6680 leftHit;
            UnkFlags_d56604 leftResult = Cast(tester, left, shape, xf, &leftHit);
            if (leftResult.bits & 1) {
                UnkRay_l0e6680 right(pos, 100000.0f);
                UnkRayHit_l0e6680 rightHit;
                UnkFlags_d56604 rightResult = Cast(tester, right, shape, xf, &rightHit);
                if (rightResult.bits & 1) {
                    CVector2D leftEdge;
                    fn_710007b430(&leftEdge, &leftHit.point);
                    CVector2D rightEdge;
                    fn_710007b430(&rightEdge, &rightHit.point);
                    *width = rightEdge.x - leftEdge.x;
                    *ahead = *facing > 0.0f ? rightEdge.x - pos.x : pos.x - leftEdge.x;
                    *behind = *facing > 0.0f ? pos.x - leftEdge.x : rightEdge.x - pos.x;
                    return true;
                }
            }
        }
    }
    return false;
}
