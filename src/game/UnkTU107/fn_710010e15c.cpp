// Unit 107 (the kd-tree builder's boxes): the mean squared distance per axis from a point to the
// centres of a range of boxes, growing the box array on demand.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoxVector_b0236.h"
#include "game/UnkTU107.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 ComputeBoxCentersMeanSquaredDistanceToPoint(const void* self, UnkBoxVector_b0236* boxes, u32 begin, u32 end, const base::math::Vector3* point) {
    base::math::Vector3 sum(0.0f, 0.0f, 0.0f);
    u32 n = end - begin;
    for (u32 i = begin; i < end; ++i) {
        const UnkBox_b0236& box = BoxAt(boxes, i);
        f32 cx = (box.Float(0) + box.Float(2)) * 0.5f;
        f32 cy = (box.Float(1) + box.Float(3)) * 0.5f;
        f32 cz = 0.0f;
        f32 dx = cx - point->x;
        f32 dy = cy - point->y;
        f32 dz = cz - point->z;
        sum.x += dx * dx;
        sum.y += dy * dy;
        sum.z += dz * dz;
    }
    f32 count = (f32)n;
    sum.x /= count;
    sum.y /= count;
    sum.z /= count;
    return sum;
}
