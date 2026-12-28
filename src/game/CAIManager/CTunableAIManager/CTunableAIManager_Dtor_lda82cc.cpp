// CAIManager::CTunableAIManager's unit (tools/tu_map.py unit 2540): the destructor of a large tunable-AI
// record: its member objects in reverse order, two counted references, six fixed arrays and a node list over a
// block pool.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/RefCounted.h"
#include "game/UnkTU604.h"
#include "types.h"

struct UnkList_7100f12b18;
struct UnkRecord2594_b49a6;
struct UnkItemList20_b0025;
struct UnkItemList18_b0025;
struct UnkPointMap_b0025;
struct UnkNodeSet_b44a2;
struct UnkNodeSet_b43a1;
struct UnkNodeSet695_b43a1;
struct UnkObject_71006de7c4;
struct UnkObject_71006bcfb0;

bool fn_7100f12b18(UnkList_7100f12b18* self);
void fn_7100f11dc0(UnkRecord2594_b49a6* self);
void fn_7100da8534(UnkItemList20_b0025* self);
void fn_7100da8680(UnkItemList18_b0025* self);
void fn_7100da8814(char* self);
void fn_7100daa178(UnkPointMap_b0025* self);
char* fn_71003dbf58(char* p0);
char* fn_71006a1d34(char* p0);
void fn_71005ccea4(UnkNodeSet_b44a2* self);
void fn_710057a034(UnkNodeSet_b43a1* self);
void fn_71006bcfb0(UnkObject_71006bcfb0* self);
void fn_71006de7c4(UnkObject_71006de7c4* self);
void fn_71003f8b80(char* self);
void fn_71005ac704(UnkNodeSet_b43a1* self);
void fn_7100475244(UnkNodeSet695_b43a1* self);
char* fn_710059c75c(char* p0);
void fn_7100639d84(char* self);

struct UnkTunableNode_lda82cc {
    void* value;
    UnkTunableNode_lda82cc* next;
};

struct UnkTunableList_lda82cc {
    void** vtable;
    u32 count;                          // +0x18
    UnkTunableNode_lda82cc* head;       // +0x20
    UnkTunableNode_lda82cc* tail;       // +0x28
    base::IAllocator* allocator;        // +0x30
    u32 flags;                          // +0x38
    u8 pad_0x2c[4];
    char* pool_vtable;                  // +0x40
    base::IAllocator* pool_allocator;   // +0x48
    BlockFreeList pool;                 // +0x50
    u8 pad_0x78[4];
    bool clearing;                      // +0x7c

    void FreeNodes() {
        for (UnkTunableNode_lda82cc* n = head; n;) {
            UnkTunableNode_lda82cc* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }
};

// A map with two buffers, freed through its allocator after its entries are cleared.
struct UnkTunableMap_lda82cc {
    void* buckets;                 // +0xbc8
    void* entries;                 // +0xbd0
    u8 pad_0x10[0x10];
    base::IAllocator* allocator;   // +0xbe8
};

struct UnkTunableArray_lda82cc {
    u32 count;
    u32 items[0x100];
};

inline void ReleaseRef_lda82cc(base::RefCounted* ref) {
    if (ref && --ref->ref_count == 0)
        ref->Delete();
}

struct UnkTunableAIManager_lda82cc {
    base::RefCounted* field_0x0;
    u8 pad_0x8[8];
    UnkTunableList_lda82cc list;            // +0x10
    u8 obj_0x80[0x138 - 0x80];
    u8 obj_0x138[0x228 - 0x138];
    u8 obj_0x228[0x2b8 - 0x228];
    u8 obj_0x2b8[0x330 - 0x2b8];
    u8 obj_0x330[0x368 - 0x330];
    u8 obj_0x368[0x3f0 - 0x368];
    u8 obj_0x3f0[0x470 - 0x3f0];
    u8 obj_0x470[0x4f0 - 0x470];
    u8 obj_0x4f0[0x568 - 0x4f0];
    u8 obj_0x568[0x5e0 - 0x568];
    u8 obj_0x5e0[0x928 - 0x5e0];
    u8 obj_0x928[0xb88 - 0x928];
    u8 obj_0xb88[0xbc8 - 0xb88];
    UnkTunableMap_lda82cc map;              // +0xbc8
    base::RefCounted* field_0xbf0;
    UnkTunableArray_lda82cc arrays[6];      // +0xbf8
    base::RefCounted* field_0x2410;
    u8 pad_0x2418[0x10];
    u8 obj_0x2428[0x2528 - 0x2428];
    u8 obj_0x2528[0x25a0 - 0x2528];
    u8 obj_0x25a0[8];
};
static_assert(__builtin_offsetof(UnkTunableAIManager_lda82cc, map) == 0xbc8, "layout");
static_assert(__builtin_offsetof(UnkTunableAIManager_lda82cc, field_0x2410) == 0x2410, "layout");
static_assert(__builtin_offsetof(UnkTunableAIManager_lda82cc, obj_0x25a0) == 0x25a0, "layout");

void fn_7100da82cc(UnkTunableAIManager_lda82cc* self) {
    fn_7100f12b18(reinterpret_cast<UnkList_7100f12b18*>(self->obj_0xb88));
    fn_7100da8534(reinterpret_cast<UnkItemList20_b0025*>(self->obj_0x25a0));
    fn_7100da8680(reinterpret_cast<UnkItemList18_b0025*>(self->obj_0x2528));
    fn_7100da8814(reinterpret_cast<char*>(self->obj_0x2428));
    ReleaseRef_lda82cc(self->field_0x2410);
    for (int i = 5; i >= 0; i--)
        self->arrays[i].count = 0;
    ReleaseRef_lda82cc(self->field_0xbf0);

    UnkTunableMap_lda82cc& map = self->map;
    fn_7100daa178(reinterpret_cast<UnkPointMap_b0025*>(&map));
    if (map.entries)
        map.allocator->Free(map.entries);
    if (map.buckets)
        map.allocator->Free(map.buckets);

    fn_7100f11dc0(reinterpret_cast<UnkRecord2594_b49a6*>(self->obj_0xb88));
    fn_71003dbf58(reinterpret_cast<char*>(self->obj_0x928));
    fn_71006a1d34(reinterpret_cast<char*>(self->obj_0x5e0));
    fn_71005ccea4(reinterpret_cast<UnkNodeSet_b44a2*>(self->obj_0x568));
    fn_710057a034(reinterpret_cast<UnkNodeSet_b43a1*>(self->obj_0x4f0));
    fn_71006bcfb0(reinterpret_cast<UnkObject_71006bcfb0*>(self->obj_0x470));
    fn_71006bcfb0(reinterpret_cast<UnkObject_71006bcfb0*>(self->obj_0x3f0));
    fn_71006de7c4(reinterpret_cast<UnkObject_71006de7c4*>(self->obj_0x368));
    fn_71003f8b80(reinterpret_cast<char*>(self->obj_0x330));
    fn_71005ac704(reinterpret_cast<UnkNodeSet_b43a1*>(self->obj_0x2b8));
    fn_7100475244(reinterpret_cast<UnkNodeSet695_b43a1*>(self->obj_0x228));
    fn_710059c75c(reinterpret_cast<char*>(self->obj_0x138));
    fn_7100639d84(reinterpret_cast<char*>(self->obj_0x80));

    UnkTunableList_lda82cc& list = self->list;
    list.vtable = g_unk_7101a32660 + 2;
    list.clearing = true;
    list.FreeNodes();
    list.count = 0;
    list.head = nullptr;
    list.tail = nullptr;
    list.allocator = nullptr;
    list.pool_vtable = g_block_pool_vtable + 0x10;
    if (void* buffer = list.pool.buffer) {
        BlockFreeList_Reset(&list.pool);
        list.pool_allocator->Free(buffer);
        list.pool_allocator = nullptr;
    }
    list.vtable = g_unk_7101a32680 + 2;
    list.FreeNodes();
    list.count = 0;
    list.head = nullptr;
    list.tail = nullptr;

    ReleaseRef_lda82cc(self->field_0x0);
}
