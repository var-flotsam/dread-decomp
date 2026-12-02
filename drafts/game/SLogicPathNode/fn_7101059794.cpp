// SLogicPathNode unit: walks the path's 0x20-byte nodes (slot 3 answers a position) and finds the segment a
// distance along the path falls in, with the fraction along it. Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "game/UnkVec3.h"
#include "types.h"

struct UnkLocateNode {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const UnkVec3* vf_0x18();
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
};

struct UnkLocatePath {
    void** vtable;
    base::global::CRntVector<UnkLocateNode> nodes;
};

void fn_7101059794(UnkLocatePath* self, f32 distance, u32* segment, f32* fraction) {
    *segment = 0;
    *fraction = 0.0f;
    if (self->nodes.count < 2)
        return;
    f32 target = distance + -1.1920929e-7f;
    f32 walked = 0.0f;
    for (u64 i = 0; i + 1 < self->nodes.count && walked < target; ++i) {
        const UnkVec3* to = self->nodes.data[i + 1].vf_0x18();
        const UnkVec3* from = self->nodes.data[i].vf_0x18();
        f32 dx = to->x - from->x;
        f32 dy = to->y - from->y;
        f32 dz = to->z - from->z;
        f32 length = sqrtf(dx * dx + dy * dy + dz * dz);
        if (walked + length < target) {
            walked += length;
            *segment = i + 1;
        } else {
            *fraction = (distance - walked) / length;
            walked = distance;
        }
    }
}
