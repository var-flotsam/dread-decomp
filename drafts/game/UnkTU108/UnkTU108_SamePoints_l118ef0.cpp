// Unit 108: whether two polygons have the same points in the same order within a small tolerance,
// starting anywhere along the first one.
#include "base/math/CVector.h"
#include "types.h"

struct UnkPathCopy_b0255;

struct UnkPolyPoint_l118ef0 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkVertex_l118ef0 : UnkPolyPoint_l118ef0 {
    const UnkPolyPoint_l118ef0& Pos() const { return *this; }
};

struct UnkPolygon_l118ef0 {
    UnkVertex_l118ef0* vertices;
    u32 count;
    u8 unk_0xc[0x20];
    u8 closed;
};

struct UnkPointRange_l118ef0 {
    const UnkPolyPoint_l118ef0* first;
    const UnkPolyPoint_l118ef0* last;
    u64 count;

    UnkPointRange_l118ef0(const UnkPolyPoint_l118ef0* points, const UnkPolyPoint_l118ef0* end, u64 n)
        : first(points), last(end), count(n) {}
    UnkPointRange_l118ef0 Rest() const { return UnkPointRange_l118ef0(first + 1, first + count, count - 1); }
};

static inline bool NearlyEqual(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

template <class A, class B>
static inline bool NearlyEqual(const A& a, const B& b) {
    return NearlyEqual(a.x, b.x) && NearlyEqual(a.y, b.y);
}

static inline u32 EdgeCount(const UnkPolygon_l118ef0* p) {
    return p->count - (!p->closed & (p->count != 0));
}

bool fn_7100118ef0(UnkPathCopy_b0255* path, void* target) {
    const auto* self = (const UnkPolygon_l118ef0*)path;
    const auto* other = (const UnkPolygon_l118ef0*)target;
    u32 edges = EdgeCount(other);
    if (edges != EdgeCount(self))
        return false;
    const UnkVertex_l118ef0* first = self->vertices;
    const UnkVertex_l118ef0* last = self->vertices + self->count;
    if (edges == 0)
        return true;
    const UnkPolyPoint_l118ef0* end = other->vertices + other->count;
    for (const UnkVertex_l118ef0* start = first; last != start; ++start) {
        if (!NearlyEqual(start->Pos(), other->vertices->Pos()))
            continue;
        const UnkPolyPoint_l118ef0* p = start;
        UnkPointRange_l118ef0 rest(other->vertices, end, other->count);
        while (rest.first != end && NearlyEqual(*p, *rest.first)) {
            rest = rest.Rest();
            if (rest.first == end)
                return true;
            ++p;
            if (p == last)
                p = first;
        }
        if (rest.first == rest.last)
            return true;
    }
    return false;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
