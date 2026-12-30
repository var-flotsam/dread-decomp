// Unit 107 (the kd-tree builder's boxes): the mean of the centres of a range of boxes, growing the box
// array on demand.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBoxVector_b0236.h"
#include "game/UnkTU107.h"
#include "game/UnkXformNode.h"
#include "types.h"

base::math::Vector3 fn_710010df80(UnkNoArg, UnkBoxVector_b0236* boxes, u32 first, u32 last) {
    base::math::Vector3 sum(0.0f, 0.0f, 0.0f);
    for (u32 i = first; i < last; ++i) {
        const UnkBox_b0236& box = BoxAt(boxes, i);
        f32 center_x = (box.min_x + box.max_x) * 0.5f;
        f32 center_y = (box.min_y + box.max_y) * 0.5f;
        sum.x += center_x;
        sum.y += center_y;
        sum.z += 0.0f;
    }
    f32 n = (f32)(last - first);
    sum.x = sum.x / n;
    sum.y = sum.y / n;
    sum.z = sum.z / n;
    return sum;
}
