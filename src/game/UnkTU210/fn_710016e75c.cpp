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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710016e75c() {
    u16* indices = static_cast<u16*>(GetDefaultAllocator()->Allocate(0x3000, 8, 0x30));
    g_unk_716e34c3c0 = static_cast<void**>(GetDefaultAllocator()->Allocate(0x10, 8, 0x30));
    // Two triangles per quad.
    for (u32 i = 0; i < 0x400; ++i) {
        indices[i * 6 + 0] = i * 4;
        indices[i * 6 + 1] = i * 4 + 1;
        indices[i * 6 + 2] = i * 4 + 2;
        indices[i * 6 + 3] = i * 4 + 2;
        indices[i * 6 + 4] = i * 4 + 1;
        indices[i * 6 + 5] = i * 4 + 3;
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
