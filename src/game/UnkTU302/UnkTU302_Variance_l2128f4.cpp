// Unit 302: the mean squared distance from a point of the positions of a range of 0x40-byte view boxes, growing the box array on demand.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU270.h"
#include "game/UnkTU301.h"
#include "game/UnkTU302.h"
#include "types.h"

struct UnkTreeNode_ovb0254;
struct UnkViewBox_b0247;

struct UnkUnit300Object_b65a1;

base::math::Vector3 fn_7100211a84(UnkUnit300Object_b65a1* self);

struct UnkBoxSlot_l2128f4 {
    u8 bytes[0x40];
};

struct UnkBoxArray_l2128f4 {
    UnkBoxSlot_l2128f4* data;  // 0x0
    u32 count;                 // 0x8
    u32 capacity;              // 0xc
    u32 step;                  // 0x10
    bool grows;                // 0x14
};

static inline UnkBoxSlot_l2128f4* SlotAt(UnkBoxArray_l2128f4* v, u32 index) {
    if (v->grows && v->count <= index) {
        u32 n = v->capacity;
        if (n <= index && v->step != 0)
            n = (index / v->step + 1) * v->step;
        auto* vec = reinterpret_cast<base::global::CRntVector<UnkTreeNode_ovb0254>*>(v);
        fn_71001ec680(vec, n);
        fn_71001ec680(vec, index + 1);
        for (u32 i = v->count; i < index + 1; ++i)
            fn_710021234c(reinterpret_cast<UnkViewBox_b0247*>(&v->data[i]));
        v->count = index + 1;
    }
    return &v->data[index];
}

base::math::Vector3 fn_71002128f4(UnkNoArg, UnkBoxArray_l2128f4* boxes, u32 first, u32 last,
                                  const base::math::Vector3* center) {
    base::math::Vector3 sum(0.0f, 0.0f, 0.0f);
    for (u32 i = first; i < last; ++i) {
        base::math::Vector3 p = fn_7100211a84(reinterpret_cast<UnkUnit300Object_b65a1*>(SlotAt(boxes, i)));
        f32 dx = p.x - center->x;
        f32 dy = p.y - center->y;
        f32 dz = p.z - center->z;
        sum.x += dx * dx;
        sum.y += dy * dy;
        sum.z += dz * dz;
    }
    f32 n = (f32)(last - first);
    sum.x = sum.x / n;
    sum.y = sum.y / n;
    sum.z = sum.z / n;
    return sum;
}
