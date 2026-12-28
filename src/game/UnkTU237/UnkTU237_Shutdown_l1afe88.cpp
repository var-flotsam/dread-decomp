// Unit 237: shuts an initialised cache down: frees its hash nodes and entry tables, resets its
// three slot maps and rebuilds it empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>
#include "types.h"

struct UnkGfxRecord_b0233d6;
void fn_710015c770(UnkGfxRecord_b0233d6* self);
void fn_710015c690(char* p0);

struct UnkCacheNode {
    void* field_0x0;
    UnkCacheNode* next;
};

struct UnkCacheAllocator {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void FreeNode(UnkCacheNode* node);
};

struct UnkCacheEntry {
    char* field_0x0;
    UnkGfxRecord_b0233d6* field_0x8;
    UnkGfxRecord_b0233d6* field_0x10;
    UnkGfxRecord_b0233d6* field_0x18;
    u8* field_0x20;
    u8* field_0x28;
    u8* field_0x30;
};

struct UnkCache {
    u8 pad_0x0[0xc];
    bool initialised;
    u8 pad_0xd[3];
    void* field_0x10;
    u8 slots0[0x604];
    u8 slots1[0x604];
    u8 slots2[0x604];
    u8 pad_0x1224[4];
    UnkCacheAllocator* allocator;
    u8 pad_0x1230[4];
    u32 nodeCount;
    UnkCacheNode** buckets;
    u8 pad_0x1240[4];
    u32 bucketCount;
    u8 pad_0x1248[0x18];
    UnkCacheNode* field_0x1260;
    UnkCacheNode* head;
    u32 entryCount;
    u32 count0;
    u32 count1;
    u32 count2;
    u8 pad_0x1280[8];
    UnkCacheEntry* entries;
    u8* field_0x1290;
};
static_assert(__builtin_offsetof(UnkCache, allocator) == 0x1228, "");
static_assert(__builtin_offsetof(UnkCache, nodeCount) == 0x1234, "");
static_assert(__builtin_offsetof(UnkCache, head) == 0x1268, "");
static_assert(__builtin_offsetof(UnkCache, field_0x1290) == 0x1290, "");

void fn_71001b05f4(UnkCache* self, void* p, void* q);

void fn_71001afe88(UnkCache* self) {
    if (self->field_0x10 == nullptr || !self->initialised) {
        return;
    }

    if (self->nodeCount != 0) {
        UnkCacheNode* node = self->head;
        while (node != nullptr) {
            UnkCacheNode* next = node->next;
            self->allocator->FreeNode(node);
            node = next;
        }
        memset(self->buckets, 0, (u64)self->bucketCount * sizeof(UnkCacheNode*));
        self->nodeCount = 0;
        self->field_0x1260 = nullptr;
        self->head = nullptr;
    }

    for (u32 i = 0; i < self->entryCount; i++) {
        fn_710015c770(self->entries[i].field_0x8);
        fn_710015c770(self->entries[i].field_0x10);
        fn_710015c770(self->entries[i].field_0x18);
        fn_710015c690(self->entries[i].field_0x0);
        if (self->entries[i].field_0x20 != nullptr) {
            delete[] self->entries[i].field_0x20;
            self->entries[i].field_0x20 = nullptr;
        }
        if (self->entries[i].field_0x28 != nullptr) {
            delete[] self->entries[i].field_0x28;
            self->entries[i].field_0x28 = nullptr;
        }
        if (self->entries[i].field_0x30 != nullptr) {
            delete[] self->entries[i].field_0x30;
            self->entries[i].field_0x30 = nullptr;
        }
    }
    if (self->entries != nullptr) {
        delete[] self->entries;
        self->entries = nullptr;
    }
    if (self->field_0x1290 != nullptr) {
        delete[] self->field_0x1290;
        self->field_0x1290 = nullptr;
    }

    memset(self->slots0, 0xff, sizeof(self->slots0));
    self->count0 = 0;
    memset(self->slots1, 0xff, sizeof(self->slots1));
    self->count1 = 0;
    memset(self->slots2, 0xff, sizeof(self->slots2));
    self->count2 = 0;
    fn_71001b05f4(self, self->field_0x10, nullptr);
    self->initialised = false;
}
