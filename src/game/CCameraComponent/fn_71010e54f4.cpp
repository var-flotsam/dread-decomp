// CCameraComponent (unit 2691): the 2D box the view covers around the first object's position,
// from the field of view; false when there is none. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/tunable/CTunable.h"
#include "game/CCameraComponent.h"
#include "game/UnkTU311.h"
#include "game/UnkXformNode.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCamViewBox_l0e54f4 {
    f32 minX, minY, maxX, maxY;
};

struct UnkCamTarget_l0e54f4 {
    u8 pad_0x0[0x68];
    base::math::Vector3 position;
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_71010e54f4(CCameraComponent* self, UnkCamViewBox_l0e54f4* box) {
    if (!self->field_0x50.first)
        return false;
    auto* target = reinterpret_cast<UnkCamTarget_l0e54f4*>(self->field_0x50.first->value);
    if (!target)
        return false;
    base::math::Vector3 position = target->position;
    f32 z = position.z;
    f32 half_fov = static_cast<f32>(self->field_0xe4 * 3.14159265358979323846 / 180.0) * 0.5f;
    f32 half_width = tanf(half_fov) * z;
    f32 scale = fn_7100132fa0();
    f32 adjusted = fn_7100217ee0(static_cast<f32>(half_fov * 180.0f / 3.14159265358979323846), scale);
    f32 half_height = tanf(static_cast<f32>(adjusted * 3.14159265358979323846 / 180.0)) * z;
    base::math::CVector2D center;
    fn_710007b430(&center, reinterpret_cast<const base::math::CVector3D*>(&position));
    box->minX = center.x - half_width;
    box->minY = center.y - half_height;
    box->maxX = half_width + center.x;
    box->maxY = half_height + center.y;
    return true;
}
