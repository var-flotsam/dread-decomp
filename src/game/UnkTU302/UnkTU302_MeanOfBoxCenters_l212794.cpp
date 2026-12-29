// Unit 302: the mean of the positions of a range of 0x40-byte view boxes, growing the box array on demand.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/Vector3.h"
#include "game/UnkBoxArray.h"
#include "game/UnkTU302.h"
#include "types.h"

struct UnkUnit300Object_b65a1;

base::math::Vector3 fn_7100211a84(UnkUnit300Object_b65a1* self);

base::math::Vector3 fn_7100212794(UnkNoArg, UnkBoxArray_l212794* array, u32 first, u32 last) {
    auto* boxes = reinterpret_cast<UnkBoxArray*>(array);
    base::math::Vector3 sum(0.0f, 0.0f, 0.0f);
    for (u32 i = first; i < last; ++i) {
        base::math::Vector3 p = fn_7100211a84(reinterpret_cast<UnkUnit300Object_b65a1*>(SlotAt(boxes, i)));
        sum.x += p.x;
        sum.y += p.y;
        sum.z += p.z;
    }
    f32 n = (f32)(last - first);
    sum.x = sum.x / n;
    sum.y = sum.y / n;
    sum.z = sum.z / n;
    return sum;
}
