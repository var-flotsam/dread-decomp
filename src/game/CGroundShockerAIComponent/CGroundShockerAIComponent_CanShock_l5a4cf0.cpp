// CGroundShockerAIComponent: whether the ground under the owner is level (45 to either side it lies no more than
// 5 higher or lower) and, when the owner has an electrifying area, the point on the ground is inside that area moved
// there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CAutomperAutomaticIrradiationAttack.h"
#include "game/UnkActor.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Matrix44;

struct UnkGroundShockerAI_l5a4cf0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a07c;  // the probe's offset from the owner

struct UnkProbeSelf_l5a4e9c;  // the same component, as the ground probe lays it out
bool fn_71005a4e9c(UnkProbeSelf_l5a4e9c* self, const CVector3D* offset, f32* distance, CVector3D* point);
struct UnkElectrifyingArea_ov110;
bool CElectrifyingAreaComponent_TestPositionAgainstAreaShape(UnkElectrifyingArea_ov110* self, const CVector3D* position, void* arg);

static inline CVector3D Vec(f32 x, f32 y, f32 z) {
    return {x, y, z};
}

static inline void SetTranslation(Matrix44* m, const CVector3D& position) {
    m->m[3] = position.x;
    m->m[7] = position.y;
    m->m[11] = position.z;
}

struct UnkShockerAI_b62a3;

bool fn_71005a4cf0(UnkShockerAI_b62a3* ai) {
    UnkGroundShockerAI_l5a4cf0* self = reinterpret_cast<UnkGroundShockerAI_l5a4cf0*>(ai);
    UnkProbeSelf_l5a4e9c* probe = reinterpret_cast<UnkProbeSelf_l5a4e9c*>(ai);
    f32 distance = -1.0f;
    CVector3D position = {0.0f, 0.0f, 0.0f};
    const bool found = fn_71005a4e9c(probe, &g_unk_710164a07c, &distance, &position);
    position.y += 0.1f;
    if (!found)
        return false;
    f32 height;
    {
        f32 left_distance = -1.0f;
        CVector3D left = Vec(0.0f, 0.0f, 0.0f);
        CVector3D offset = Vec(-45.0f, 0.0f, 0.0f);
        if (!fn_71005a4e9c(probe, &offset, &left_distance, &left))
            return false;
        height = distance;
        if (!(fabsf(height - left_distance) <= 5.0f))
            return false;
    }
    {
        f32 right_distance = -1.0f;
        CVector3D right = Vec(0.0f, 0.0f, 0.0f);
        CVector3D offset = Vec(45.0f, 0.0f, 0.0f);
        if (!fn_71005a4e9c(probe, &offset, &right_distance, &right) || !(fabsf(height - right_distance) <= 5.0f))
            return false;
    }

    auto* area = reinterpret_cast<UnkElectrifyingArea_ov110*>(fn_71003be154(self->owner));
    Matrix44 placement;
    base::math::CopyMatrix(&placement, fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38)));
    SetTranslation(&placement, position);
    if (area)
        return CElectrifyingAreaComponent_TestPositionAgainstAreaShape(area, &position, &placement);
    return true;
}
