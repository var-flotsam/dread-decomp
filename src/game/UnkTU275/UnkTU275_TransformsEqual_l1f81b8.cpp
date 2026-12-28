// Unit 275: whether two transforms are equal: translations within 0.001 per component, then angles
// and scales within 0.001 when both have the masked parts, else the same matrix.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkXformNode.h"
#include "types.h"

extern u32 g_unk_716e597848 __attribute__((visibility("hidden")));

static const f32 kEpsilon = 0.001f;

// Whether two vectors are equal within the epsilon, component by component.
static inline bool NearlyEqual(const base::math::Vector3& a, const base::math::Vector3& b) {
    return a.x - kEpsilon <= b.x && a.x + kEpsilon >= b.x && a.y - kEpsilon <= b.y && a.y + kEpsilon >= b.y &&
           a.z - kEpsilon <= b.z && a.z + kEpsilon >= b.z;
}

// Whether the transform holds all the parts of the mask.
static inline bool HasParts(const Transform& transform, const u32& parts) {
    return (transform.flags & parts) == parts;
}

bool fn_71001f81b8(const Transform* a, const Transform* b) {
    const f32 ax = a->m[0][3];
    const f32 bx = b->m[0][3];
    if (ax - kEpsilon <= bx && ax + kEpsilon >= bx) {
        const f32 by = b->m[1][3];
        const f32 ay = a->m[1][3];
        if (ay - kEpsilon <= by && ay + kEpsilon >= by) {
            const f32 az = a->m[2][3];
            const f32 bz = b->m[2][3];
            if (az - kEpsilon <= bz && az + kEpsilon >= bz) {
                if (HasParts(*a, g_unk_716e597848) && HasParts(*b, g_unk_716e597848) &&
                    NearlyEqual(a->angle, b->angle) && NearlyEqual(a->scale, b->scale))
                    return true;
                if (HasParts(*a, 8) != HasParts(*b, 8))
                    return false;
                return __builtin_memcmp(a->m, b->m, sizeof(a->m)) == 0;
            }
            return false;
        }
        return false;
    }
    return false;
}
