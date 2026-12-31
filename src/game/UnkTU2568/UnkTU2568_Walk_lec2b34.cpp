// UnkTU2568 unit: moves a walker's point along the sides of the navigation mesh by the walker's distance, from a side
// `length` long. When the distance ends on that side, it is shortened in front of a sharp corner; when it ends past
// it, the walk goes on from side to side, starting the distance again at each corner.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkNavMeshCell.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;

// A 2D vector copied word by word.
struct Vec2_lec2b34 {
    f32 x;
    f32 y;
    Vec2_lec2b34(f32 x_, f32 y_) : x(x_), y(y_) {}
    Vec2_lec2b34(const Vec2_lec2b34& o) : x(o.x), y(o.y) {}
    Vec2_lec2b34(const CVector2D& o) : x(o.x), y(o.y) {}
    Vec2_lec2b34& operator=(const Vec2_lec2b34& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
    Vec2_lec2b34 operator*(f32 s) const { return Vec2_lec2b34(x * s, y * s); }
    Vec2_lec2b34 operator+(const Vec2_lec2b34& o) const { return Vec2_lec2b34(x + o.x, y + o.y); }
};
static inline Vec2_lec2b34 Diff_lec2b34(const CVector2D& a, const CVector2D& b) { return Vec2_lec2b34(a.x - b.x, a.y - b.y); }
static inline f32 Dot_lec2b34(const Vec2_lec2b34& a, const Vec2_lec2b34& b) { return a.x * b.x + a.y * b.y; }
static inline void Normalize_lec2b34(Vec2_lec2b34& v) {
    f32 length = sqrtf(v.x * v.x + v.y * v.y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        v.x *= inv;
        v.y *= inv;
    }
}

struct UnkSideWalker_lec2b34 {
    u8 pad_0x0[0x18];
    bool reverse;  // 0x18, walks the sides backwards when set
    u8 pad_0x19[0x7];
    u32 flags;  // 0x20
    u8 pad_0x24[0x4];
    Vec2_lec2b34* pos;  // 0x28
    u8 pad_0x30[0x10];
    CVector2D widths;       // 0x40
    f32 distance;           // 0x48
    bool field_0x4c;
    u8 pad_0x4d[0x3];
    f32 field_0x50;  // the distance instead, with field_0x4c, when the side before ran along the side's normal
    u8 pad_0x54[0x3c];
    u16* cell;  // 0x90
    u8* side;   // 0x98
};
static_assert(__builtin_offsetof(UnkSideWalker_lec2b34, side) == 0x98, "layout");

static inline bool IsNear_lec2b34(f32 value, f32 target) {
    return value - 0.1f <= target && value + 0.1f >= target;
}

// NON_MATCHING(minor): the same instructions with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100ec2b34(f32 length, UnkNavMesh* mesh, UnkSideWalker_lec2b34* self, u16 cell, u8 side, UnkSegment2D* edge,
                   const Vec2_lec2b34* dir, const CVector2D* prev_along) {
    f32 distance = self->distance;
    if (self->field_0x4c) {
        UnkVec2Result normal = fn_7100125e78(edge);
        if (IsNear_lec2b34(prev_along->x, normal.x) && IsNear_lec2b34(prev_along->y, normal.y))
            distance = self->field_0x50;
    }

    const CVector2D* widths = &self->widths;
    const f32 margin = ceilf(widths->x * 0.5f / 50.0f) * 50.0f;
    if (length + 0.1f >= distance && length - 0.1f <= distance) {
        *self->pos = *self->pos + *dir * length;
    } else if (distance < length) {
        // It ends on this side: stop short of a sharp corner on the next side.
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        UnkSegment2D next;
        next.start.x = 0.0f;
        next.start.y = 0.0f;
        next.end.x = 0.0f;
        next.end.y = 0.0f;
        next.field_0x10 = -1.0f;
<<<<<<< HEAD
        if (fn_710027c460(mesh, cell, side, !self->reverse, widths, self->flags, &next_cell, &next_side)) {
            fn_71002afea8(&fn_710027a328(mesh, next_cell), &next_side, reinterpret_cast<UnkNavMeshSideSegment*>(&next));
=======
        if (fn_710027c460(mesh, cell, side, !self->reverse, widths, self->flags, next_cell, next_side)) {
            fn_71002afea8(fn_710027a328(mesh, next_cell), &next_side, reinterpret_cast<UnkNavMeshSideSegment*>(&next));
>>>>>>> origin/main
            UnkVec2Result a = fn_7100125e78(edge);
            UnkVec2Result b = fn_7100125e78(&next);
            if (a.x * b.x + a.y * b.y < 0.95f) {
                distance = fminf(distance, length - margin);
                if (!(distance > 0.001f))
                    distance = self->distance;
            }
        }
        *self->pos = *self->pos + *dir * distance;
    } else {
        // It ends past this side: walk on along the following ones.
        u16 next_cell = 0xffff;
        u8 next_side = 0xff;
        Vec2_lec2b34 along = *dir;
        f32 remaining = distance;
        if (remaining > 0.0f) {
            remaining -= length;
            while (remaining > 0.0f) {
                fn_710027c460(mesh, cell, side, !self->reverse, widths, self->flags, next_cell, next_side);
                cell = next_cell;
                *self->cell = cell;
                side = next_side;
                *self->side = side;
                fn_71002afea8(&fn_710027a328(mesh, next_cell), &next_side, reinterpret_cast<UnkNavMeshSideSegment*>(edge));
                length = fn_7100125fbc(edge);
                Vec2_lec2b34 next_along = Diff_lec2b34(edge->end, edge->start);
                Normalize_lec2b34(next_along);
                f32 sign = self->reverse ? -1.0f : 1.0f;
                next_along.x *= sign;
                next_along.y *= sign;
                if (!(Dot_lec2b34(next_along, along) > 0.95f))
                    remaining = distance;
                const CVector2D& corner = self->reverse ? edge->start : edge->end;
                *self->pos = reinterpret_cast<const Vec2_lec2b34&>(corner);
                along = next_along;
                remaining -= length;
            }
        }
        *self->pos = *self->pos + along * remaining;
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
