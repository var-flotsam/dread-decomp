// CAreaFXComponent unit (tools/tu_map.py unit 1263): for each of the four strips around a rectangle, queries
// the collision tree for what overlaps the strip and spawns an effect over each pair of hits found there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAreaFXComponent.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU437.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkAreaFXSpawner;
struct UnkAreaFXResultPair_A5_b66;
struct UnkAreaFXPointPair_ovb0081;
void fn_7100801344(UnkAreaFXSpawner* self, const f32* color, bool forced);
UnkAreaFXResultPair_A5_b66 fn_71007fdff0(const UnkAreaFXRecord_A5_b66* self, void* a, void* b, void* c);
UnkAreaFXPointPair_ovb0081 fn_71007fe090(UnkAreaFXRecord_A5_b66 record, void* a, void* b, void* c, bool* hit);

static inline void ReleaseRef_l8008b0(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

#pragma pack(push, 4)
struct UnkAreaFXHit_l8008b0 {
    UnkRefObject* first;
    UnkRefObject* second;
    u8 pad_0x10[0x38];
};

// The hits of one query (vtable g_unk_7101a23c80).
struct UnkAreaFXHitList_l8008b0 {
    void** vtable;
    u32 count;
    u8 storage[128 * sizeof(UnkAreaFXHit_l8008b0)];  // 0xc
    u32 pad_0x240c;

    UnkAreaFXHit_l8008b0* items() { return reinterpret_cast<UnkAreaFXHit_l8008b0*>(storage); }

    UnkAreaFXHitList_l8008b0() {
        vtable = g_unk_7101a23c80 + 2;
        count = 0;
    }
    ~UnkAreaFXHitList_l8008b0() {
        vtable = g_unk_7101a23c80 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l8008b0(items()[i].second);
            ReleaseRef_l8008b0(items()[i].first);
        }
        count = 0;
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkAreaFXHitList_l8008b0) == 0x2410, "list");

static inline f32 Min(const f32& a, const f32& b) { return b < a ? b : a; }
static inline f32 Max(const f32& a, const f32& b) { return a < b ? b : a; }

// The span two hits cover (returned in memory).
struct UnkAreaFXSpan_l8008b0 {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;

    UnkAreaFXSpan_l8008b0(const UnkAreaFXSpan_l8008b0& other);
    f32 MinX() const { return x1 < x0 ? x1 : x0; }
    f32 MinY() const { return y1 < y0 ? y1 : y0; }
    f32 MaxX() const { return x0 < x1 ? x1 : x0; }
    f32 MaxY() const { return y0 < y1 ? y1 : y0; }
};

typedef UnkAreaFXSpan_l8008b0 (*UnkAreaFXSpanFn_l8008b0)(UnkAreaFXRecord_A5_b66 rect, void* tree, void* first,
                                                         void* second, bool* hit);

void fn_71008008b0(UnkAreaFXSpawner* self, const UnkAreaFXRecord_A5_b66* rect, UnkTree* tree) {
    for (u32 side = 0; side < 4; side++) {
        f32 x0 = 0.0f;
        f32 x1 = 0.0f;
        f32 y1 = 0.0f;
        f32 y0 = 0.0f;
        switch (side) {
        case 0:
            x0 = rect->field_0x0;
            x1 = rect->field_0x8;
            y0 = rect->field_0xc;
            y1 = y0 + 90.0f;
            break;
        case 1:
            x1 = rect->field_0x0;
            x0 = x1 + -90.0f;
            y0 = rect->field_0x4;
            y1 = rect->field_0xc;
            break;
        case 2:
            y1 = rect->field_0x4;
            y0 = y1 + -90.0f;
            x0 = rect->field_0x0;
            x1 = rect->field_0x8;
            break;
        case 3:
            x0 = rect->field_0x8;
            x1 = x0 + 90.0f;
            y0 = rect->field_0x4;
            y1 = rect->field_0xc;
            break;
        }

        UnkCollisionShape shape;
        {
            UnkBox2D box;
            box.x0 = x0 + -0.001f;
            box.y0 = y0 + -0.001f;
            box.x1 = x1 + 0.001f;
            box.y1 = y1 + 0.001f;
            fn_7100d5e1f8(&shape, &box);
        }
        {
        UnkAreaFXHitList_l8008b0 hits;
        if (QueryCollisionTreeForTransformedShapeOverlaps(tree, 1, reinterpret_cast<UnkShape*>(&shape),
                                                          reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680),
                                                          &hits, 0)) {
            UnkAreaFXSpanFn_l8008b0 span_of = reinterpret_cast<UnkAreaFXSpanFn_l8008b0>(fn_71007fe090);
            switch (side) {
            case 0:
            case 2:
                span_of = reinterpret_cast<UnkAreaFXSpanFn_l8008b0>(fn_71007fdff0);
                break;
            }
            f32 mid_y = y0 + (y1 - y0) / 3.0f;
            f32 mid_x = x0 + (x1 - x0) * 0.5f;
            UnkAreaFXHit_l8008b0* first = nullptr;
            UnkAreaFXHit_l8008b0* begin = hits.items();
            UnkAreaFXHit_l8008b0* end = begin + hits.count;
            for (UnkAreaFXHit_l8008b0* it = begin; it != end; ++it) {
                if (!first) {
                    first = it;
                    continue;
                }
                bool hit = false;
                UnkAreaFXSpan_l8008b0 span = span_of(*rect, tree, first, it, &hit);
                f32 top = 0.0f;
                f32 right = 0.0f;
                f32 left = 0.0f;
                f32 bottom = 0.0f;
                switch (side) {
                case 0:
                    left = span.MinX();
                    right = span.MaxX();
                    top = span.MaxY();
                    bottom = y0;
                    break;
                case 1:
                    if (hit) {
                        bottom = y0;
                        top = Max(span.MaxY(), mid_y);
                        left = mid_x;
                    } else {
                        left = span.MinX();
                        bottom = Max(span.MinY(), y0);
                        top = Min(span.MaxY(), y1);
                    }
                    right = x1;
                    break;
                case 2:
                    left = span.MinX();
                    bottom = span.MinY();
                    right = span.MaxX();
                    top = y1;
                    break;
                case 3:
                    if (hit) {
                        bottom = y0;
                        top = Max(span.MaxY(), mid_y);
                        right = mid_x;
                    } else {
                        bottom = Max(span.MinY(), y0);
                        right = span.MaxX();
                        top = Min(span.MaxY(), y1);
                    }
                    left = x0;
                    break;
                }
                if (left <= right && bottom <= top) {
                    UnkBox2D area = {left, bottom, right, top};
                    fn_7100801344(self, &area.x0, hit);
                }
            }
        }
        }
        fn_7100d5e2c8(&shape);
    }
}
