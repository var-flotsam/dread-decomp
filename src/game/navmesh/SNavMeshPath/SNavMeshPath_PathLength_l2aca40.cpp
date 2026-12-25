// SNavMeshPath unit: the path length up to segment `segment` (whole segments before it) plus the given
// fraction of that segment.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

extern "C" f32 sqrtf(f32);

struct UnkNavElement_l2aca40 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* vf_0x18();
    u8 pad_0x8[0x118];
};
static_assert(sizeof(UnkNavElement_l2aca40) == 0x120, "UnkNavElement_l2aca40 layout");

#pragma pack(push, 4)
struct UnkNavMeshPath_l2aca40 {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
    UnkNavElement_l2aca40 elements[2];  // 0xc
};
#pragma pack(pop)

f32 fn_71002aca40(UnkNavMeshPath_l2aca40* self, s32 segment, f32 fraction) {
    if (segment < 0)
        return 0.0f;
    s32 i = 1;
    f32 length = 0.0f;
    for (; i <= segment; ++i)
        length += Distance(*self->elements[i].vf_0x18(), *self->elements[i - 1].vf_0x18());
    if (i < (s32)self->count)
        length += Distance(*self->elements[(u32)i].vf_0x18(), *self->elements[(u32)segment].vf_0x18()) * fraction;
    return length;
}
