// Unit 2509 (collision contacts): a swept query against an upright capsule shape placed by a transform. A
// hit is offered to the shape's filter, then reported to the sink at the shape's depth.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkSweepContact.h"
#include "game/UnkSweepSinkOf.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

using base::math::CVector2D;

struct UnkWorld;
struct UnkQueryBox;
struct UnkShape8;
struct UnkSweep2D;
struct UnkContact2D;

// The sweep against the segment from `start` to `end` widened by `radius`.
bool fn_710012caa0(const UnkSweep2D* sweep, const CVector2D* start, const CVector2D* end, f32 radius, UnkContact2D* out,
                   u32 flags);

static inline UnkFlags_d56604 MakeFlags(u32 bits) {
    UnkFlags_d56604 f;
    f.bits = bits;
    return f;
}

static inline Vec3_d56604 Add(const Vec3_d56604& a, const Vec3_d56604& b) {
    return Vec3_d56604(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline CVector2D Add2(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x + b.x, a.y + b.y};
}

static inline CVector2D Sub2(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x - b.x, a.y - b.y};
}

// What the sink receives: which part of the shape (-1: all of it), the contact and its flags.
struct UnkSweepHit_d56ec8 {
    s32 id;
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepHit_d56ec8(s32 id_, const Vec3_d56604& point_, const UnkSweepContact& c, u32 flags_)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(flags_) {}
    UnkSweepHit_d56ec8(const UnkSweepHit_d56ec8& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

// Reports the contact to the sink at `point`, for the whole shape, and keeps the reply in `result`.
static inline void Report_d56ec8(UnkFlags_d56604& result, void* sink, const Vec3_d56604& point,
                                 const UnkSweepContact& contact) {
    result = static_cast<UnkSweepSinkOf<UnkSweepHit_d56ec8>*>(sink)->vf_0x10(
        UnkSweepHit_d56ec8(-1, point, contact, contact.flags | 8));
}

typedef UnkFlags_d56604 (*UnkShapeFilter_d56ec8)(void* ctx, const UnkQueryBox* box, UnkShape8* shape, const UnkMtx34* xf,
                                                 UnkSweepContact* contact);

// A capsule standing on the y axis: its centre, half height and radius.
struct UnkPlacedCapsule_d56ec8 {
    CVector2D center;
    f32 half_height;
    f32 radius;

    // The straight part, from its bottom to its top.
    UnkSegment2D Axis() const {
        const CVector2D half{0.0f, half_height};
        return UnkSegment2D(Sub2(center, half), Add2(half, center));
    }
};

// The capsule shape (type 8): a filter for its hits, then its capsule.
struct UnkCapsuleShape_d56ec8 {
    u8 pad_0x0[0x58];
    void* filter_ctx;               // 0x58
    UnkShapeFilter_d56ec8 filter;   // 0x60
    u8 pad_0x68[0x40];
    UnkPlacedCapsule_d56ec8 capsule;  // 0xa8
};

UnkFlags_d56604 fn_7100d56ec8(UnkWorld* self, const UnkQueryBox* box, UnkShape8* shape, const UnkMtx34* xf, void* arg,
                              u32 arg2) {
    UnkCapsuleShape_d56ec8* s = reinterpret_cast<UnkCapsuleShape_d56ec8*>(shape);
    UnkFlags_d56604 result = NoFlags_d56604();
    UnkPlacedCapsule_d56ec8 placed = s->capsule;
    placed.center = Add2(placed.center, CVector2D{xf->m[3], xf->m[7]});
    UnkSegment2D axis = placed.Axis();
    UnkSweepContact contact;
    if (fn_710012caa0(reinterpret_cast<const UnkSweep2D*>(box), &axis.start, &axis.end, placed.radius,
                      reinterpret_cast<UnkContact2D*>(&contact), arg2)) {
        UnkSweepContact hit = contact;
        if (!arg) {
            result = MakeFlags(3);
        } else {
            f32 depth = xf->GetTranslation().z;
            if (s->filter) {
                UnkFlags_d56604 verdict = s->filter(s->filter_ctx, box, shape, xf, &hit);
                if (!(verdict.bits & 1)) {
                    result = verdict;
                    return result;
                }
            }
            Report_d56ec8(result, arg, Add(Vec3_d56604(0.0f, 0.0f, depth), hit.point), hit);
        }
    }
    return result;
}
