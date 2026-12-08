// Unit 2509 (collision contacts): a swept query against an upright capsule shape placed by a transform. A
// hit is offered to the shape's filter, then reported to the sink at the shape's depth.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

struct UnkWorld;
struct UnkQueryBox;
struct UnkShape8;

static inline UnkFlags_d56604 MakeFlags(u32 bits) {
    UnkFlags_d56604 f;
    f.bits = bits;
    return f;
}

static inline Vec3_d56604 Add(const Vec3_d56604& a, const Vec3_d56604& b) {
    return Vec3_d56604(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline base::math::CVector2D Add2(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return base::math::CVector2D{a.x + b.x, a.y + b.y};
}

static inline base::math::CVector2D Sub2(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return base::math::CVector2D{a.x - b.x, a.y - b.y};
}

// What the sweep test fills on a hit: the point, two normals, where along the sweep, and which are set.
struct UnkSweepContact_d56ec8 {
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepContact_d56ec8()
        : point(0.0f, 0.0f, 0.0f), normal_a(0.0f, 0.0f, 0.0f), normal_b(0.0f, 0.0f, 0.0f), param(0.0f), flags(0) {}
    UnkSweepContact_d56ec8(const UnkSweepContact_d56ec8& o)
        : point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

// What the sink receives: which part of the shape (-1: all of it), the contact and its flags.
struct UnkSweepHit_d56ec8 {
    s32 id;
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepHit_d56ec8(s32 id_, const Vec3_d56604& point_, const UnkSweepContact_d56ec8& c)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(c.flags | 8) {}
    UnkSweepHit_d56ec8(const UnkSweepHit_d56ec8& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

struct UnkSweepSink_d56ec8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkFlags_d56604 vf_0x10(UnkSweepHit_d56ec8 hit);
};

// The contact reported to the sink at `point`, for the whole shape.
inline UnkFlags_d56604 Report_d56ec8(void* sink, const Vec3_d56604& point, const UnkSweepContact_d56ec8& contact) {
    UnkFlags_d56604 reply = static_cast<UnkSweepSink_d56ec8*>(sink)->vf_0x10(UnkSweepHit_d56ec8(-1, point, contact));
    return reply;
}

// The capsule test: the sweep against the segment from `start` to `end` widened by `radius`.
bool fn_710012caa0(const UnkQueryBox* sweep, const base::math::CVector2D* start, const base::math::CVector2D* end,
                   UnkSweepContact_d56ec8* out, u32 arg2, f32 radius);

typedef UnkFlags_d56604 (*UnkShapeFilter_d56ec8)(void* ctx, const UnkQueryBox* box, UnkShape8* shape, const UnkMtx34* xf,
                                                 UnkSweepContact_d56ec8* contact);

// The capsule shape (type 8): a filter for its hits, then its centre, half height and radius.
struct UnkCapsuleShape_d56ec8 {
    u8 pad_0x0[0x58];
    void* filter_ctx;               // 0x58
    UnkShapeFilter_d56ec8 filter;   // 0x60
    u8 pad_0x68[0x40];
    base::math::CVector2D center;   // 0xa8
    f32 half_height;                // 0xb0
    f32 radius;                     // 0xb4
};

UnkFlags_d56604 fn_7100d56ec8(UnkWorld* self, const UnkQueryBox* box, UnkShape8* shape, const UnkMtx34* xf, void* arg,
                              u32 arg2) {
    UnkCapsuleShape_d56ec8* s = reinterpret_cast<UnkCapsuleShape_d56ec8*>(shape);
    UnkFlags_d56604 result = NoFlags_d56604();
    base::math::CVector2D c{s->center.x + xf->m[3], s->center.y + xf->m[7]};
    base::math::CVector2D h{0.0f, s->half_height};
    f32 radius = s->radius;
    UnkSegment2D axis(Sub2(c, h), Add2(h, c));
    UnkSweepContact_d56ec8 contact;
    if (fn_710012caa0(box, &axis.start, &axis.end, &contact, arg2, radius)) {
        UnkSweepContact_d56ec8 hit = contact;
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
            result = Report_d56ec8(arg, Add(hit.point, Vec3_d56604(0.0f, 0.0f, depth)), hit);
        }
    }
    return result;
}
