// Unit 275: whether two transforms are equal: translations within 0.001 per component, then angles
// and scales within 0.001 when both have the masked parts, else the same matrix. Names are placeholders.
#include "game/UnkXformNode.h"
#include "types.h"

extern u32 g_unk_716e597848 __attribute__((visibility("hidden")));

static inline bool NearlyEqual(f32 a, f32 b) {
    return a - 0.001f <= b && a + 0.001f >= b;
}

static inline bool NearlyEqual(const base::math::Vector3& a, const base::math::Vector3& b) {
    return NearlyEqual(a.x, b.x) && NearlyEqual(a.y, b.y) && NearlyEqual(a.z, b.z);
}

bool fn_71001f81b8(const Transform* a, const Transform* b) {
    if (!NearlyEqual(a->m[0][3], b->m[0][3]))
        return false;
    if (!NearlyEqual(a->m[1][3], b->m[1][3]))
        return false;
    if (!NearlyEqual(a->m[2][3], b->m[2][3]))
        return false;
    if ((a->flags & b->flags & g_unk_716e597848) == g_unk_716e597848 && NearlyEqual(a->angle, b->angle) &&
        NearlyEqual(a->scale, b->scale))
        return true;
    if ((a->flags ^ b->flags) & 8)
        return false;
    return __builtin_memcmp(a->m, b->m, sizeof(a->m)) == 0;
}
