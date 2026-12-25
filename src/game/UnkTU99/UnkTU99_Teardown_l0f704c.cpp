// UnkTU99 (base::snd::CSoundSystemATK): tears down the sound system's maps, vectors and node pool in
// reverse member order, then hands the rest to fn_71000f7710.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU99.h"

namespace {

using base::IAllocator;

// A vector of pointers whose buffer comes from `allocator`.
struct UnkPtrVec {
    void** data;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x10];
    IAllocator* allocator;

    void Destroy() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};
static_assert(sizeof(UnkPtrVec) == 0x28, "");

struct UnkMapNode_l0f704c {
    u8 pad_0x0[0x10];
    UnkMapNode_l0f704c* next;
};

// A hash map: its nodes are chained from `head`, its buckets are a vector of pointers.
struct UnkNodeMap {
    IAllocator* allocator;
    u8 pad_0x8[4];
    u32 size;
    UnkPtrVec buckets;
    u64 field_0x38;
    UnkMapNode_l0f704c* head;

    void Destroy() {
        if (size) {
            for (UnkMapNode_l0f704c* node = head; node;) {
                UnkMapNode_l0f704c* next = node->next;
                allocator->Free(node);
                node = next;
            }
            __builtin_memset(buckets.data, 0, buckets.capacity * sizeof(void*));
            size = 0;
            field_0x38 = 0;
            head = nullptr;
        }
        buckets.Destroy();
    }
};
static_assert(sizeof(UnkNodeMap) == 0x48, "");

// A pool of nodes over one buffer, with a vector beside it.
struct UnkNodePool {
    IAllocator* allocator;
    u8 pad_0x8[8];
    BlockFreeList list;
    UnkPtrVec items;
    u64 field_0x60;

    void Destroy() {
        if (void* buffer = list.buffer) {
            BlockFreeList_Reset(&list);
            items.count = 0;
            allocator->Free(buffer);
            allocator = nullptr;
        }
        items.Destroy();
    }
};

struct UnkSoundTables {
    UnkNodeMap map_a;
    UnkNodeMap map_b;
    UnkPtrVec vec_a;
    UnkPtrVec vec_b;

    void Destroy() {
        vec_b.Destroy();
        vec_a.Destroy();
        map_b.Destroy();
        map_a.Destroy();
    }
};

}  // namespace

struct UnkSoundSystem {
    u8 pad_0x0[0x280];
    UnkPtrVec field_0x280;
    u8 pad_0x2a8[0xe0];
    UnkNodePool field_0x388;
    UnkPtrVec field_0x3f0;
    UnkPtrVec field_0x418;
    UnkPtrVec field_0x440;
    UnkPtrVec field_0x468;
    UnkPtrVec field_0x490;
    UnkNodeMap field_0x4b8;
    u8 pad_0x500[0x400288];
    UnkSoundTables field_0x400788;
};
static_assert(__builtin_offsetof(UnkSoundSystem, field_0x3f0) == 0x3f0, "");
static_assert(__builtin_offsetof(UnkSoundSystem, field_0x4b8) == 0x4b8, "");
static_assert(__builtin_offsetof(UnkSoundSystem, field_0x400788) == 0x400788, "");

struct UnkSoundSystem_l0f7348;
void fn_71000f7348(UnkSoundSystem_l0f7348* self);
UnkSoundSystem* fn_71000f7710(UnkSoundSystem* self);

UnkSoundSystem* fn_71000f704c(UnkSoundSystem* self) {
    if (g_unk_7101d685c8)
        fn_71000f7348(reinterpret_cast<UnkSoundSystem_l0f7348*>(self));
    self->field_0x400788.Destroy();
    self->field_0x4b8.Destroy();
    self->field_0x490.Destroy();
    self->field_0x468.Destroy();
    self->field_0x440.Destroy();
    self->field_0x418.Destroy();
    self->field_0x3f0.Destroy();
    self->field_0x388.Destroy();
    self->field_0x280.Destroy();
    return fn_71000f7710(self);
}
