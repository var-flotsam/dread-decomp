// Unit 2509 (collision contacts): a swept query against an oriented box shape placed and turned by a
// transform. A hit is offered to the shape's filter, then reported to the sink at the shape's depth.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/spatial/COBox2D.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "types.h"

struct UnkWorld;
struct UnkQueryBox;
struct UnkShape40;
struct UnkSegment2D;
struct UnkOrientedBox2D;
struct UnkContact2D;

bool fn_710012bb00(const UnkSegment2D* segment, const UnkOrientedBox2D* box, UnkContact2D* out);

static inline UnkFlags_d56604 MakeFlags(u32 bits) {
    UnkFlags_d56604 f;
    f.bits = bits;
    return f;
}

inline Vec3_d56604 Add(const Vec3_d56604& a, const Vec3_d56604& b) {
    return Vec3_d56604(a.x + b.x, a.y + b.y, a.z + b.z);
}

// What the sweep test fills on a hit: the point, two normals, where along the sweep, and which are set.
struct UnkSweepContact_d570cc {
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepContact_d570cc()
        : point(0.0f, 0.0f, 0.0f), normal_a(0.0f, 0.0f, 0.0f), normal_b(0.0f, 0.0f, 0.0f), param(0.0f), flags(0) {}
    UnkSweepContact_d570cc(const UnkSweepContact_d570cc& o)
        : point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

// What the sink receives: which part of the shape (-1: all of it), the contact and its flags.
struct UnkSweepHit_d570cc {
    s32 id;
    Vec3_d56604 point;
    Vec3_d56604 normal_a;
    Vec3_d56604 normal_b;
    f32 param;
    u32 flags;

    UnkSweepHit_d570cc(s32 id_, const Vec3_d56604& point_, const UnkSweepContact_d570cc& c, u32 flags_)
        : id(id_), point(point_), normal_a(c.normal_a), normal_b(c.normal_b), param(c.param), flags(flags_) {}
    UnkSweepHit_d570cc(const UnkSweepHit_d570cc& o)
        : id(o.id), point(o.point), normal_a(o.normal_a), normal_b(o.normal_b), param(o.param), flags(o.flags) {}
};

struct UnkSweepSink_d570cc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkFlags_d56604 vf_0x10(UnkSweepHit_d570cc hit);
};

// The contact reported to the sink at `point`, for the whole shape.
inline UnkFlags_d56604 Report_d570cc(void* sink, const Vec3_d56604& point, const UnkSweepContact_d570cc& contact) {
    UnkFlags_d56604 reply = static_cast<UnkSweepSink_d570cc*>(sink)->vf_0x10(UnkSweepHit_d570cc(-1, point, contact, contact.flags | 8));
    return reply;
}

// The shape's oriented box, copied member by member.
struct UnkPlacement2D : base::spatial::COBox2D {
    UnkPlacement2D(const UnkPlacement2D& o)
        : COBox2D{{o.center.x, o.center.y}, {o.axis_x.x, o.axis_x.y}, {o.axis_y.x, o.axis_y.y},
                  {o.size.x, o.size.y}, o.offset, o.angle} {}
};

typedef UnkFlags_d56604 (*UnkShapeFilter_d570cc)(void* ctx, const UnkQueryBox* box, UnkShape40* shape, const UnkMtx34* xf,
                                                 UnkSweepContact_d570cc* contact);

// The oriented box shape (type 0x40): a filter for its hits, then its box.
struct UnkBoxShape_d570cc {
    u8 pad_0x0[0x58];
    void* filter_ctx;               // 0x58
    UnkShapeFilter_d570cc filter;   // 0x60
    u8 pad_0x68[0x40];
    UnkPlacement2D box;             // 0xa8
};

// The box test also receives the query's fourth argument, which it does not read.
typedef bool (*UnkBoxTest_d570cc)(const UnkSegment2D*, const UnkOrientedBox2D*, UnkContact2D*, u32);

UnkFlags_d56604 fn_7100d570cc(UnkWorld* self, const UnkQueryBox* box, UnkShape40* shape, const UnkMtx34* xf, void* arg,
                              u32 arg2) {
    UnkBoxShape_d570cc* s = reinterpret_cast<UnkBoxShape_d570cc*>(shape);
    UnkFlags_d56604 result = NoFlags_d56604();
    UnkPlacement2D placed = s->box;
    f32 dx = xf->m[3];
    f32 dy = xf->m[7];
    placed.center.x = dx + placed.center.x;
    placed.center.y = dy + placed.center.y;
    SetOBox2DAngleAndRebuildAxes(&placed, fn_7100076acc(reinterpret_cast<const Transform*>(xf)).z + placed.angle);
    UnkSweepContact_d570cc contact;
    if (reinterpret_cast<UnkBoxTest_d570cc>(&fn_710012bb00)(reinterpret_cast<const UnkSegment2D*>(box),
                                                             reinterpret_cast<const UnkOrientedBox2D*>(&placed),
                                                             reinterpret_cast<UnkContact2D*>(&contact), arg2)) {
        UnkSweepContact_d570cc hit = contact;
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
            result = Report_d570cc(arg, Add(Vec3_d56604(0.0f, 0.0f, depth), hit.point), hit);
        }
    }
    return result;
}
