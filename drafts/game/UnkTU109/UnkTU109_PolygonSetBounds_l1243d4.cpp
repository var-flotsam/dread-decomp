// Unit 109: recomputes the 2D bounds of a set of polygons from their own boxes, refreshing stale ones first.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkTU108.h"
#include "game/UnkTU109.h"
#include "types.h"

using base::math::CVector2D;

struct UnkPolygon2D {
    u8 pad_0x0[0x2d];
    bool box_dirty;
    u8 pad_0x2e[2];
    CVector2D box_min;  // 0x30
    CVector2D box_max;  // 0x38
    u8 pad_0x40[8];
};
static_assert(sizeof(UnkPolygon2D) == 0x48, "UnkPolygon2D layout");

struct UnkPolygonCollection2D {
    UnkPolygon2D* polygons;
    u32 count;
    u8 pad_0xc[0x1c];
    CVector2D box_min;  // 0x28
    CVector2D box_max;  // 0x30
    bool box_dirty;     // 0x38
};

void fn_71001243d4(UnkPolygonCollection2D* self) {
    self->box_min.x = 3.4028235e+38f;
    self->box_min.y = 3.4028235e+38f;
    self->box_max.x = -3.4028235e+38f;
    self->box_max.y = -3.4028235e+38f;
    for (UnkPolygon2D* p = self->polygons; p != self->polygons + self->count; ++p) {
        if (p->box_dirty)
            fn_7100119b88(p);
        f32 lx = self->box_min.x < p->box_min.x ? self->box_min.x : p->box_min.x;
        f32 ly = self->box_min.y < p->box_min.y ? self->box_min.y : p->box_min.y;
        self->box_min.x = lx;
        self->box_min.y = ly;
        f32 hx = self->box_max.x > p->box_max.x ? self->box_max.x : p->box_max.x;
        f32 hy = self->box_max.y > p->box_max.y ? self->box_max.y : p->box_max.y;
        self->box_max.x = hx;
        self->box_max.y = hy;
    }
    self->box_dirty = false;
}
