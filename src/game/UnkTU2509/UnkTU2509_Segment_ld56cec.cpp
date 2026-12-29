// Unit 2509 (collision contacts): a swept query against a segment shape placed by a transform. A hit is
// offered to the shape's filter, then reported to the sink at the shape's depth.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkSegment2D.h"
#include "game/UnkSweepContact.h"
#include "game/UnkSweepSinkOf.h"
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

// What the sink receives: which part of the shape (-1: all of it), the contact and its flags.
struct UnkSweepHit_d56cec {
    s32 id;
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepHit_d56cec(s32 id_, const Vec3_d56604& point_, const UnkSweepContact& c, u32 flags_)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(flags_) {}
    UnkSweepHit_d56cec(const UnkSweepHit_d56cec& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

// Reports the contact to the sink at `point`, for the whole shape, and keeps the reply in `result`.
static inline void Report_d56cec(UnkFlags_d56604& result, void* sink, const Vec3_d56604& point,
                                 const UnkSweepContact& contact) {
    result = static_cast<UnkSweepSinkOf<UnkSweepHit_d56cec>*>(sink)->vf_0x10(
        UnkSweepHit_d56cec(-1, point, contact, contact.flags | 8));
}

typedef UnkFlags_d56604 (*UnkShapeFilter_d56cec)(void* ctx, const UnkQueryBox* box, UnkShape1* shape, const UnkMtx34* xf,
                                                 UnkSweepContact* contact);

// The segment shape's own segment: a copy forgets the cached length.
struct UnkPlacedSegment_d56cec {
    f32 start_x, start_y;
    f32 end_x, end_y;
    f32 length;

    UnkPlacedSegment_d56cec(const UnkPlacedSegment_d56cec& o)
        : start_x(o.start_x), start_y(o.start_y), end_x(o.end_x), end_y(o.end_y), length(-1.0f) {}

    void Move(f32 dx, f32 dy) {
        start_x = dx + start_x;
        start_y = dy + start_y;
        end_x = dx + end_x;
        end_y = dy + end_y;
    }
};

// The segment shape (type 1): a filter for its hits, then its segment.
struct UnkSegmentShape_d56cec {
    u8 pad_0x0[0x58];
    void* filter_ctx;               // 0x58
    UnkShapeFilter_d56cec filter;   // 0x60
    u8 pad_0x68[0x40];
    UnkPlacedSegment_d56cec segment;  // 0xa8
};

UnkFlags_d56604 fn_7100d56cec(UnkWorld* self, const UnkQueryBox* box, UnkShape1* shape, const UnkMtx34* xf, void* arg) {
    UnkSegmentShape_d56cec* s = reinterpret_cast<UnkSegmentShape_d56cec*>(shape);
    UnkFlags_d56604 result = NoFlags_d56604();
    UnkPlacedSegment_d56cec placed = s->segment;
    placed.Move(xf->m[3], xf->m[7]);
    UnkSweepContact contact;
    if (fn_710012bcd0(reinterpret_cast<const UnkSweep2D*>(box), reinterpret_cast<const UnkSegment2D*>(&placed),
                      reinterpret_cast<UnkContact2D*>(&contact))) {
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
            Report_d56cec(result, arg, Add(Vec3_d56604(0.0f, 0.0f, depth), hit.point), hit);
        }
    }
    return result;
}
