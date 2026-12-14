// base::spatial::CPolygonCollection2D's unit (translation unit 109 of data/tu_map.csv; its static
// initialiser fn_71001258b0 registers the class): a pool of 0x48-byte polygons addressed by
// handles (bits 16 to 30 the polygon, the low 16 bits a vertex).
#include "base/math/UnkSegment2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// A polygon's vertex: its position and one more word.
struct UnkPolygonVertex {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon2D {
    UnkPolygonVertex* vertices;
    u32 count;
    u8 unk_0xc[0x3c];
};
static_assert(sizeof(UnkPolygon2D) == 0x48, "UnkPolygon2D layout");

struct UnkPolygonCollection2D {
    UnkPolygon2D* polygons;
    u32 count;
};

// The edge a handle names (its polygon unchecked).
// NON_MATCHING(minor): same behaviour; register allocation and the order of the two vertex addresses.
UnkSegment2D fn_710012436c(const UnkPolygonCollection2D* self, u32 handle) {
    const UnkPolygon2D* polygon = &self->polygons[(handle >> 16) & 0x7fff];
    u32 i = handle & 0xffff;
    UnkPolygonVertex* v = polygon->vertices;
    const UnkPolygonVertex* next = v;
    if (polygon->count - 1 != i)
        next = &v[i + 1];
    return UnkSegment2D(v[i].pos, next->pos);
}
