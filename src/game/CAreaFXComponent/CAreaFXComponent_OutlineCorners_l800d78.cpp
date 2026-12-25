// CAreaFXComponent's unit (tools/tu_map.py unit 1263): for the 90-unit square outside each corner of a
// rectangle, queries the collision tree and, for the first hit with each later one, sweeps from the corner
// towards the pair's nearest point; the area from the corner to what the sweep hits gets an outline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/Matrix44.h"
#include "game/CAreaFXComponent.h"
#include "game/UnkAreaFXPoint_ovb0081.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU437.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkAreaFX_l80151c;
struct UnkRect_l80151c;
UnkAreaFXPointPair_ovb0081 fn_71007fe090(UnkAreaFXRecord_A5_b66 record, void* a, void* b, void* c, bool* hit);
void fn_710080151c(UnkAreaFX_l80151c* self, const UnkRect_l80151c* rect, bool flag);

static inline void ReleaseRef_l800d78(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

#pragma pack(push, 4)
struct UnkAreaFXHit_l800d78 {
    UnkRefObject* first;
    UnkRefObject* second;
    u8 pad_0x10[0x38];
};

// The hits of one query (vtable g_unk_7101a23c80).
struct UnkAreaFXHitList_l800d78 {
    void** vtable;
    u32 count;
    u8 storage[128 * sizeof(UnkAreaFXHit_l800d78)];  // 0xc
    u32 pad_0x240c;

    UnkAreaFXHit_l800d78* begin() { return reinterpret_cast<UnkAreaFXHit_l800d78*>(storage); }
    UnkAreaFXHit_l800d78* end() { return begin() + count; }

    UnkAreaFXHitList_l800d78() {
        vtable = g_unk_7101a23c80 + 2;
        count = 0;
    }
    ~UnkAreaFXHitList_l800d78() {
        vtable = g_unk_7101a23c80 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l800d78(begin()[i].second);
            ReleaseRef_l800d78(begin()[i].first);
        }
        count = 0;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkAreaFXHitList_l800d78) == 0x2410, "list");

struct UnkAreaFXCorner_l800d78 {
    f32 x, y;

    UnkAreaFXCorner_l800d78() : x(0.0f), y(0.0f) {}
    UnkAreaFXCorner_l800d78(const f32& x_, const f32& y_) : x(x_), y(y_) {}
    UnkAreaFXCorner_l800d78(const UnkAreaFXCorner_l800d78& other) : x(other.x), y(other.y) {}
    UnkAreaFXCorner_l800d78& operator=(const UnkAreaFXCorner_l800d78& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

// A corner from two values (the constructor copies its arguments through references).
static inline UnkAreaFXCorner_l800d78 MakeCorner_l800d78(f32 x, f32 y) {
    UnkAreaFXCorner_l800d78 corner;
    corner.x = x;
    corner.y = y;
    return corner;
}

// An area by its low and high corners.
struct UnkAreaFXArea_l800d78 {
    UnkAreaFXCorner_l800d78 low, high;

    UnkAreaFXArea_l800d78() {}
    UnkAreaFXArea_l800d78(const UnkAreaFXCorner_l800d78& low_, const UnkAreaFXCorner_l800d78& high_)
        : low(low_), high(high_) {}
};

// A box shape for a query.
struct UnkAreaFXShape_l800d78 : UnkCollisionShape {
    explicit UnkAreaFXShape_l800d78(const UnkAreaFXArea_l800d78& area) {
        fn_7100d5e1f8(this, reinterpret_cast<const UnkBox2D*>(&area));
    }
    ~UnkAreaFXShape_l800d78() { fn_7100d5e2c8(this); }
};

// The two points fn_71007fe090 gives for a pair of hits (UnkAreaFXPointPair_ovb0081).
struct UnkAreaFXPair_l800d78 {
    UnkAreaFXCorner_l800d78 first;
    UnkAreaFXCorner_l800d78 second;

    UnkAreaFXPair_l800d78(const UnkAreaFXPair_l800d78& other) : first(other.first), second(other.second) {}
};
typedef UnkAreaFXPair_l800d78 (*UnkAreaFXPairFn_l800d78)(UnkAreaFXRecord_A5_b66 rect, void* tree, void* first,
                                                        void* second, bool* hit);

struct UnkAreaFXHitRef_l800d78 {
    UnkRefObject* ptr;

    UnkAreaFXHitRef_l800d78() : ptr(nullptr) {}
    ~UnkAreaFXHitRef_l800d78() { ReleaseRef_l800d78(ptr); }
};

struct UnkAreaFXVec_l800d78 {
    f32 x, y, z;
    UnkAreaFXVec_l800d78(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// The hit of a segment query (vtable g_unk_7101a20ed8).
struct UnkAreaFXSegmentHit_l800d78 {
    void** vtable;
    UnkAreaFXHitRef_l800d78 object;     // 0x8
    UnkAreaFXHitRef_l800d78 field_0x10;
    s32 id;                             // 0x18
    UnkAreaFXVec_l800d78 point;         // 0x1c
    UnkAreaFXVec_l800d78 field_0x28;
    UnkAreaFXVec_l800d78 normal;        // 0x34
    u32 field_0x40;
    u32 flags;
    u32 field_0x48;

    UnkAreaFXSegmentHit_l800d78()
        : vtable(g_unk_7101a20ed8 + 2), id(-1), point(0.0f, 0.0f, 0.0f), field_0x28(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f), field_0x40(0), flags(0), field_0x48(0) {}
    ~UnkAreaFXSegmentHit_l800d78() { vtable = g_unk_7101a20ed8 + 2; }
};

// The distances between two points along x and y.
static inline UnkAreaFXCorner_l800d78 Gap_l800d78(const UnkAreaFXCorner_l800d78& a,
                                                  const UnkAreaFXCorner_l800d78& b) {
    return UnkAreaFXCorner_l800d78(__builtin_fabsf(a.x - b.x), __builtin_fabsf(a.y - b.y));
}

// The segment a query tests.
struct UnkAreaFXSegment_l800d78 {
    UnkAreaFXCorner_l800d78 start;
    UnkAreaFXCorner_l800d78 end;
    UnkAreaFXCorner_l800d78 delta;

    UnkAreaFXSegment_l800d78(const UnkAreaFXCorner_l800d78& s, const UnkAreaFXCorner_l800d78& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
};

// The point, moved into the area from `low` to `high`.
static inline UnkAreaFXCorner_l800d78 Clamped_l800d78(const UnkAreaFXCorner_l800d78& low,
                                                      const UnkAreaFXCorner_l800d78& high,
                                                      const UnkAreaFXCorner_l800d78& point) {
    f32 x = point.x;
    if (x < low.x)
        x = low.x;
    else if (x > high.x)
        x = high.x;
    f32 y = point.y;
    if (y < low.y)
        y = low.y;
    else if (y > high.y)
        y = high.y;
    return UnkAreaFXCorner_l800d78(x, y);
}

static inline void AddOutline_l800d78(UnkAreaFX_l80151c* self, UnkAreaFXArea_l800d78 area, bool flag) {
    fn_710080151c(self, reinterpret_cast<const UnkRect_l80151c*>(&area), flag);
}

// The low and the high corner of the area two points span.
static inline UnkAreaFXCorner_l800d78 Low_l800d78(const UnkAreaFXCorner_l800d78& a,
                                                  const UnkAreaFXCorner_l800d78& b) {
    return UnkAreaFXCorner_l800d78(a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y);
}
static inline UnkAreaFXCorner_l800d78 High_l800d78(const UnkAreaFXCorner_l800d78& a,
                                                   const UnkAreaFXCorner_l800d78& b) {
    return UnkAreaFXCorner_l800d78(a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y);
}

// The corners of the effect's rectangle.
static inline UnkAreaFXCorner_l800d78 TopLeft_l800d78(const UnkAreaFXRecord_A5_b66* rect) {
    return UnkAreaFXCorner_l800d78(rect->field_0x0, rect->field_0xc);
}
static inline UnkAreaFXCorner_l800d78 BottomLeft_l800d78(const UnkAreaFXRecord_A5_b66* rect) {
    return UnkAreaFXCorner_l800d78(rect->field_0x0, rect->field_0x4);
}
static inline UnkAreaFXCorner_l800d78 BottomRight_l800d78(const UnkAreaFXRecord_A5_b66* rect) {
    return UnkAreaFXCorner_l800d78(rect->field_0x8, rect->field_0x4);
}
static inline UnkAreaFXCorner_l800d78 TopRight_l800d78(const UnkAreaFXRecord_A5_b66* rect) {
    return UnkAreaFXCorner_l800d78(rect->field_0x8, rect->field_0xc);
}

void fn_7100800d78(UnkAreaFX_l80151c* self, const UnkAreaFXRecord_A5_b66* rect, UnkTree* tree) {
    for (u32 side = 0; side < 4; side++) {
        // The 90-unit square outside this corner of the rectangle.
        UnkAreaFXCorner_l800d78 low;
        UnkAreaFXCorner_l800d78 high;
        switch (side) {
        case 0:
            low = MakeCorner_l800d78(TopLeft_l800d78(rect).x - 90.0f, TopLeft_l800d78(rect).y);
            high = MakeCorner_l800d78(TopLeft_l800d78(rect).x, TopLeft_l800d78(rect).y + 90.0f);
            break;
        case 1:
            low = MakeCorner_l800d78(BottomLeft_l800d78(rect).x - 90.0f, BottomLeft_l800d78(rect).y - 90.0f);
            high = MakeCorner_l800d78(BottomLeft_l800d78(rect).x, BottomLeft_l800d78(rect).y);
            break;
        case 2:
            low = MakeCorner_l800d78(BottomRight_l800d78(rect).x, BottomRight_l800d78(rect).y - 90.0f);
            high = MakeCorner_l800d78(BottomRight_l800d78(rect).x + 90.0f, BottomRight_l800d78(rect).y);
            break;
        case 3:
            low = MakeCorner_l800d78(TopRight_l800d78(rect).x, TopRight_l800d78(rect).y);
            high = MakeCorner_l800d78(TopRight_l800d78(rect).x + 90.0f, TopRight_l800d78(rect).y + 90.0f);
            break;
        }

        UnkAreaFXShape_l800d78 shape(UnkAreaFXArea_l800d78(MakeCorner_l800d78(low.x - 0.001f, low.y - 0.001f),
                                                           MakeCorner_l800d78(high.x + 0.001f, high.y + 0.001f)));
        UnkAreaFXHitList_l800d78 hits;
        if (QueryCollisionTreeForTransformedShapeOverlaps(tree, 1, reinterpret_cast<UnkShape*>(&shape),
                                                          reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                                          &hits, 0)) {
            UnkAreaFXHit_l800d78* first = nullptr;
            for (UnkAreaFXHit_l800d78 *hit = hits.begin(), *end = hits.end(); hit != end; ++hit) {
                if (!first) {
                    first = hit;
                } else {
                    bool flag = false;
                    UnkAreaFXPair_l800d78 pair =
                        reinterpret_cast<UnkAreaFXPairFn_l800d78>(fn_71007fe090)(*rect, tree, first, hit, &flag);
                    pair.first = Clamped_l800d78(low, high, pair.first);
                    pair.second = Clamped_l800d78(low, high, pair.second);

                    UnkAreaFXCorner_l800d78 corner;
                    switch (side) {
                    case 0:
                        corner = TopLeft_l800d78(rect);
                        flag = false;
                        break;
                    case 1:
                        corner = BottomLeft_l800d78(rect);
                        break;
                    case 2:
                        corner = BottomRight_l800d78(rect);
                        break;
                    case 3:
                        corner = TopRight_l800d78(rect);
                        flag = false;
                        break;
                    }
                    const UnkAreaFXCorner_l800d78 gap_a = Gap_l800d78(pair.first, corner);
                    const UnkAreaFXCorner_l800d78 gap_b = Gap_l800d78(pair.second, corner);
                    const f32 target_x = gap_a.x < gap_b.x ? pair.first.x : pair.second.x;
                    const f32 target_y = gap_a.y < gap_b.y ? pair.first.y : pair.second.y;
                    UnkAreaFXCorner_l800d78 target(target_x, target_y);

                    UnkAreaFXSegment_l800d78 segment(corner, target);
                    UnkAreaFXCorner_l800d78 step(segment.delta.x * 0.05f, segment.delta.y * 0.05f);
                    UnkAreaFXSegmentHit_l800d78 found;

                    // Twenty steps of a twentieth of the way each.
                    for (s32 i = 20; i > 0; i--) {
                        if (fn_7100d5c518(tree, 1, reinterpret_cast<const UnkBox*>(&segment), &found, 2)) {
                            const UnkAreaFXCorner_l800d78 end_point = MakeCorner_l800d78(found.point.x, found.point.y);
                            UnkAreaFXArea_l800d78 out(Low_l800d78(end_point, corner), High_l800d78(end_point, corner));
                            if (out.low.x <= out.high.x && out.low.y <= out.high.y)
                                AddOutline_l800d78(self, out, flag);
                            break;
                        }
                        target.x += step.x;
                        target.y += step.y;
                        new (&segment) UnkAreaFXSegment_l800d78(corner, target);
                    }
                }
            }
        }
    }
}
