// CCollisionComponent unit: creates a 0x330-byte record, appends it to the component's list and
// stores an owner plus a shared string id in it. Names and layouts are placeholders.
#include "base/UnkPooledStrId.h"
#include "base/global/CStrId.h"

char* fn_7100d45754(char* p0);

struct UnkAllocator {
    struct VTable {
        u8 pad_0x0[0x40];
        void* (*alloc)(UnkAllocator*, u64 size, u64 align, u32 tag);
    };
    VTable* vtable;
};

struct UnkRecord {
    struct VTable {
        u8 pad_0x0[0x18];
        void (*init)(UnkRecord*);
    };
    VTable* vtable;
    u8 pad_0x8[8];
    void* owner;
    u64 field_0x18;
    base::UnkPooledStrId<g_string_pool> name;
};

struct UnkRecordNode {
    UnkRecord* record;
    UnkRecordNode* next;
};

struct UnkCollisionOwner {
    u8 pad_0x0[0x40];
    u32 count;
    u8 pad_0x44[4];
    UnkRecordNode* head;
    UnkRecordNode* tail;
    UnkAllocator* allocator;
    u32 tag;
    u8 pad_0x64[4];
    u32 alloc_flags;
};

UnkRecord* fn_71008625a0(UnkCollisionOwner* self, void* owner, base::UnkPooledStrId<g_string_pool>* name) {
    UnkRecord* rec = (UnkRecord*)AllocateObject(0x330, self->alloc_flags);
    fn_7100d45754((char*)rec);
    if (rec) {
        rec->vtable->init(rec);
        UnkRecordNode* node = (UnkRecordNode*)self->allocator->vtable->alloc(self->allocator, 0x10, 8, self->tag);
        if (node) {
            node->record = rec;
            node->next = nullptr;
            if (self->count == 0) {
                self->head = node;
                self->tail = node;
                self->count = 1;
            } else {
                self->tail->next = node;
                node->next = nullptr;
                self->tail = node;
                self->count = self->count + 1;
            }
        }
    }
    rec->owner = owner;
    rec->name = *name;
    rec->field_0x18 = name->data->Key();
    return rec;
}
