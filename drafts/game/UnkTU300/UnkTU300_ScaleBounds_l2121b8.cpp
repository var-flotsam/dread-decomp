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
    f32 center_x = center.x;
    f32 center_y = center.y;
    f32 center_z = center.z;
    // Each corner's offset from the centre, scaled.
    Vector3 to_min(min.x - center_x, min.y - center_y, min.z - center_z);
    Vector3 to_max(max.x - center_x, max.y - center_y, max.z - center_z);
    to_min = Vector3(to_min.x * scale->x, to_min.y * scale->y, to_min.z * scale->z);
    min.z = center_z + to_min.z;
    to_max = Vector3(to_max.x * scale->x, to_max.y * scale->y, to_max.z * scale->z);
    min.x = center_x + to_min.x;
    min.y = center_y + to_min.y;
    max.x = center_x + to_max.x;
    max.y = center_y + to_max.y;
    max.z = center_z + to_max.z;
    self->SetMax(max);
    self->SetMin(min);
}
