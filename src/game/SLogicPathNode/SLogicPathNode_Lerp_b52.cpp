// SLogicPathNode unit (unit 2657 of tools/tu_map.py): a point along a list of 0x20-byte nodes whose
// fourth virtual (+0x18) gives the node's position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/SLogicPathNode.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::math::CVector3D;

struct UnkLogicPathPoint_b52 {
    virtual void vf_0();
    virtual void vf_1();
    virtual void vf_2();
    virtual const CVector3D* vf_3();
    u8 pad_0x8[0x18];
};

struct UnkLogicPathPoints_b52 {
    u8 pad_0x0[0x8];
    UnkLogicPathPoint_b52* data;
    u32 count;
};

// The position of node `index` moved `t` of the way towards node `index + 1` (zero when `index` is
// out of range, the node itself when it is the last).
UnkVec3Result fn_71010596ac(UnkLogicPathPoints_b52* self, s32 index, f32 t) {
    UnkVec3Result result(0, 0, 0);
    if (index >= 0 && (u32)index < self->count) {
        const CVector3D* a = self->data[(u32)index].vf_3();
        result.x = a->x;
        result.y = a->y;
        result.z = a->z;
        if ((u32)(index + 1) < self->count) {
            const CVector3D* b = self->data[(u32)(index + 1)].vf_3();
            f32 x = (b->x - result.x) * t + result.x;
            f32 y = (b->y - result.y) * t + result.y;
            f32 z = (b->z - result.z) * t + result.z;
            result.x = x;
            result.y = y;
            result.z = z;
        }
    }
    return result;
}
