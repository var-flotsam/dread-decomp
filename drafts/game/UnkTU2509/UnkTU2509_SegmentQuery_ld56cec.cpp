// Unit 2509 (collision contacts): a swept query box against a segment shape placed by a transform. A hit is
// offered to the shape's filter, then reported to the sink at the shape's depth.
// Names and layouts are placeholders.
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU110.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

struct UnkWorld;
struct UnkQueryBox;
struct UnkShape1;

static inline UnkFlags_d56604 MakeFlags(u32 bits) {
    UnkFlags_d56604 f;
    f.bits = bits;
    return f;
}

static inline Vec3_d56604 Add(const Vec3_d56604& a, const Vec3_d56604& b) {
    return Vec3_d56604(a.x + b.x, a.y + b.y, a.z + b.z);
}

// What the sweep test fills on a hit: the point, two normals, where along the sweep, and which are set.
struct UnkSegContact_d56cec {
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSegContact_d56cec()
        : point(0.0f, 0.0f, 0.0f), normal_a(0.0f, 0.0f, 0.0f), normal_b(0.0f, 0.0f, 0.0f), param(0.0f), flags(0) {}
    UnkSegContact_d56cec(const UnkSegContact_d56cec& o)
        : point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

// What the sink receives: which part of the shape (-1: all of it), the contact and its flags.
struct UnkSegHit_d56cec {
    s32 id;
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSegHit_d56cec(s32 id_, const Vec3_d56604& point_, const UnkSegContact_d56cec& c)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(c.flags | 8) {}
    UnkSegHit_d56cec(const UnkSegHit_d56cec& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

struct UnkSegSink_d56cec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkFlags_d56604 vf_0x10(UnkSegHit_d56cec hit);
};

// The contact reported to the sink at `point`, for the whole shape.
inline UnkFlags_d56604 Report_d56cec(void* sink, const Vec3_d56604& point, const UnkSegContact_d56cec& contact) {
    UnkFlags_d56604 reply = static_cast<UnkSegSink_d56cec*>(sink)->vf_0x10(UnkSegHit_d56cec(-1, point, contact));
    return reply;
}

typedef UnkFlags_d56604 (*UnkSegFilter_d56cec)(void* ctx, const UnkQueryBox* box, UnkShape1* shape, const UnkMtx34* xf,
                                               UnkSegContact_d56cec* contact);

// The segment shape (type 1): a filter for its hits, then its two end points.
struct UnkSegShape_d56cec {
    u8 pad_0x0[0x58];
    void* filter_ctx;             // 0x58
    UnkSegFilter_d56cec filter;   // 0x60
    u8 pad_0x68[0x40];
    f32 start_x, start_y;  // 0xa8
    f32 end_x, end_y;      // 0xb0
};

UnkFlags_d56604 fn_7100d56cec(UnkWorld* self, const UnkQueryBox* box, UnkShape1* shape, const UnkMtx34* xf, void* arg) {
    UnkSegShape_d56cec* s = reinterpret_cast<UnkSegShape_d56cec*>(shape);
    UnkFlags_d56604 result = NoFlags_d56604();
    const f32 start_x = s->start_x, start_y = s->start_y;
    const f32 end_x = s->end_x, end_y = s->end_y;
    const f32 x = xf->m[3], y = xf->m[7];
    UnkSegment2D placed;
    placed.field_0x10 = -1.0f;
    placed.start.x = start_x + x;
    placed.start.y = start_y + y;
    placed.end.x = end_x + x;
    placed.end.y = end_y + y;
    UnkSegContact_d56cec contact;
    if (fn_710012bcd0(reinterpret_cast<const UnkSweep2D*>(box), &placed, reinterpret_cast<UnkContact2D*>(&contact))) {
        UnkSegContact_d56cec hit = contact;
        if (!arg) {
            result = MakeFlags(3);
        } else {
            f32 depth = xf->m[11];
            if (s->filter) {
                UnkFlags_d56604 verdict = s->filter(s->filter_ctx, box, shape, xf, &hit);
                if (!(verdict.bits & 1)) {
                    result = verdict;
                    return result;
                }
            }
            result = Report_d56cec(arg, Add(Vec3_d56604(0.0f, 0.0f, depth), hit.point), hit);
        }
    }
    return result;
}
