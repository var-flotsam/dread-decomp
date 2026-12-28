// Unit 2509 (collision contacts): a swept query against a circle shape placed by a transform. A hit is
// offered to the shape's filter, then reported to the sink at the shape's depth.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkCircle2D.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "game/malloc.h"
#include "types.h"

struct UnkWorld;
struct UnkQueryBox;
struct UnkShape2;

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

// What the sweep test fills on a hit: the point, two normals, where along the sweep, and which are set.
struct UnkSweepContact_d56930 {
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepContact_d56930()
        : point(0.0f, 0.0f, 0.0f), normal_a(0.0f, 0.0f, 0.0f), normal_b(0.0f, 0.0f, 0.0f), param(0.0f), flags(0) {}
    UnkSweepContact_d56930(const UnkSweepContact_d56930& o)
        : point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

// What the sink receives: which part of the shape (-1: all of it), the contact and its flags.
struct UnkSweepHit_d56930 {
    s32 id;
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepHit_d56930(s32 id_, const Vec3_d56604& point_, const UnkSweepContact_d56930& c)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(c.flags | 8) {}
    UnkSweepHit_d56930(const UnkSweepHit_d56930& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

struct UnkSweepSink_d56930 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkFlags_d56604 vf_0x10(UnkSweepHit_d56930 hit);
};

// The contact reported to the sink at `point`, for the whole shape.
inline UnkFlags_d56604 Report_d56930(void* sink, const Vec3_d56604& point, const UnkSweepContact_d56930& contact) {
    UnkFlags_d56604 reply = static_cast<UnkSweepSink_d56930*>(sink)->vf_0x10(UnkSweepHit_d56930(-1, point, contact));
    return reply;
}


typedef UnkFlags_d56604 (*UnkShapeFilter_d56930)(void* ctx, const UnkQueryBox* box, UnkShape2* shape, const UnkMtx34* xf,
                                                 UnkSweepContact_d56930* contact);

// The circle shape (type 2): a filter for its hits, then its radius.
struct UnkCircleShape_d56930 {
    u8 pad_0x0[0x58];
    void* filter_ctx;               // 0x58
    UnkShapeFilter_d56930 filter;   // 0x60
    u8 pad_0x68[0x40];
    f32 radius;                     // 0xa8
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkFlags_d56604 fn_7100d56930(UnkWorld* self, const UnkQueryBox* box, UnkShape2* shape, const UnkMtx34* xf, void* arg,
                              u32 arg2) {
    UnkCircleShape_d56930* s = reinterpret_cast<UnkCircleShape_d56930*>(shape);
    UnkFlags_d56604 result = NoFlags_d56604();
    const base::math::CVector2D origin{0.0f, 0.0f};
    UnkCircle2D circle;
    circle.radius = s->radius;
    base::math::CVector2D center = Add2(base::math::CVector2D{xf->m[3], xf->m[7]}, origin);
    circle.x = center.x;
    circle.y = center.y;
    UnkSweepContact_d56930 contact;
    // The query box is the sweep, and the contact the 2D tests' contact, as fn_710012c840 reads them.
    if (fn_710012c840(reinterpret_cast<const UnkSweep2D*>(box), &circle, reinterpret_cast<UnkContact2D*>(&contact),
                      arg2)) {
        UnkSweepContact_d56930 hit = contact;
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
            result = Report_d56930(arg, Add(hit.point, Vec3_d56604(0.0f, 0.0f, depth)), hit);
        }
    }
    return result;
}
