// Unit 2177: finds the list entry that lies on a given entry's position and whose point fifty units
// along its path edge is as far from the owner as the given entry's is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkPolygonEdges.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

namespace {

// A segment that starts out empty, with its length not computed yet.
struct UnkEdge : UnkSegment2D {
    UnkEdge() {
        start.x = 0.0f;
        start.y = 0.0f;
        end.x = 0.0f;
        end.y = 0.0f;
        field_0x10 = -1.0f;
    }
    UnkEdge& operator=(const UnkSegment2D& other) {
        fn_7100125b44(this, &other);
        return *this;
    }
};

struct UnkUnitVector {
    f32 x;
    f32 y;
};

// The unit direction of a segment (zero for an empty one).
inline UnkUnitVector Direction(const UnkSegment2D& seg) {
    UnkUnitVector dir = {seg.end.x - seg.start.x, seg.end.y - seg.start.y};
    f32 length = sqrtf(dir.x * dir.x + dir.y * dir.y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        dir.x *= inverse;
        dir.y *= inverse;
    }
    return dir;
}

inline u32 EdgeCount(const UnkPolygon2D* path) {
    return path->count - (!path->closed && path->count != 0);
}

}  // namespace

// A point that copies word by word, as base::math::Vector3 does.
struct UnkPoint_lc713d4 {
    f32 x;
    f32 y;
    UnkPoint_lc713d4(const UnkPoint_lc713d4& o) {
        reinterpret_cast<a_u32&>(x) = reinterpret_cast<const a_u32&>(o.x);
        reinterpret_cast<a_u32&>(y) = reinterpret_cast<const a_u32&>(o.y);
    }
};

#pragma pack(push, 4)
struct UnkPathEntry_lc713d4 {
    UnkPoint_lc713d4 pos;  // 0x0
    u8 pad_0x8[8];
    const UnkPolygon2D* path;  // 0x10
    u32 index;                 // 0x18
    u8 pad_0x1c[0xc];
};
#pragma pack(pop)
static_assert(sizeof(UnkPathEntry_lc713d4) == 0x28, "UnkPathEntry_lc713d4 size");

// The entries follow the count in place; the capacity is not known here.
struct UnkPathEntryList_lc713d4 {
    u32 count;
    alignas(4) u8 storage[1];

    const UnkPathEntry_lc713d4* begin() const { return reinterpret_cast<const UnkPathEntry_lc713d4*>(storage); }
    const UnkPathEntry_lc713d4* end() const { return begin() + count; }
};

struct UnkPathFinder_lc713d4 {
    u8 pad_0x0[0x150];
    CVector2D pos;  // 0x150
};

bool fn_7100c713d4(UnkPathFinder_lc713d4* self, const UnkPathEntryList_lc713d4* list,
                   const UnkPathEntry_lc713d4* given, s32* out) {
    s32 i = 0;
    for (UnkPathEntry_lc713d4 entry : *list) {
        if (entry.pos.x - g_unk_7101647774 <= given->pos.x && entry.pos.x + g_unk_7101647774 >= given->pos.x &&
            entry.pos.y - g_unk_7101647774 <= given->pos.y && entry.pos.y + g_unk_7101647774 >= given->pos.y) {
            // The edge each entry starts; past the last edge of the path, the last edge.
            UnkEdge given_edge;
            u32 given_edges = EdgeCount(given->path);
            if (given->index == given_edges)
                given_edge = polygon_edges::EdgeAt(given->path, given->index - 1);
            else
                given_edge = polygon_edges::EdgeAt(given->path, given->index);
            UnkUnitVector given_dir = Direction(given_edge);
            f32 given_x = given_dir.x * 50.0f + given->pos.x - self->pos.x;
            f32 given_y = given_dir.y * 50.0f + given->pos.y - self->pos.y;
            f32 given_distance = given_x * given_x + given_y * given_y;

            UnkEdge edge;
            u32 edges = EdgeCount(entry.path);
            if (entry.index == edges)
                edge = polygon_edges::EdgeAt(entry.path, entry.index - 1);
            else
                edge = polygon_edges::EdgeAt(entry.path, entry.index);
            UnkUnitVector dir = Direction(edge);
            entry.pos.x += dir.x * 50.0f;
            entry.pos.y += dir.y * 50.0f;
            f32 x = entry.pos.x - self->pos.x;
            f32 y = entry.pos.y - self->pos.y;
            f32 distance = x * x + y * y;

            if (given_distance + 1e-7f >= distance && given_distance - 1e-7f <= distance) {
                *out = i;
                return true;
            }
        }
        ++i;
    }
    return false;
}
