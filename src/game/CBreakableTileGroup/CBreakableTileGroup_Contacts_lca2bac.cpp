// CBreakableTileGroup unit: tests every tile that is not broken against a box and writes a hit for
// each contact point found, up to a limit; true when any hit was written.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBox2D.h"
#include "game/UnkBreakableTileHits.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

bool fn_7100ca2bac(UnkHitTileGroup* self, const CVector3D* from, const CVector3D* to, u32 max_hits,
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

    u64 i = 0;
    bool found = false;
    for (; i < self->tile_count; i++) {
        UnkHitTile* tile = &self->tiles[i];
        if (tile->state == 2)
            continue;

        const UnkVec2Result lower = self->tiles[i].pos;
        const UnkVec2Result upper = lower + UnkVec2Result(100.0f, 100.0f);
        const UnkTileBox tile_box(lower, upper);
        UnkContactBuffer<4> contacts;
        contacts.count = 0;
        if (!fn_710012b330(&box, &tile_box, &contacts, true))
            continue;

        u64 count = contacts.count;
        for (u64 j = 0; j < count && *hit_count < max_hits; j++) {
            UnkTileHitRecord& out = hits[*hit_count];
            UnkContactPoint& point = PointAt(contacts, j);
            out.tile = tile;
            out.field_0x48 = self->field_0xcc;
            out.hit.flags |= 0x40;
            SetWeakRefAt0ToObjectHandle(&out.collider, self->collider);

            const UnkVec2Result center = (upper + lower) * 0.5f;
            point.point.z = self->z;
            CVector2D p;
            fn_710007b430(&p, &point.point);
            const CVector2D d{p.x - center.x, p.y - center.y};
            CVector3D normal;
            if (fabsf(d.x) > fabsf(d.y))
                normal = CVector3D{d.x < 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f};
            else
                normal = CVector3D{0.0f, d.y < 0.0f ? -1.0f : 1.0f, 0.0f};

            point.normal_a = base::math::Normalized(CVector3D{point.point.x - from->x, point.point.y - from->y, 0.0f});
            point.normal_b = normal;
            point.flags |= 0x30;

            out.hit = UnkTileContactHit(i, point);
            ++*hit_count;
            found = true;
        }
    }
    return found;
}
