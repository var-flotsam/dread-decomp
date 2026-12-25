// Unit 604: the copy constructor of a list of 8-byte values in 0x10-byte nodes over an embedded block
// pool: the pool is sized like the other's, then the other's values are appended in order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU604.h"
#include "types.h"

struct UnkValuePool_l3f9d0c {
    char* vtable;
    base::IAllocator* parent;
    BlockFreeList blocks;
};

struct UnkValueNode_l3f9d0c {
    u64 value;
    UnkValueNode_l3f9d0c* next;
};

struct UnkValueList_l3f9d0c {
    void** vtable;
    u32 count;
    UnkValueNode_l3f9d0c* head;     // 0x10
    UnkValueNode_l3f9d0c* tail;     // 0x18
    base::IAllocator* allocator;    // 0x20: the pool once it has one
    u32 flags;                      // 0x28
    UnkValuePool_l3f9d0c pool;      // 0x30
    u32 field_0x68;
    bool field_0x6c;

    void PushBack(UnkValueNode_l3f9d0c* node) {
        if (count == 0) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
        }
        ++count;
    }
};
static_assert(sizeof(UnkValueList_l3f9d0c) == 0x70, "layout");

void fn_71003f9d0c(UnkValueList_l3f9d0c* self, const UnkValueList_l3f9d0c* other) {
    using Node = UnkValueNode_l3f9d0c;
    self->vtable = g_unk_7101a32680 + 2;
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
    self->allocator = GetDefaultAllocator();
    self->flags = 0x13;
    self->vtable = g_unk_7101a32660 + 2;
    self->pool.vtable = g_block_pool_vtable + 0x10;
    self->pool.parent = nullptr;
    BlockFreeList_Construct(&self->pool.blocks);
    self->field_0x68 = 0;
    self->field_0x6c = false;
    u32 flags = other->flags;
    self->flags = flags;
    base::IAllocator* source = other->pool.parent;
    if (!source) {
        self->allocator = other->allocator;
        return;
    }
    u64 other_size = other->pool.blocks.size;
    if (void* buffer = self->pool.blocks.buffer) {
        BlockFreeList_Reset(&self->pool.blocks);
        self->pool.parent->Free(buffer);
        self->pool.parent = nullptr;
    }
    u32 capacity = (u32)(other_size / sizeof(Node));
    if (capacity) {
        self->pool.parent = source;
        u64 size = (u64)capacity * sizeof(Node);
        void* buffer = source->Allocate(size, 8, flags);
        BlockFreeList_Init(&self->pool.blocks, buffer, size, sizeof(Node));
    }
    // The nodes come from the pool from now on.
    self->allocator = reinterpret_cast<base::IAllocator*>(reinterpret_cast<char*>(self) +
                                                            __builtin_offsetof(UnkValueList_l3f9d0c, pool));
    if (self == other)
        return;
    for (Node* n = self->head; n;) {
        Node* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
    for (const Node* n = other->head; n; n = n->next) {
        void* mem = self->allocator->Allocate(sizeof(Node), 8, self->flags);
        if (!mem)
            continue;
        Node* node = static_cast<Node*>(mem);
        node->value = n->value;
        node->next = nullptr;
        self->PushBack(node);
    }
}
