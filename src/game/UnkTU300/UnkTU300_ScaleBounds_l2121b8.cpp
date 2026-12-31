// A unit with no known name (unit 300): scales an object's bounds about their centre, each axis by its own
// factor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "types.h"

using base::math::Vector3;

struct UnkBounds_l2121b8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void SetMin(const Vector3& min);
    virtual void SetMax(const Vector3& max);
    virtual Vector3 GetMin();
    virtual Vector3 GetMax();
    virtual Vector3 GetCenter();
};

void fn_71002121b8(UnkBounds_l2121b8* self, const Vector3* scale) {
    Vector3 center = self->GetCenter();
    Vector3 min = self->GetMin();
    Vector3 max = self->GetMax();
    const f32 center_x = center.x;
    const f32 to_min_x = min.x - center_x;
    const f32 to_min_z = min.z - center.z;
    const f32 max_x = max.x;
    const f32 to_max_y = max.y - center.y;
    const f32 to_max_z = max.z - center.z;
    const f32 scaled_min_y = (min.y - center.y) * scale->y;
    const f32 scaled_min_z = to_min_z * scale->z;
    const f32 scaled_max_x = (max_x - center_x) * scale->x;
    const f32 scaled_max_y = to_max_y * scale->y;
    const f32 scaled_max_z = to_max_z * scale->z;
    min.x = center_x + to_min_x * scale->x;
    min.y = center.y + scaled_min_y;
    min.z = center.z + scaled_min_z;
    max.x = center_x + scaled_max_x;
    max.y = center.y + scaled_max_y;
    max.z = center.z + scaled_max_z;
    self->SetMax(max);
    self->SetMin(min);
}
