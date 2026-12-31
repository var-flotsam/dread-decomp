// CBreakableTileGroup's unit: the tiles of the group a circle overlaps. With `each_contact`, each
// contact point found becomes a hit (as in fn_7100ca2bac); otherwise each tile touched is written once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBreakableTileHits.h"
#include "game/UnkCircle2D.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkHit;

bool fn_71001276b0(const UnkCircle2D* a, const void* b, UnkContactBuffer<8>* out, bool flag);

static const f32 kTileSize = 100.0f;

// The cell a point lies in; it may be off the grid.
static inline CVector2D CellAt(const CVector2D& point, const CVector2D& origin) {
    const CVector2D offset = (point - origin) + CVector2D{0.001f, 0.001f};
    const CVector2D cell{offset.x / kTileSize, offset.y / kTileSize};
    return CVector2D{floorf(cell.x), floorf(cell.y)};
}

// A cell along one axis, clamped to the grid.
static inline f32 ClampCell(f32 cell, u32 cells) {
    const f32 last = cells - 1;
    const bool inside = !(cell <= 0.0f);
    const f32 clamped = cell >= last ? last : cell;
    return inside ? clamped : 0.0f;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100ca257c(void* where, void* filter, bool each_contact, u32 max, UnkHit* hits, u32* count, f32 f) {
    UnkHitTileGroup* self = static_cast<UnkHitTileGroup*>(where);
    const CVector2D* from = static_cast<const CVector2D*>(filter);
    UnkTileHitRecord* records = reinterpret_cast<UnkTileHitRecord*>(hits);

    const CVector2D cell = CellAt(*from, self->origin);
    const f32 column = ClampCell(cell.x, self->width);
    const f32 row = ClampCell(cell.y, self->height);
    f32 reach = f / kTileSize;
    reach = reach > 1.0f ? reach : 1.0f;
    if (column < -reach || row < -reach)
        return false;
    if (column >= reach + self->width || row >= reach + self->height)
        return false;

    const UnkCircle2D circle{from->x, from->y, f};
    UnkContactBuffer<8> contacts;
    contacts.count = 0;
    bool found = false;
    for (u32 i = 0; i < self->tile_count; i++) {
        UnkHitTile* tile = &self->tiles[i];
        if (tile->state == 2)
            continue;

        const UnkVec2Result lower = self->tiles[i].pos;
        const UnkVec2Result upper = lower + UnkVec2Result(kTileSize, kTileSize);
        const UnkTileBox tile_box(lower, upper);
        contacts.count = 0;
        if (!fn_71001276b0(&circle, &tile_box, &contacts, true))
            continue;

        if (each_contact) {
            const u64 point_count = contacts.count;
            for (u64 j = 0; j < point_count && *count < max; j++) {
                UnkTileHitRecord& out = records[*count];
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
                CVector3D side;
                if (fabsf(d.x) > fabsf(d.y))
                    side = CVector3D{d.x < 0.0f ? -1.0f : 1.0f, 0.0f, 0.0f};
                else
                    side = CVector3D{0.0f, d.y < 0.0f ? -1.0f : 1.0f, 0.0f};

                const f32 dx = point.point.x - from->x;
                const f32 dy = point.point.y - from->y;
                point.normal_a = base::math::Normalized(CVector3D{dx, dy, 0.0f});
                point.normal_b = side;
                point.flags |= 0x30;

                out.hit = UnkTileContactHit(i, point);
                ++*count;
                found = true;
            }
        } else if (*count < max) {
            records[*count].tile = tile;
            ++*count;
            found = true;
        }
    }
    return found;
}
