// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPlane_71001ba188.h"
#include "game/UnkSphere.h"
#include "types.h"

struct UnkPlaneSet_b0258g {
    u8 pad_0x0[0x1d8];
    UnkPlane_71001ba188 planes[6];  // 0x1d8
};

struct UnkBounds_b0258g;
bool fn_71001ba188(UnkPlaneSet_b0258g* self, UnkBounds_b0258g* bounds) {
    UnkSphere* b = reinterpret_cast<UnkSphere*>(bounds);
    if (b->field_0x4c)
        return true;
    // The point and the limit are read once; the plane index is stored back as it advances.
    const s32 x = b->cell[0];
    const s32 y = b->cell[1];
    const s32 z = b->cell[2];
    const s64 limit = b->radius_fixed;
    u8& first = reinterpret_cast<u8&>(b->field_0x4d);  // the plane to test first
    u8 plane = first;
    for (u32 i = 0; i < 6; ++i) {
        const UnkPlane_71001ba188& p = self->planes[plane];
        s32 dot = x * p.nx + y * p.ny + z * p.nz;
        if (p.d + dot >= limit)
            return false;
        u8 next = plane + 1;
        if (next == 6)
            next = 0;
        plane = next;
        first = plane;
    }
    return true;
}
