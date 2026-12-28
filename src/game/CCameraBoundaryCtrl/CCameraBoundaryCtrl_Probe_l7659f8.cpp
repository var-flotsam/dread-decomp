// CCameraBoundaryCtrl unit: casts eight rays (four vertical, four horizontal) between the corners of the controller's
// box against a collision shape and writes into out how far the hits lie from the rays' ends, picked by which rays
// hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkTU2509.h"
#include "game/UnkTU365.h"
#include "game/UnkTU55.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkBoundaryShape_l7659f8 {
    u8 pad_0x0[0x158];
    UnkShape_7100d56604* field_0x158;
};

struct UnkBoundaryCollider_l7659f8 {
    u8 pad_0x0[0x10];
    UnkBoundaryShape_l7659f8* field_0x10;
};

struct UnkBoundaryEntity_l7659f8 {
    u8 pad_0x0[0xc38];
    UnkBoundaryCollider_l7659f8* field_0xc38;
};

struct UnkBoundaryOwner_l7659f8 {
    u8 pad_0x0[0x10];
    UnkBoundaryEntity_l7659f8* field_0x10;
};

struct UnkCameraBoundary_l7659f8 {
    u8 pad_0x0[0xb0];
    UnkBoundaryOwner_l7659f8* field_0xb0;
    u8 pad_0xb8[0x1d8 - 0xb8];
    f32 field_0x1d8;
    f32 field_0x1dc;
    u8 pad_0x1e0[0x4];
    f32 field_0x1e4;
    u8 pad_0x1e8[0xc];
    f32 field_0x1f4;
};

// One ray: from a point to a point, and where it hit.
struct UnkBoundaryRay_l7659f8 {
    CVector2D from;
    CVector2D to;
    CVector2D hitPos;
    CVector2D field_0x18;
    UnkBoundaryRay_l7659f8(f32 x0, f32 y0, f32 x1, f32 y1)
        : from{x0, y0}, to{x1, y1}, hitPos{g_unk_7101647780.x, g_unk_7101647780.y},
          field_0x18{g_unk_7101647780.x, g_unk_7101647780.y} {}

    void SetHeight(f32 y) {
        from.y = y;
        to.y = y;
    }
};

// The segment handed to the shape query.
struct UnkRayBox_l7659f8 {
    CVector2D from;
    CVector2D to;
    CVector2D dir;
};

// The query's hit record (vtable at 0x7101a22c60).
struct UnkRayHit_l7659f8 {
    void** vtable;
    s32 field_0x8;
    CVector3D pos;
    CVector3D field_0x18;
    CVector3D field_0x24;
    u32 field_0x30;
    u32 field_0x34;
    UnkRayHit_l7659f8()
        : vtable(g_unk_7101a22c60 + 2), field_0x8(-1), pos{0, 0, 0}, field_0x18{0, 0, 0}, field_0x24{0, 0, 0},
          field_0x30(0), field_0x34(0) {}
};

static inline UnkShapeTester_A5_b68* Tester() {
    UnkShapeTester_A5_b68* t = g_unk_71726a47a0;
    if (!t) {
        t = static_cast<UnkShapeTester_A5_b68*>(AllocateObject(8, 0x3f));
        fn_7100d5134c(t);
        g_unk_71726a47a0 = t;
    }
    return t;
}

static inline f32 Abs(f32 v) {
    return __builtin_fabsf(v);
}

// Everything a probe needs: the shared tester, the shape and its placement, and the query's records.
struct UnkRayQuery_l7659f8 {
    UnkShapeTester_A5_b68* tester;
    UnkShape_7100d56604* shape;
    const base::math::Matrix44* placement;
    UnkRayBox_l7659f8* box;
    UnkRayHit_l7659f8* hit;
};

inline UnkFlags_d56604 CastRay_l7659f8(const UnkRayQuery_l7659f8& q, const UnkBoundaryRay_l7659f8& ray) {
    q.box->from.x = ray.from.x;
    q.box->from.y = ray.from.y;
    q.box->to.x = ray.to.x;
    q.box->to.y = ray.to.y;
    q.box->dir = q.box->to - q.box->from;
    return fn_7100d56604(reinterpret_cast<UnkWorld*>(q.tester), reinterpret_cast<const UnkQueryBox*>(q.box), q.shape,
                         reinterpret_cast<const UnkMtx34*>(q.placement), q.hit, 2);
}

// Keeps the hit of a vertical ray and how far it lies from the ray's end, in y.
inline void TakeVerticalHit_l7659f8(const UnkRayHit_l7659f8& hit, UnkBoundaryRay_l7659f8& ray, f32& offset) {
    fn_710007b444(&ray.hitPos, reinterpret_cast<const UnkVec3*>(&hit.pos));
    fn_710007b444(&ray.field_0x18, reinterpret_cast<const UnkVec3*>(&hit.field_0x24));
    offset = ray.hitPos.y - ray.to.y;
}

// Keeps the hit of a horizontal ray and how far it lies from the ray's end, in x. False, and no position kept,
// when the hit's vector at 0x24 is longer in y than in x.
inline bool TakeHorizontalHit_l7659f8(const UnkRayHit_l7659f8& hit, UnkBoundaryRay_l7659f8& ray, f32& offset) {
    fn_710007b444(&ray.field_0x18, reinterpret_cast<const UnkVec3*>(&hit.field_0x24));
    if (Abs(ray.field_0x18.x) >= Abs(ray.field_0x18.y)) {
        fn_710007b444(&ray.hitPos, reinterpret_cast<const UnkVec3*>(&hit.pos));
        offset = ray.hitPos.x - ray.to.x;
        return true;
    }
    return false;
}

void fn_71007659f8(UnkCameraBoundary_l7659f8* self, CVector3D* out, s32 axes) {
    const f32 x0 = self->field_0x1d8;
    const f32 x1 = self->field_0x1e4;
    const f32 y0 = self->field_0x1dc;
    const f32 y1 = self->field_0x1f4;
    const f32 maxGapX = (x0 - x1) * 0.5f;
    const f32 maxGapY = (y0 - y1) * 0.675f;
    const f32 midY = (y0 + y1) * 0.5f;
    f32 offsets[8] = {};
    UnkBoundaryRay_l7659f8 rays[8] = {
        {x1, y1, x1, y0}, {x0, y1, x0, y0}, {x1, y0, x1, y1}, {x0, y0, x0, y1},
        {x0, y0, x1, y0}, {x0, y1, x1, y1}, {x1, y0, x0, y0}, {x1, y1, x0, y1},
    };
    UnkShape_7100d56604* shape = self->field_0xb0->field_0x10->field_0xc38->field_0x10->field_0x158;
    UnkShapeTester_A5_b68* tester = Tester();
    UnkBoundaryCollider_l7659f8* collider = self->field_0xb0->field_0x10->field_0xc38;
    base::math::Matrix44 m = fn_7100d36a2c(reinterpret_cast<UnkShape*>(collider ? collider->field_0x10 : nullptr));
    UnkRayHit_l7659f8 hit;
    UnkRayBox_l7659f8 box = {};
    const UnkRayQuery_l7659f8 q = {tester, shape, &m, &box, &hit};
    u8 hits = 0;

    if (axes == 1 || axes == 3) {
        for (s32 i = 3; i >= 0; --i) {
            if (CastRay_l7659f8(q, rays[i]).bits & 1) {
                TakeVerticalHit_l7659f8(hit, rays[i], offsets[i]);
                hits |= 1 << i;
            }
        }
        if (Abs(offsets[0] - offsets[1]) > maxGapY) {
            if (offsets[0] > offsets[1]) {
                offsets[1] = 0.0f;
                hits &= ~2;
            } else {
                offsets[0] = 0.0f;
                hits &= ~1;
            }
        }
        if (Abs(offsets[2] - offsets[3]) > maxGapY) {
            if (offsets[2] < offsets[3]) {
                offsets[3] = 0.0f;
                hits &= ~8;
            } else {
                offsets[2] = 0.0f;
                hits &= ~4;
            }
        }
    }

    if (axes == 2 || axes == 3) {
        for (s32 i = 7; i >= 4; --i) {
            if (CastRay_l7659f8(q, rays[i]).bits & 1) {
                if (TakeHorizontalHit_l7659f8(hit, rays[i], offsets[i]))
                    hits |= 1 << i;
            }
        }
        if (Abs(offsets[4] - offsets[5]) > maxGapX) {
            if (hits != 0x18 && static_cast<u8>(hits & 8) == 0 && offsets[4] > offsets[5]) {
                offsets[4] = 0.0f;
                hits &= ~0x10;
                rays[4].SetHeight(midY);
                if (CastRay_l7659f8(q, rays[4]).bits & 1) {
                    if (TakeHorizontalHit_l7659f8(hit, rays[4], offsets[4]))
                        hits |= 0x10;
                }
            } else if (hits != 0x22 && static_cast<u8>(hits & 2) == 0) {
                offsets[5] = 0.0f;
                hits &= ~0x20;
                rays[5].SetHeight(midY);
                if (CastRay_l7659f8(q, rays[5]).bits & 1) {
                    if (TakeHorizontalHit_l7659f8(hit, rays[5], offsets[5]))
                        hits |= 0x20;
                }
            }
        }
        if (Abs(offsets[6] - offsets[7]) > maxGapX) {
            if (hits != 0x81 && static_cast<u8>(hits & 2) == 0 && offsets[6] > offsets[7]) {
                offsets[7] = 0.0f;
                hits &= ~0x80;
                rays[7].SetHeight(midY);
                if (CastRay_l7659f8(q, rays[7]).bits & 1) {
                    if (TakeHorizontalHit_l7659f8(hit, rays[7], offsets[7]))
                        hits |= 0x80;
                }
            } else if (hits != 0x44 && static_cast<u8>(hits & 4) == 0) {
                offsets[6] = 0.0f;
                hits &= ~0x40;
                rays[6].SetHeight(midY);
                if (CastRay_l7659f8(q, rays[6]).bits & 1) {
                    if (TakeHorizontalHit_l7659f8(hit, rays[6], offsets[6]))
                        hits |= 0x40;
                }
            }
        }
        if (hits < 0x10) {
            for (s32 i = 7; i >= 4; --i) {
                rays[i].SetHeight(midY);
                if (CastRay_l7659f8(q, rays[i]).bits & 1) {
                    if (TakeHorizontalHit_l7659f8(hit, rays[i], offsets[i]))
                        hits |= 1 << i;
                }
            }
        }
    }

    out->x = g_unk_7101647790.x;
    out->y = g_unk_7101647790.y;
    out->z = g_unk_7101647790.z;
    switch (hits) {
    case 0:
        break;
    case 0x88:
    case 0x8c:
        if (Abs(rays[7].field_0x18.x) >= Abs(rays[3].field_0x18.y))
            out->x = offsets[7];
        else
            out->y = offsets[3];
        break;
    case 0x24:
    case 0x2c:
        if (Abs(rays[5].field_0x18.x) >= Abs(rays[2].field_0x18.y))
            out->x = offsets[5];
        else
            out->y = offsets[2];
        break;
    case 0x42:
    case 0x43:
        if (Abs(rays[6].field_0x18.x) >= Abs(rays[1].field_0x18.y) &&
            (Abs(rays[1].field_0x18.x) > Abs(rays[1].field_0x18.y) || rays[1].hitPos.y < midY))
            out->x = offsets[6];
        else
            out->y = offsets[1];
        break;
    case 0x11:
    case 0x13:
        if (Abs(rays[4].field_0x18.x) >= Abs(rays[0].field_0x18.y) &&
            (Abs(rays[0].field_0x18.x) > Abs(rays[0].field_0x18.y) || rays[0].hitPos.y < midY))
            out->x = offsets[4];
        else
            out->y = offsets[0];
        break;
    default:
        out->x = (offsets[4] > offsets[5] ? offsets[4] : offsets[5]) + (offsets[6] < offsets[7] ? offsets[6] : offsets[7]);
        out->y = (offsets[0] < offsets[1] ? offsets[0] : offsets[1]) + (offsets[2] > offsets[3] ? offsets[2] : offsets[3]);
        break;
    }
}
