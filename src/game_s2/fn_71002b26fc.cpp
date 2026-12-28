// Inserts a node for a newly created key (the id and kind, base/UnkIdKindKey.h) at the head of its
// bucket in a chained hash table: the node (hash, key, next) comes from the allocator at 0x50, the
// lowest used bucket (0x40) and the first node (0x48) follow, and the node count at 0x5c goes up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "game/UnkTU361.h"
#include "types.h"

struct UnkNode_2b26fc {
    u32 hash;
    UnkIdKindKey key;
    UnkNode_2b26fc* next;
};

struct UnkNodeAllocator_2b26fc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u64 align, u32 flags);
};

struct UnkHashTable {
    u8 unk_0x0[0x18];
    u8 buckets[8];
    u32 bucket_count;
    u32 modulus;
    u8 unk_0x28[0x18];
    u32 lowest;
    u8 unk_0x44[4];
    UnkNode_2b26fc* first;
    UnkNodeAllocator_2b26fc* allocator;
    u32 alloc_flags;
    u32 count;
    u32 field_0x60_count;
    u32 inserts;
};

UnkNode_2b26fc** fn_71002b288c(void* buckets, u32 index);

void fn_71002b26fc(UnkHashTable* self, u16 id, u8 kind) {
    UnkIdKindKey key(id, kind);
    u32 hash = PackIdAndKindIntoHashKey(key.id, key.kind);
    self->field_0x60_count++;
    UnkNode_2b26fc* node = static_cast<UnkNode_2b26fc*>(self->allocator->vf_0x40(0x10, 8, self->alloc_flags));
    if (node) {
        node->hash = hash;
        node->key = key;
        node->next = nullptr;
    }
    u32 index = self->bucket_count ? hash % self->modulus : 0xffffffffu;
    u32 lowest = self->lowest;
    self->lowest = index < lowest ? index : lowest;
    if (index <= lowest)
        self->first = node;
    UnkNode_2b26fc** head = fn_71002b288c(self->buckets, index);
    node->next = *head;
    *head = node;
    self->count++;
}
