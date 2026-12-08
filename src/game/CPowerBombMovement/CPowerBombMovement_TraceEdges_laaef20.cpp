// CPowerBombMovement unit (tools/tu_map.py, unit 1612): casts from a position to bomb point a, then along the
// edges a->b and b->c, skipping points already marked in the mask, and returns the bits of the points whose
// cast hit. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "types.h"

// The twelve points around the bomb (offsets before its rotation).
__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164b6f8[12];

struct UnkPowerBombCaster_laaef20;
bool fn_7100aaf0b0(UnkPowerBombCaster_laaef20* caster, const base::math::Vector3* start,
                   const base::math::Vector3* dir);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u32 fn_7100aaef20(UnkPowerBombCaster_laaef20* caster, u16 skipMask, const base::math::Vector3* pos, u16 a,
                  u16 b, u16 c) {
    u32 bitA = 1 << a;
    if (skipMask & bitA) {
        return 0;
    }
    const base::math::Vector3& pa = g_unk_710164b6f8[a];
    u32 hits = fn_7100aaf0b0(caster, pos, &pa) ? bitA : 0;

    u32 bitB = 1 << b;
    if (skipMask & bitB) {
        return hits;
    }
    f32 bx = g_unk_710164b6f8[b].x;
    f32 by = g_unk_710164b6f8[b].y;
    f32 bz = g_unk_710164b6f8[b].z;
    base::math::Vector3 edgeAB(bx - pa.x, by - pa.y, bz - pa.z);
    {
        base::math::Vector3 start(pa.x + pos->x, pa.y + pos->y, pa.z + pos->z);
        hits |= fn_7100aaf0b0(caster, &start, &edgeAB) ? bitB : 0;
    }

    u32 bitC = 1 << c;
    if (skipMask & bitC) {
        return hits;
    }
    const base::math::Vector3& pc = g_unk_710164b6f8[c];
    base::math::Vector3 edgeBC(pc.x - bx, pc.y - by, pc.z - bz);
    base::math::Vector3 start(bx + pos->x, by + pos->y, bz + pos->z);
    hits |= fn_7100aaf0b0(caster, &start, &edgeBC) ? bitC : 0;
    return hits;
}
