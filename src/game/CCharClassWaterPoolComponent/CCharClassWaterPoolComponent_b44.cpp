// A constructor in the CCharClassWaterPoolComponent unit (tools/tu_map.py unit 1396): the 0x40-byte
// object fn_71004076e4 builds at +0x14750 (its base vtable, an empty array with capacity 10, flags
// 0xf and the default allocator, then its own vtable g_unk_7101a33fa0), followed by a cleared word
// and -1 at +0x40.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkWaterPoolListBase_b44a2 {
    void** vtable;
    void* data;  // 0x8
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x1c;
    u32 flags;
    base::IAllocator* allocator;  // 0x28
    u32 field_0x30;
    void* field_0x38;

    UnkWaterPoolListBase_b44a2() {
        vtable = g_unk_7101a20998 + 2;
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x1c = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
        field_0x30 = 0;
        vtable = g_unk_7101a33fa0 + 2;
        field_0x38 = nullptr;
    }
};

struct UnkWaterPoolList_b44a2 : UnkWaterPoolListBase_b44a2 {
    f32 field_0x40 = -1.0f;
};

void fn_710090bf18(UnkWaterPoolList_b44a2* self) { new (self) UnkWaterPoolList_b44a2(); }
