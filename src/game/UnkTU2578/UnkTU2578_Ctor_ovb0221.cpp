// Unit 2578 (no reflected class): the sound-id manager's constructor (the 0x150-byte object at g_unk_7101d47320, whose
// layout src/game/UnkSoundIdRegistry.cpp describes, created by src/engine/UnkStartupManagers.cpp): a chained map of
// registrations with 11 buckets, three lists of (id, instance) nodes and one of instances, each behind a vtable
// pointer (the objects of src/game_7100ece7fc/fn_7100f02528.cpp), the two item pointers, the blend colour (1, 1),
// the enabled flag and the stack of blend ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkVtableList.h"
#include <new>

#include "base/UnkChainedMap.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2578.h"
#include "types.h"

struct UnkSoundIdNodeA;
struct UnkSoundIdNodeB;

// A list of reference nodes behind a vtable pointer.
template <void** Vtable, class Node>
struct UnkSoundIdListOwner : base::UnkVtableList<Node> {
    UnkSoundIdListOwner() {
        this->vtable = &Vtable[2];
        this->count = 0;
        this->head = nullptr;
        this->tail = nullptr;
        this->allocator = GetDefaultAllocator();
        this->flags = 0x13;
    }
};

struct UnkMap11 : UnkChainedMap {
    inline UnkMap11() { ResizeBuckets(11); }
};

struct UnkStruct_0x128_ovb0221 {
    UnkMap11 map;
    UnkSoundIdListOwner<g_unk_7101caa208, UnkSoundIdNodeA> field_0x48;
    UnkSoundIdListOwner<g_unk_7101caa208, UnkSoundIdNodeA> field_0x78;
    UnkSoundIdListOwner<g_unk_7101caa208, UnkSoundIdNodeA> field_0xa8;
    UnkSoundIdListOwner<g_unk_7101caa228, UnkSoundIdNodeB> field_0xd8;
    void* field_0x108;
    void* field_0x110;
    f32 field_0x118;
    f32 field_0x11c;
    u16 field_0x120;
    bool field_0x122;
    base::global::CRntVector<u32> field_0x128;

    UnkStruct_0x128_ovb0221()
        : field_0x108(nullptr), field_0x110(nullptr), field_0x118(1.0f), field_0x11c(1.0f), field_0x120(0),
          field_0x122(true), field_0x128(0xf) {}
};
static_assert(sizeof(UnkStruct_0x128_ovb0221) == 0x150, "UnkStruct_0x128_ovb0221 layout");

__attribute__((flatten)) void fn_7100ef3494(UnkStruct_0x128_ovb0221* self) {
    new (self) UnkStruct_0x128_ovb0221;
}
