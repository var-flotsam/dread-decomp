// CCameraComponent (unit 2691): the 2D box the view covers around the first object's position,
// from the field of view; false when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/tunable/CTunable.h"
#include "game/UnkCameraViewBox.h"
#include "game/UnkTU311.h"
#include "game/UnkXformNode.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCamTarget_l0e53dc {
    u8 pad_0x0[0x38];
    base::math::Vector3 position;
};

bool fn_71010e53dc(CCameraComponent* self, UnkCameraViewBox* box) {
    if (!self->ctrls_by_priority.first)
        return false;
    auto* target = reinterpret_cast<UnkCamTarget_l0e53dc*>(self->ctrls_by_priority.first->value);
    if (!target)
        return false;
    base::math::CVector2D center;
    base::math::Vector3 position = target->position;
    f32 z = position.z;
    f32 half_fov = static_cast<f32>(self->default_fov * 3.14159265358979323846 / 180.0) * 0.5f;
    f32 half_width = tanf(half_fov) * z;
    f32 scale = fn_7100132fa0();
    f32 adjusted = fn_7100217ee0(static_cast<f32>(half_fov * 180.0f / 3.14159265358979323846), scale);
    f32 half_height = tanf(static_cast<f32>(adjusted * 3.14159265358979323846 / 180.0)) * z;
    fn_710007b430(&center, reinterpret_cast<const base::math::CVector3D*>(&position));
    base::math::CVector2D min = {center.x - half_width, center.y - half_height};
    base::math::CVector2D max = {half_width + center.x, half_height + center.y};
    box->minX = min.x;
    box->minY = min.y;
    box->maxX = max.x;
    box->maxY = max.y;
    return true;
}
