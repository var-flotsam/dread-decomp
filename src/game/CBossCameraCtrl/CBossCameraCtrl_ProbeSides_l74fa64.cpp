// Unit 1164 (CBossCameraCtrl): casts a segment to each side of a camera of the given width and gives, per
// side, the distance from that edge to the collision hit (250 without one). Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector3D;

// The sub-area manager (g_unk_7101d47360) as this function reads it.
struct UnkSubArea_l74fa64 {
    u8 pad_0x0[0x930];
    UnkTree* tree;
};
static_assert(__builtin_offsetof(UnkSubArea_l74fa64, tree) == 0x930, "UnkSubArea_l74fa64 layout");

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

void fn_710074fa64(void* self, const CVector3D* pos, const f32* width, f32* out_left, f32* out_right) {
    *out_left = 250.0f;
    *out_right = 250.0f;
    const base::math::Vector3& center = reinterpret_cast<const base::math::Vector3&>(*pos);
    UnkTree* tree = reinterpret_cast<UnkSubArea_l74fa64*>(SubAreaManager())->tree;

    UnkHit_ld5b268 left;
    {
        const base::math::Vector3 dir(-1.0f, 0.0f, 0.0f);
        const base::math::Vector3 from = center + dir * *width * 0.5f;
        const base::math::Vector3 to = center + dir * (*width * 0.5f + *out_left);
        if (fn_7100d5b268(tree, 4, reinterpret_cast<const CVector3D*>(&from), reinterpret_cast<const CVector3D*>(&to), &left, true, true))
            *out_left = __builtin_fabsf(pos->x + *width * -0.5f - left.point.x);
    }

    UnkHit_ld5b268 right;
    {
        const base::math::Vector3 dir(1.0f, 0.0f, 0.0f);
        const base::math::Vector3 from = center + dir * *width * 0.5f;
        const base::math::Vector3 to = center + dir * (*width * 0.5f + *out_right);
        if (fn_7100d5b268(tree, 4, reinterpret_cast<const CVector3D*>(&from), reinterpret_cast<const CVector3D*>(&to), &right, true, true))
            *out_right = __builtin_fabsf(pos->x + *width * 0.5f - right.point.x);
    }
}
