// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolyPoint_1196d8 {
    f32 x, y, z;
};
struct UnkPolygonBase_71001196d8 {
    UnkPolyPoint_1196d8* vertices;
    u32 count;
    UnkSegment2D Edge(u32 i) const {
        UnkPolyPoint_1196d8* v = vertices;
        const UnkPolyPoint_1196d8* cur = &v[i];
        const UnkPolyPoint_1196d8* next = count - 1 == i ? v : &v[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(cur), *reinterpret_cast<const CVector2D*>(next));
    }
};
struct UnkPolygon2D_71001196d8 : UnkPolygonBase_71001196d8 {};

bool fn_7100119800(UnkPolygon2D_71001196d8* polygon, u32 vertex, const CVector2D* point, bool flag, f32 tolerance, void* a, void* b);

bool fn_71001196d8(UnkPolygon2D_71001196d8* polygon, u32 vertex, const CVector2D* point, bool flag, f32 tolerance, void* a,
                   void* b) {
    UnkSegment2D seg = polygon->Edge(vertex);
    f32 sx = seg.start.x;
    f32 px = point->x - sx;
    f32 sy = seg.start.y;
    f32 py = point->y - sy;
    f32 ex = seg.end.x - sx;
    f32 ey = seg.end.y - sy;
    f32 len2 = ex * ex + ey * ey;
    f32 t = (ex * px + ey * py) / len2;
    if (t < 0.0f)
        return fn_7100119800(polygon, vertex, &seg.start, flag, tolerance, a, b);
    if (t > 1.0f)
        return fn_7100119800(polygon, vertex, &seg.end, flag, tolerance, a, b);
    CVector2D on = {sx + ex * t, sy + ey * t};
    return fn_7100119800(polygon, vertex, &on, flag, tolerance, a, b);
}
