// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU210.h"
#include "types.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU174.h"

extern u32 g_unk_716e34c3dc;
extern UnkObj_71001541a0* g_unk_716e34c3b8;

void fn_710016e910();

// The value fn_7100154020 takes by pointer: one u32 that starts at zero. The default one is a
// function-local static (g_unk_716e34c2a0, guard g_unk_716e34c2a8).
struct UnkCount_710016e75c {
    u32 field_0x0;  // 0x0

    UnkCount_710016e75c() { field_0x0 = 0; }

    static UnkCount_710016e75c GetDefault() {
        static UnkCount_710016e75c s_default;
        return s_default;
    }
};

void fn_710016e75c() {
    // Two triangles per quad, three indices each: the first quad's second triangle starts at index 3.
    u16* indices = static_cast<u16*>(GetDefaultAllocator()->Allocate(0x3000, 8, 0x30));
    u16* secondTriangle = indices + 3;
    g_unk_716e34c3c0 = static_cast<void**>(GetDefaultAllocator()->Allocate(0x10, 8, 0x30));
    for (u32 i = 0; i < 0x400; ++i) {
        u16 corner0 = i * 4;
        u16 corner1 = i * 4 + 1;
        u16 corner2 = i * 4 + 2;
        u16 corner3 = i * 4 + 3;
        indices[i * 6 + 0] = corner0;
        indices[i * 6 + 1] = corner1;
        indices[i * 6 + 2] = corner2;
        secondTriangle[i * 6 + 0] = corner2;
        secondTriangle[i * 6 + 1] = corner1;
        secondTriangle[i * 6 + 2] = corner3;
    }
    g_unk_716e34c3c0[0] = GetDefaultAllocator()->Allocate(0x24000, 8, 0x30);
    void* second = GetDefaultAllocator()->Allocate(0x24000, 8, 0x30);
    void** buffers = g_unk_716e34c3c0;
    buffers[1] = second;
    g_unk_716e34c3d0 = buffers[g_unk_716e34c3c8];
    g_unk_716e34c3d8 = 0;
    g_unk_716e34c3dc = 0;
    UnkCount_710016e75c count = UnkCount_710016e75c::GetDefault();
    fn_7100154020(&g_unk_716e34c3b8, 0x3000, &count.field_0x0, indices, 1, 2);
    fn_710016e910();
    GetDefaultAllocator()->Free(indices);
}
