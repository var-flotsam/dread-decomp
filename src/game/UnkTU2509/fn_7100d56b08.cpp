// Unit 2509 (collision contacts): a swept query box against a box shape placed by a transform. A hit is
// offered to the shape's filter, then reported to the sink at the shape's depth.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIdSweepContact.h"
#include "game/UnkSweepContact.h"
#include "game/UnkSweepSinkOf.h"
#include "game/logic/collision/UnkShapeQuery_d56604.h"
#include "game/malloc.h"
#include "types.h"

struct UnkWorld;
struct UnkQueryBox;

static inline UnkFlags_d56604 MakeFlags(u32 bits) {
    UnkFlags_d56604 f;
    f.bits = bits;
    return f;
}

static inline Vec3_d56604 Add(const Vec3_d56604& a, const Vec3_d56604& b) {
    return Vec3_d56604(a.x + b.x, a.y + b.y, a.z + b.z);
}

// Reports the contact to the sink at `point`, for the whole shape, and keeps the reply in `result`.
static inline void Report_d56b08(UnkFlags_d56604& result, void* sink, const Vec3_d56604& point,
                                 const UnkSweepContact& contact) {
    result = static_cast<UnkSweepSinkOf<UnkIdSweepContact>*>(sink)->vf_0x10(
        UnkIdSweepContact(-1, point, contact, contact.flags | 8));
}

struct UnkBox_d56b08 {
    f32 min_x, min_y, max_x, max_y;

    UnkBox_d56b08(const UnkBox_d56b08& o) : min_x(o.min_x), min_y(o.min_y), max_x(o.max_x), max_y(o.max_y) {}

    void Move(f32 dx, f32 dy) {
        min_x = dx + min_x;
        min_y = dy + min_y;
        max_x = dx + max_x;
        max_y = dy + max_y;
    }
};

struct UnkShape4;
typedef UnkFlags_d56604 (*UnkShapeFilter_d56b08)(void* ctx, const UnkQueryBox* box, UnkShape4* shape, const UnkMtx34* xf,
                                                 UnkSweepContact* contact);

// The box shape (type 4): a filter for its hits, then its two corners.
struct UnkBoxShape_d56b08 {
    u8 pad_0x0[0x58];
    void* filter_ctx;               // 0x58
    UnkShapeFilter_d56b08 filter;   // 0x60
    u8 pad_0x68[0x40];
    UnkBox_d56b08 box;  // 0xa8
};

UnkFlags_d56604 fn_7100d56b08(UnkWorld* self, const UnkQueryBox* box, UnkShape4* shape, const UnkMtx34* xf, void* arg,
                       u32 arg2) {
    UnkBoxShape_d56b08* s = reinterpret_cast<UnkBoxShape_d56b08*>(shape);
    UnkFlags_d56604 result = NoFlags_d56604();
    UnkBox_d56b08 placed = s->box;
    placed.Move(xf->m[3], xf->m[7]);
    UnkSweepContact contact;
    if (fn_710012b7f0(reinterpret_cast<const UnkSweep2D*>(box), reinterpret_cast<const UnkBox2D*>(&placed),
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
            Report_d56b08(result, arg, Add(hit.point, Vec3_d56604(0.0f, 0.0f, depth)), hit);
        }
    }
    return result;
}
