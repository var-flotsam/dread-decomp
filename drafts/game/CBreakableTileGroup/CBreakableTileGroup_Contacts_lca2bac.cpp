// CBreakableTileGroup unit: tests every tile that is not broken against a box and writes a hit for
// each contact point found, up to a limit; true when any hit was written.
// Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVectorOps.h"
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

// The contact points a shape pair test writes: a count, then up to N points.
template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPoint points[N];
};

// The point at `index`, the points up to it zeroed and counted first when it lies past the count.
static inline UnkContactPoint& PointAt(UnkContactBuffer<4>& buf, u64 index) {
    if (buf.count <= index) {
        __builtin_memset(&buf.points[buf.count], 0,
                         (u64)((u32)index - buf.count) * sizeof(UnkContactPoint) + sizeof(UnkContactPoint));
        buf.count = index + 1;
    }
    return buf.points[index];
}

// One tile of the group (0xa8 bytes).
struct UnkBreakableTile_ca2bac {
    u8 pad_0x0[0x28];
    CVector2D pos;  // 0x28
    u8 pad_0x30[0x8];
    s32 state;  // 0x38, 2 when broken
    u8 pad_0x3c[0x6c];
};
static_assert(sizeof(UnkBreakableTile_ca2bac) == 0xa8, "UnkBreakableTile layout");

struct UnkBreakableTileGroup_ca2bac {
    u8 pad_0x0[0x20];
    f32 z;  // 0x20
    u8 pad_0x24[0x1c];
    u32 tile_count;                  // 0x40
    UnkBreakableTile_ca2bac* tiles;  // 0x48
    u8 pad_0x50[0x7c];
    u32 field_0xcc;
    UnkWeakTarget* field_0xd0;
};
static_assert(__builtin_offsetof(UnkBreakableTileGroup_ca2bac, field_0xd0) == 0xd0, "UnkBreakableTileGroup layout");

struct UnkTileBox_ca2bac {
    CVector2D min;
    CVector2D max;
};

// A contact point as it is reported, with the index of the tile.
struct UnkTileHit_ca2bac {
    s32 tile;
    CVector3D pos;
    CVector3D field_0x10;
    CVector3D field_0x1c;
    u32 field_0x28;
    u32 flags;

    UnkTileHit_ca2bac(s32 tile_, const UnkContactPoint& p)
        : tile(tile_), pos{p.pos.x, p.pos.y, p.pos.z}, field_0x10{p.field_0xc.x, p.field_0xc.y, p.field_0xc.z},
          field_0x1c{p.field_0x18.x, p.field_0x18.y, p.field_0x18.z}, field_0x28(p.field_0x24), flags(p.flags | 1) {}
};

// One hit written out (0x50 bytes).
struct UnkTileHitRecord_ca2bac {
    UnkBreakableTile_ca2bac* tile;
    UnkWeakRefAt<0> owner;  // 0x8
    u8 pad_0x10[0x8];
    UnkTileHit_ca2bac hit;  // 0x18
    u32 field_0x48;
    u8 pad_0x4c[0x4];
};
static_assert(sizeof(UnkTileHitRecord_ca2bac) == 0x50, "UnkTileHitRecord layout");

bool fn_7100ca2bac(UnkBreakableTileGroup_ca2bac* self, const CVector3D* from, const CVector3D* to, u32 max_hits,
                   UnkTileHitRecord_ca2bac* hits, u32* hit_count) {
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
        UnkBreakableTile_ca2bac* tile = &self->tiles[i];
        if (tile->state == 2)
            continue;

        UnkTileBox_ca2bac tile_box;
        tile_box.min = self->tiles[i].pos;
        tile_box.max.x = tile_box.min.x + 100.0f;
        tile_box.max.y = tile_box.min.y + 100.0f;
        UnkContactBuffer<4> contacts;
        contacts.count = 0;
        if (!fn_710012b330(&box, &tile_box, &contacts, true))
            continue;

        u64 count = contacts.count;
        for (u64 j = 0; j < count && *hit_count < max_hits; j++) {
            const CVector2D center = (tile_box.max + tile_box.min) * 0.5f;
            UnkContactPoint& point = PointAt(contacts, j);
            UnkTileHitRecord_ca2bac& out = hits[*hit_count];
            out.tile = tile;
            out.field_0x48 = self->field_0xcc;
            out.hit.flags |= 0x40;
            SetWeakRefAt0ToObjectHandle(&out.owner, self->field_0xd0);

            point.pos.z = self->z;
            CVector2D p;
            fn_710007b430(&p, &point.pos);
            const CVector2D d = p - center;
            CVector3D normal;
            if (fabsf(d.x) > fabsf(d.y))
                normal = CVector3D{d.x < 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f};
            else
                normal = CVector3D{0.0f, d.y < 0.0f ? -1.0f : 1.0f, 0.0f};

            point.field_0xc = base::math::Normalized(CVector3D{point.pos.x - from->x, point.pos.y - from->y, 0.0f});
            point.field_0x18 = normal;
            point.flags |= 0x30;

            out.hit = UnkTileHit_ca2bac(i, point);
            ++*hit_count;
            found = true;
        }
    }
    return found;
}
