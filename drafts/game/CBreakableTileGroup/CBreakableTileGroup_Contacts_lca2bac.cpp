// CBreakableTileGroup: tests every tile that is not broken against a box and writes a hit for each
// contact point found, up to a limit; true when any hit was written.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkBox2D.h"
#include "game/UnkWeakRefAt.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// One contact point (0x2c bytes): the position, two vectors that belong to the first and the
// second shape of the pair (swapped when the pair is reported the other way round), and flags.
struct UnkContactPoint {
    CVector3D pos;
    CVector3D field_0xc;
    CVector3D field_0x18;
    u32 field_0x24;
    u32 flags;

    UnkContactPoint() = default;
    // Copied word by word (fn_7100d574c4 too).
    UnkContactPoint(const UnkContactPoint& o)
        : pos{o.pos.x, o.pos.y, o.pos.z}, field_0xc{o.field_0xc.x, o.field_0xc.y, o.field_0xc.z},
          field_0x18{o.field_0x18.x, o.field_0x18.y, o.field_0x18.z}, field_0x24(o.field_0x24), flags(o.flags) {}
};
static_assert(sizeof(UnkContactPoint) == 0x2c, "UnkContactPoint layout");

template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint points[N];
};

// The point at `index`, the points up to it zeroed and counted first when it lies past the count.
template <u32 N>
static inline UnkContactPoint& PointAt(UnkContactBuffer<N>& buf, u64 index) {
    if (index >= buf.count) {
        for (u64 k = buf.count; k <= index; k++)
            buf.points[k] = UnkContactPoint();
        buf.count = index + 1;
    }
    return buf.points[index];
}

// One tile of the group (0xa8 bytes).
struct UnkBreakableTile {
    u8 pad_0x0[0x28];
    f32 x;  // 0x28
    f32 y;  // 0x2c
    u8 pad_0x30[0x8];
    s32 state;  // 0x38, 2 when broken
    u8 pad_0x3c[0x6c];
};
static_assert(sizeof(UnkBreakableTile) == 0xa8, "UnkBreakableTile layout");

struct UnkBreakableTileGroup {
    u8 pad_0x0[0x20];
    f32 z;  // 0x20
    u8 pad_0x24[0x1c];
    u32 tile_count;            // 0x40
    UnkBreakableTile* tiles;   // 0x48
    u8 pad_0x50[0x7c];
    u32 field_0xcc;
    UnkWeakTarget* field_0xd0;
};
static_assert(__builtin_offsetof(UnkBreakableTileGroup, field_0xd0) == 0xd0, "UnkBreakableTileGroup layout");

// A contact point as it is reported, with the index of the tile.
struct UnkTileHit {
    s32 tile;
    CVector3D pos;
    CVector3D field_0x10;
    CVector3D field_0x1c;
    u32 field_0x28;
    u32 flags;
};

// One hit written out (0x50 bytes).
struct UnkTileHitRecord {
    UnkBreakableTile* tile;
    UnkWeakRefAt<0> owner;  // 0x8
    u8 pad_0x10[0x8];
    UnkTileHit hit;  // 0x18
    u32 field_0x48;
    u8 pad_0x4c[0x4];
};
static_assert(sizeof(UnkTileHitRecord) == 0x50, "UnkTileHitRecord layout");

bool fn_7100ca2bac(UnkBreakableTileGroup* self, const CVector3D* from, const CVector3D* to, u32 max_hits,
                   UnkTileHitRecord* hits, u32* hit_count) {
    UnkBox2D box;
    {
        CVector2D lo;
        fn_710007b430(&lo, from);
        CVector2D hi;
        fn_710007b430(&hi, to);
        box.x0 = lo.x;
        box.y0 = lo.y;
        box.x1 = hi.x;
        box.y1 = hi.y;
    }

    bool found = false;
    for (u64 i = 0; i < self->tile_count; i++) {
        UnkBreakableTile* tile = &self->tiles[i];
        if (tile->state == 2)
            continue;

        f32 x = self->tiles[i].x;
        f32 y = self->tiles[i].y;
        UnkBox2D tile_box;
        tile_box.x0 = x;
        tile_box.y0 = y;
        tile_box.x1 = x + 100.0f;
        tile_box.y1 = y + 100.0f;
        UnkContactBuffer<4> contacts;
        contacts.count = 0;
        if (!fn_710012b330(&box, &tile_box, &contacts, true))
            continue;
        u64 count = contacts.count;
        if (count == 0)
            continue;
        u32 n = *hit_count;
        if (n >= max_hits)
            continue;

        f32 center_x = (tile_box.x1 + x) * 0.5f;
        f32 center_y = (tile_box.y1 + y) * 0.5f;
        for (u64 j = 0;; j++) {
            UnkTileHitRecord& out = hits[n];
            UnkContactPoint& point = PointAt(contacts, j);
            out.tile = tile;
            out.field_0x48 = self->field_0xcc;
            out.hit.flags |= 0x40;
            SetWeakRefAt0ToObjectHandle(&out.owner, self->field_0xd0);

            point.pos.z = self->z;
            CVector2D p;
            fn_710007b430(&p, &point.pos);
            f32 dx = p.x - center_x;
            f32 dy = p.y - center_y;
            f32 sx = dx < 0.0f ? -1.0f : 1.0f;
            f32 sy = dy < 0.0f ? -1.0f : 1.0f;
            f32 side_x, side_y;
            if (fabsf(dx) > fabsf(dy)) {
                side_x = sx;
                side_y = 0.0f;
            } else {
                side_x = 0.0f;
                side_y = sy;
            }

            f32 nx = point.pos.x - from->x;
            f32 ny = point.pos.y - from->y;
            f32 nz = 0.0f;
            f32 inv = 1.0f / (sqrtf(nx * nx + ny * ny + nz * nz) + 0.0001f);
            point.field_0xc.x = nx * inv;
            point.field_0xc.y = ny * inv;
            point.field_0xc.z = nz * inv;
            point.field_0x18.x = side_x;
            point.field_0x18.y = side_y;
            point.field_0x18.z = 0.0f;
            point.flags |= 0x30;

            out.hit.tile = i;
            out.hit.pos = point.pos;
            out.hit.field_0x10 = point.field_0xc;
            out.hit.field_0x1c = point.field_0x18;
            out.hit.field_0x28 = point.field_0x24;
            out.hit.flags = point.flags | 1;
            n = ++*hit_count;
            found = true;
            if (j == count - 1 || n >= max_hits)
                break;
        }
    }
    return found;
}
