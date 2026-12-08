// SNavMeshPath unit: finds the path segment nearest a point, with the fraction along it of the closest
// point and the squared distance to it. Names and layouts are placeholders.
#include <math.h>

#include "game/UnkVec3.h"
#include "types.h"

struct UnkVec3_71001262e0;

f32 fn_7100076640(const UnkVec3_71001262e0* a, const UnkVec3_71001262e0* b, const UnkVec3_71001262e0* p,
                  UnkVec3_71001262e0* closest, f32* t);

struct UnkNavElement_l2ac84c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const UnkVec3* vf_0x18();
    u8 pad_0x8[0x118];
};

#pragma pack(push, 4)
struct UnkNavMeshPath_l2ac84c {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
    UnkNavElement_l2ac84c elements[2];  // 0xc
};
#pragma pack(pop)

void fn_71002ac84c(UnkNavMeshPath_l2ac84c* self, const UnkVec3* point, s32* segment, f32* fraction,
                   f32* distance) {
    *segment = -1;
    *fraction = 0.0f;
    f32 best = 3.4028235e38f;
    s32 segments = self->count - 1;
    for (s32 i = 0; i < segments; ++i) {
        const UnkVec3* from = self->elements[i].vf_0x18();
        const UnkVec3* to = self->elements[i + 1].vf_0x18();
        UnkVec3 closest;
        closest.x = 0.0f;
        closest.y = 0.0f;
        closest.z = 0.0f;
        f32 d = fn_7100076640((const UnkVec3_71001262e0*)from, (const UnkVec3_71001262e0*)to,
                              (const UnkVec3_71001262e0*)point, (UnkVec3_71001262e0*)&closest, nullptr);
        if (d < best) {
            *segment = i;
            best = d;
            f32 dx = to->x - from->x;
            f32 dy = to->y - from->y;
            f32 dz = to->z - from->z;
            f32 length = sqrtf(dx * dx + dy * dy + dz * dz);
            f32 t = 0.0f;
            if (length > 1.1920929e-7f) {
                f32 cx = closest.x - from->x;
                f32 cy = closest.y - from->y;
                f32 cz = closest.z - from->z;
                t = sqrtf(cx * cx + cy * cy + cz * cz) / length;
            }
            *fraction = t;
        }
    }
    if (distance != nullptr)
        *distance = best;
}
