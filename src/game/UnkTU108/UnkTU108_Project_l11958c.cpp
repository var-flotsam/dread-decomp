// Unit 108: projects a point onto one polygon edge (clamped to the edge) and passes the nearest point on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolyPoint_11958c {
    f32 x, y, z;
};
struct UnkPolygon2D_710011958c {
    UnkPolyPoint_11958c* vertices;
    u32 count;
    UnkSegment2D Edge(u32 i) const {
        UnkPolyPoint_11958c* v = vertices;
        const UnkPolyPoint_11958c* cur = &v[i];
        const UnkPolyPoint_11958c* next = count - 1 == i ? v : &v[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(cur), *reinterpret_cast<const CVector2D*>(next));
    }
};

void fn_71001191d0(UnkPolygon2D_710011958c* polygon, u32 vertex, const CVector2D* point, bool flag, f32 a,
                   void* c, void* d, void* e, void* f, f32 b, void* g, void* h);

void fn_710011958c(UnkPolygon2D_710011958c* polygon, u32 vertex, const CVector2D* point, bool flag, f32 a,
                   void* c, void* d, void* e, void* f, f32 b, void* g, void* h) {
    UnkSegment2D seg = polygon->Edge(vertex);
    f32 sx = seg.start.x;
    f32 px = point->x - sx;
    f32 sy = seg.start.y;
    f32 py = point->y - sy;
    f32 ex = seg.end.x - sx;
    f32 ey = seg.end.y - sy;
    f32 len2 = ex * ex + ey * ey;
    f32 t = (ex * px + ey * py) / len2;
    if (t < 0.0f) {
        fn_71001191d0(polygon, vertex, &seg.start, flag, a, c, d, e, f, b, g, h);
        return;
    }
    if (t > 1.0f) {
        fn_71001191d0(polygon, vertex, &seg.end, flag, a, c, d, e, f, b, g, h);
        return;
    }
    CVector2D on = {sx + ex * t, sy + ey * t};
    fn_71001191d0(polygon, vertex, &on, flag, a, c, d, e, f, b, g, h);
}
