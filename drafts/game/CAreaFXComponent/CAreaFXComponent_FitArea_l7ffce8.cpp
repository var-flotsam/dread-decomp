// CAreaFXComponent unit: fits the effect's rectangle to the walls, the slopes and the ceiling around it, moving
// it (and the offset kept with it) by less than a tile, and returns a copy of the fitted rectangle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "game/CAreaFXComponent.h"
#include "game/UnkAreaFXPoint_ovb0081.h"
#include "game/UnkAreaFXResult_A5_b66.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBox2D.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "types.h"

using base::math::CVector2D;

struct UnkAreaFXPointPair_l7fdee0 {
    UnkAreaFXPoint_ovb0081 first;
    UnkAreaFXPoint_ovb0081 second;
};

UnkAreaFXPointPair_l7fdee0 fn_71007fdee0(const UnkAreaFXRecord_A5_b66& rect, void* a, void* b, void* c);

struct UnkAreaFXResultPair_A5_b66 {
    UnkAreaFXResult_A5_b66 first;
    UnkAreaFXResult_A5_b66 second;
};

struct UnkHitRef_l7ffce8 {
    base::RefCounted* ptr;

    UnkHitRef_l7ffce8() : ptr(nullptr) {}
    ~UnkHitRef_l7ffce8() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l7ffce8 {
    f32 x, y, z;
    UnkHitVec_l7ffce8(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

#pragma pack(push, 4)
// A collision hit (0x48 bytes).
struct UnkCollisionHit_l7ffce8 {
    UnkHitRef_l7ffce8 object;
    UnkHitRef_l7ffce8 field_0x8;
    s32 id;
    UnkHitVec_l7ffce8 point;
    UnkHitVec_l7ffce8 field_0x20;
    UnkHitVec_l7ffce8 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;
    u32 pad_0x44;

    UnkCollisionHit_l7ffce8()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
#pragma pack(pop)
static_assert(sizeof(UnkCollisionHit_l7ffce8) == 0x48, "UnkCollisionHit_l7ffce8 layout");
static_assert(__builtin_offsetof(UnkCollisionHit_l7ffce8, normal) == 0x2c, "UnkCollisionHit_l7ffce8 layout");

// The segment query's callback object: the closest hit so far.
struct UnkHitQuery_l7ffce8 {
    void** vtable;
    UnkCollisionHit_l7ffce8 hit;

    UnkHitQuery_l7ffce8() : vtable(g_unk_7101a20ed8 + 2) {}
    ~UnkHitQuery_l7ffce8() { vtable = g_unk_7101a20ed8 + 2; }
};

// The shape query's callback object: up to 128 hits.
struct UnkHitList_l7ffce8 {
    void** vtable;
    u32 count;
    u8 storage[128 * sizeof(UnkCollisionHit_l7ffce8)];  // 0xc

    UnkCollisionHit_l7ffce8* begin() { return reinterpret_cast<UnkCollisionHit_l7ffce8*>(storage); }
    UnkCollisionHit_l7ffce8* end() { return begin() + count; }

    UnkHitList_l7ffce8() : vtable(g_unk_7101a23c80 + 2), count(0) {}
    ~UnkHitList_l7ffce8() {
        vtable = g_unk_7101a23c80 + 2;
        for (u64 i = 0; i < count; i++)
            begin()[i].~UnkCollisionHit_l7ffce8();
        count = 0;
    }
};
static_assert(sizeof(UnkHitList_l7ffce8) == 0x2410, "UnkHitList_l7ffce8 layout");

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l7ffce8 {
    UnkVec2Result start;
    UnkVec2Result end;
    UnkVec2Result delta;

    UnkHitSegment_l7ffce8(const UnkVec2Result& from, const UnkVec2Result& to)
        : start(from), end(to), delta(to.x - from.x, to.y - from.y) {}
    UnkHitSegment_l7ffce8& operator=(const UnkHitSegment_l7ffce8& other) asm("fn_71001259f4");
};

// A box as a collision shape.
struct UnkBoxShape_l7ffce8 {
    void** vtable;
    u8 pad_0x8[0xb8];

    UnkBoxShape_l7ffce8(const UnkAreaFXRecord_A5_b66& box) {
        fn_7100d5e1f8(reinterpret_cast<UnkCollisionShape*>(this), reinterpret_cast<const UnkBox2D*>(&box));
    }
    ~UnkBoxShape_l7ffce8() { fn_7100d5e2c8(reinterpret_cast<UnkCollisionShape*>(this)); }
};

// IsNear (base/math/IsNear.h) with both tests always made.
static inline bool IsClose(f32 a, f32 b) {
    f32 low = a - 0.001f;
    f32 high = a + 0.001f;
    return (low <= b) & (high >= b);
}

// Whether something lies on the segment.
static inline bool Hits(UnkTree* tree, const UnkHitSegment_l7ffce8& segment, UnkHitQuery_l7ffce8& query) {
    return fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}

// Collects what the shape touches.
static inline bool Collect(UnkTree* tree, UnkBoxShape_l7ffce8& shape, UnkHitList_l7ffce8& hits) {
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, 1, reinterpret_cast<UnkShape*>(&shape),
                                                         reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), &hits, 0);
}

// Moves the rectangle (both its corners) and the offset kept with it.
static inline void Move(UnkAreaFXRecord_A5_b66& area, CVector2D& offset, f32 dx, f32 dy) {
    CVector2D* corners = reinterpret_cast<CVector2D*>(&area);
    for (u32 i = 0; i < 2; ++i) {
        corners[i].x += dx;
        corners[i].y += dy;
    }
    offset = CVector2D{offset.x + dx, offset.y + dy};
}

// The rectangle's lower and upper edges.
static inline f32 Bottom(UnkAreaFXRecord_A5_b66 area) {
    return area.field_0x4;
}

static inline f32 Top(UnkAreaFXRecord_A5_b66 area) {
    return area.field_0xc;
}

// The boxes beside the rectangle, and the one above its upper edge.
static inline UnkAreaFXRecord_A5_b66 LeftOf(UnkAreaFXRecord_A5_b66 box) {
    box.field_0x8 = box.field_0x0;
    box.field_0x0 -= 90.0f;
    box.field_0xc += 90.0f;
    return box;
}

static inline UnkAreaFXRecord_A5_b66 RightOf(UnkAreaFXRecord_A5_b66 box) {
    box.field_0x0 = box.field_0x8;
    box.field_0x8 += 90.0f;
    box.field_0xc += 90.0f;
    return box;
}

static inline UnkAreaFXRecord_A5_b66 Above(UnkAreaFXRecord_A5_b66 box) {
    box.field_0x4 = box.field_0xc;
    box.field_0xc += 180.0f;
    box.field_0x0 -= 0.001f;
    box.field_0x4 -= 0.001f;
    box.field_0x8 += 0.001f;
    box.field_0xc += 0.001f;
    return box;
}

// Where the effect meets two hits beside the rectangle.
static inline UnkAreaFXPointPair_l7fdee0 Meet(UnkAreaFXRecord_A5_b66 area, void* tree, void* a, void* b) {
    return fn_71007fdee0(area, tree, a, b);
}

// The points the effect reaches for two hits.
static inline UnkAreaFXResultPair_A5_b66 Reach(UnkAreaFXRecord_A5_b66 area, void* tree, void* a, void* b) {
    return {fn_71007fdc30(area, tree, a), fn_71007fdc30(area, tree, b)};
}

UnkAreaFXRecord_A5_b66 fn_71007ffce8(void* self, UnkAreaFXRecord_A5_b66& area, UnkTree* tree, CVector2D& offset) {
    {
        // A wall edge on the tile line next to either side: open just before the line, solid just past it.
        const UnkAreaFXRecord_A5_b66 rect(area);
        UnkHitQuery_l7ffce8 query;
        f32 left_line = ceilf(rect.field_0x0 / 100.0f) * 100.0f;
        f32 bottom = rect.field_0xc;
        f32 top = bottom + 180.0f;
        f32 above = top + 0.001f;
        f32 right_line = floorf(rect.field_0x8 / 100.0f) * 100.0f;
        f32 outside = left_line - 0.001f;
        f32 to_left = left_line - rect.field_0x0;
        f32 width = rect.field_0x8 - rect.field_0x0;
        f32 reach = !(width >= 90.0f) ? width : 90.0f;
        UnkHitSegment_l7ffce8 segment(UnkVec2Result(outside, bottom), UnkVec2Result(outside, above));
        f32 to_right = rect.field_0x8 - right_line;

        bool left = false;
        if (to_left > 0.0f && to_left < reach && !Hits(tree, segment, query)) {
            segment = UnkHitSegment_l7ffce8(UnkVec2Result(left_line + 0.001f, bottom), UnkVec2Result(left_line + 0.001f, top));
            left = Hits(tree, segment, query);
        }
        segment = UnkHitSegment_l7ffce8(UnkVec2Result(right_line + 0.001f, bottom), UnkVec2Result(right_line + 0.001f, above));
        bool right = false;
        if (to_right > 0.0f && to_right < reach && !Hits(tree, segment, query)) {
            segment = UnkHitSegment_l7ffce8(UnkVec2Result(right_line - 0.001f, bottom), UnkVec2Result(right_line - 0.001f, top));
            right = Hits(tree, segment, query);
        }

        f32 left_back = left ? to_left - reach : 0.0f;
        f32 left_forward = left ? to_left : 0.0f;
        f32 right_back = right ? -to_right : 0.0f;
        f32 right_forward = right ? reach - to_right : 0.0f;
        f32 back = fabsf(left_back) > fabsf(right_back) ? left_back : right_back;
        f32 forward = fabsf(left_forward) > fabsf(right_forward) ? left_forward : right_forward;
        f32 shift = fabsf(back) < fabsf(forward) ? back : forward;
        if (shift != 0.0f)
            Move(area, offset, shift, 0.0f);
    }

    bool fitted;
    {
        // The slopes beside the rectangle.
        UnkBoxShape_l7ffce8 left(LeftOf(area));
        UnkBoxShape_l7ffce8 right(RightOf(area));
        UnkHitList_l7ffce8 hits;
        fitted = Collect(tree, left, hits) | Collect(tree, right, hits);
        if (fitted) {
            fitted = false;
            f32 lowest = area.field_0xc - 90.0f;
            f32 low = area.field_0xc - 45.0f;
            f32 high = area.field_0xc + 45.0f;
            UnkCollisionHit_l7ffce8* first = nullptr;
            for (UnkCollisionHit_l7ffce8 *it = hits.begin(), *end = hits.end(); it != end; ++it) {
                if (!first) {
                    first = it;
                    continue;
                }
                if (!IsClose(fabsf(first->normal.x) + fabsf(first->normal.y), 1.0f))
                    continue;
                if (!IsClose(fabsf(it->normal.x) + fabsf(it->normal.y), 1.0f))
                    continue;
                UnkAreaFXPointPair_l7fdee0 points = Meet(area, tree, first, it);
                if (!IsNear(points.first.x, points.second.x))
                    continue;
                if (IsNear(points.first.y, points.second.y))
                    continue;
                if (!IsNear(points.first.x, floorf(points.first.x / 100.0f) * 100.0f))
                    continue;
                if (IsNear(points.first.x, first->point.x) && IsNear(points.second.x, it->point.x) &&
                    IsNear(first->normal.x, 0.0f) && IsNear(it->normal.x, 0.0f))
                    continue;
                if (points.first.y > high && points.second.y > high)
                    continue;
                const UnkAreaFXPoint_ovb0081* top =
                    points.first.y >= points.second.y ? &points.first : &points.second;
                f32 y = top->y;
                if (!(y > lowest))
                    continue;
                f32 bottom = Bottom(area);
                if (y < low)
                    y += 90.0f;
                else if (!(y < high))
                    y -= 90.0f;
                if (!(bottom + 90.0f <= y))
                    Move(area, offset, 0.0f, Top(area) - y);
                else
                    area.field_0xc = y;
                fitted = true;
                break;
            }
        }
    }
    if (!fitted) {
        // The ceiling above the rectangle.
        UnkBoxShape_l7ffce8 above(Above(area));
        UnkHitList_l7ffce8 hits;
        if (Collect(tree, above, hits)) {
            f32 low = area.field_0xc + 90.0f;
            f32 high = low + 90.0f;
            UnkCollisionHit_l7ffce8* first = nullptr;
            for (UnkCollisionHit_l7ffce8 *it = hits.begin(), *end = hits.end(); it != end; ++it) {
                void* hit = it;
                if (!(it->normal.y <= 0.001f))
                    continue;
                if (!first) {
                    first = it;
                    continue;
                }
                UnkAreaFXResultPair_A5_b66 points = Reach(area, tree, first, hit);
                const UnkAreaFXResult_A5_b66* lowest = nullptr;
                if (points.first.y > low && points.first.y < high && first->normal.y == -1.0f)
                    lowest = &points.first;
                if (points.second.y > low && points.second.y < high && it->normal.y == -1.0f) {
                    lowest = !lowest || lowest->y > points.second.y ? &points.second : lowest;
                }
                if (!lowest)
                    continue;
                f32 shift = lowest->y - Top(area) - 90.0f;
                if (!(shift > 0.0f && shift < 90.0f))
                    continue;
                if (shift > 45.0f)
                    shift -= 90.0f;
                Move(area, offset, 0.0f, shift);
            }
        }
    }
    return area;
}
