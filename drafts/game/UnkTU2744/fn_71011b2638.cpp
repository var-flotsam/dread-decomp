// Unit 2744 (gui manager): destructor of a large manager object; tears down its members last to first.
// Names and layouts are placeholders.
#include "base/BlockFreeList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU2754.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPool;

struct UnkAlloc_l1b2638 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void Free(void* p);
};

struct UnkRef_l1b2638 {
    virtual void v0();
    virtual void v1();
    virtual void Destroy();
    int pad;
    int ref_count;
};

extern char g_unk_7101cb5868[];
extern char g_unk_7101cb5888[];
extern char g_unk_7101cb58a8[];
void fn_7100121268(void* p);
void fn_71011bbe4c(void* p);
void fn_7100b80fe8(void* p);
void fn_71011b2cf0(void* p);
void fn_71011b2e44(void* p);
void* memset(void* p, int c, u64 n);

struct UnkNode8_l1b2638 {
    void* pad;
    UnkNode8_l1b2638* next;
};
struct UnkNode30_l1b2638 {
    u8 pad[0x30];
    UnkNode30_l1b2638* next;
};
struct UnkNode48_l1b2638 {
    u8 pad[0x48];
    UnkNode48_l1b2638* next;
};
struct UnkItem48_l1b2638 {
    u8 bytes[0x48];
};

struct UnkOwned_l1b2638 {
    void* data;
    u32 count;
    u32 pad_0xc;
    u8 pad_0x10[0x10];
    UnkAlloc_l1b2638* alloc;
};

static inline void Release(UnkRef_l1b2638* r) {
    if (r && --r->ref_count == 0)
        r->Destroy();
}

static inline void ResetIds(CStrId* ids, u32 count) {
    for (u64 i = 0; i < count; ++i)
        ids[i].Reset();
}

struct UnkGuiManager_l1b2638 {
    void* vtable;                                  // 0x0
    void* owned_0x8;                               // 0x8
    CStrId* ids_0x10;                              // 0x10
    u32 ids_0x10_count;                            // 0x18
    u32 ids_0x10_cap;                              // 0x1c
    u8 pad_0x20[0x10];
    UnkAlloc_l1b2638* alloc_0x30;                  // 0x30
    UnkOwned_l1b2638* owned_0x38;                  // 0x38
    UnkItem48_l1b2638* items_0x40;                 // 0x40
    CStrId* ids_0x48;                              // 0x48
    u32 items_count;                               // 0x50
    u8 pad_0x54[0xc];
    UnkAlloc_l1b2638* alloc_0x60;                  // 0x60
    u8 pad_0x68[0x10];
    void* buf_0x78;                                // 0x78
    u32 buf_0x78_count;                            // 0x80
    u32 buf_0x78_cap;                              // 0x84
    u8 pad_0x88[0x10];
    UnkAlloc_l1b2638* alloc_0x98;                  // 0x98
    void* buf_0xa0;                                // 0xa0
    u32 buf_0xa0_count;                            // 0xa8
    u32 buf_0xa0_cap;                              // 0xac
    u8 pad_0xb0[0x10];
    UnkAlloc_l1b2638* alloc_0xc0;                  // 0xc0
    UnkRef_l1b2638** refs;                         // 0xc8
    u32 refs_count;                                // 0xd0
    u32 refs_cap;                                  // 0xd4
    u8 pad_0xd8[0x10];
    UnkAlloc_l1b2638* alloc_0xe8;                  // 0xe8
    u8 pad_0xf0[8];
    u8 sub_0xf8[0x48];                             // 0xf8
    UnkAlloc_l1b2638* alloc_0x140;                 // 0x140
    u8 pad_0x148[4];
    u32 table_count;                               // 0x14c
    void** buckets;                                // 0x150
    u32 pad_0x158;
    u32 bucket_count;                              // 0x15c
    u8 pad_0x160[0x10];
    UnkAlloc_l1b2638* alloc_0x170;                 // 0x170
    u64 field_0x178;                               // 0x178
    UnkNode48_l1b2638* table_head;                 // 0x180
    void* buf_0x188;                               // 0x188
    u32 buf_0x188_count;                           // 0x190
    u32 buf_0x188_cap;                             // 0x194
    u8 pad_0x198[0x10];
    UnkAlloc_l1b2638* alloc_0x1a8;                 // 0x1a8
    void* owned_0x1b0;                             // 0x1b0
    u8 sub_0x1b8[0x78];                            // 0x1b8
    UnkRef_l1b2638* ref_0x230;                     // 0x230
    UnkRef_l1b2638* ref_0x238;                     // 0x238
    u8 pad_0x240[0x20];
    UnkRef_l1b2638* ref_0x260;                     // 0x260
    UnkRef_l1b2638* ref_0x268;                     // 0x268
    u8 pad_0x270[8];
    u8 str_0x278[0x30];                            // 0x278
    u8 str_0x2a8[0x30];                            // 0x2a8
    u8 sub_0x2d8[0x9d0];                           // 0x2d8
    u8 sub_0xca8[0xc0];                            // 0xca8
    void* vtable_0xd68;                            // 0xd68
    u32 nodes_count;                               // 0xd70
    u32 pad_0xd74;
    UnkNode30_l1b2638* nodes_head;                 // 0xd78
    u64 field_0xd80;                               // 0xd80
    UnkAlloc_l1b2638* alloc_0xd88;                 // 0xd88
    u8 pad_0xd90[0x20];
    UnkRef_l1b2638* ref_0xdb0;                     // 0xdb0
    void* vtable_0xdb8;                            // 0xdb8
    u32 list_count;                                // 0xdc0
    u32 pad_0xdc4;
    UnkNode8_l1b2638* list_head;                   // 0xdc8
    u64 list_tail;                                 // 0xdd0
    u8 pad_0xdd8[8];
    UnkAlloc_l1b2638* list_alloc;                  // 0xde0
    u8 pad_0xde8[8];
    void* vtable_0xdf0;                            // 0xdf0
    UnkAlloc_l1b2638* alloc_0xdf8;                 // 0xdf8
    BlockFreeList free_list;                    // 0xe00
    u8 pad_0xe28[4];
    u8 flag_0xe2c;                                 // 0xe2c
};
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, ref_0xdb0) == 0xdb0, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, free_list) == 0xe00, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2638, str_0x2a8) == 0x2a8, "layout");

static inline void FreeList(UnkGuiManager_l1b2638* self) {
    for (UnkNode8_l1b2638* n = self->list_head; n;) {
        UnkNode8_l1b2638* next = n->next;
        self->list_alloc->Free(n);
        n = next;
    }
    self->list_count = 0;
    self->list_head = nullptr;
    self->list_tail = 0;
}

void fn_71011b2638(UnkGuiManager_l1b2638* self) {
    self->vtable = g_unk_7101cb5868 + 0x10;
    self->vtable_0xdb8 = g_unk_7101cb5888 + 0x10;
    self->flag_0xe2c = 1;
    FreeList(self);
    self->list_alloc = nullptr;
    self->vtable_0xdf0 = g_block_pool_vtable + 0x10;
    void* buffer = self->free_list.buffer;
    if (buffer) {
        BlockFreeList_Reset(&self->free_list);
        self->alloc_0xdf8->Free(buffer);
        self->alloc_0xdf8 = nullptr;
        self->vtable_0xdb8 = g_unk_7101cb58a8 + 0x10;
        FreeList(self);
    } else {
        self->vtable_0xdb8 = g_unk_7101cb58a8 + 0x10;
        self->list_count = 0;
        self->list_head = nullptr;
        self->list_tail = 0;
    }
    Release(self->ref_0xdb0);

    self->vtable_0xd68 = g_unk_7101a1a070 + 2;
    for (UnkNode30_l1b2638* n = self->nodes_head; n;) {
        UnkNode30_l1b2638* next = n->next;
        CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(n));
        self->alloc_0xd88->Free(n);
        n = next;
    }
    self->nodes_count = 0;
    self->nodes_head = nullptr;
    self->field_0xd80 = 0;
    fn_710002f67c(self->sub_0xca8);
    fn_710119ad3c(self->sub_0x2d8);
    CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(self->str_0x2a8));
    CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(self->str_0x278));
    Release(self->ref_0x268);
    Release(self->ref_0x260);
    Release(self->ref_0x238);
    Release(self->ref_0x230);
    fn_71011b2cf0(self->sub_0x1b8);
    void* owned = self->owned_0x1b0;
    self->owned_0x1b0 = nullptr;
    if (owned) {
        fn_7100121268(owned);
        ::operator delete(owned);
    }
    if (self->buf_0x188) {
        self->buf_0x188_count = 0;
        self->alloc_0x1a8->Free(self->buf_0x188);
        self->buf_0x188_cap = 0;
    }
    if (self->table_count) {
        for (UnkNode48_l1b2638* n = self->table_head; n;) {
            UnkNode48_l1b2638* next = n->next;
            fn_71011bbe4c(n);
            self->alloc_0x140->Free(n);
            n = next;
        }
        memset(self->buckets, 0, u64(self->bucket_count) << 3);
        self->table_count = 0;
        self->field_0x178 = 0;
        self->table_head = nullptr;
    }
    if (self->buckets) {
        self->pad_0x158 = 0;
        self->alloc_0x170->Free(self->buckets);
        self->bucket_count = 0;
    }
    fn_71011b2e44(self->sub_0xf8);
    if (self->refs) {
        if (self->refs_count) {
            for (u64 i = 0; i < self->refs_count; ++i)
                Release(self->refs[i]);
        }
        self->refs_count = 0;
        self->alloc_0xe8->Free(self->refs);
        self->refs_cap = 0;
    }
    if (self->buf_0xa0) {
        self->buf_0xa0_count = 0;
        self->alloc_0xc0->Free(self->buf_0xa0);
        self->buf_0xa0_cap = 0;
    }
    if (self->buf_0x78) {
        self->buf_0x78_count = 0;
        self->alloc_0x98->Free(self->buf_0x78);
        self->buf_0x78_cap = 0;
    }
    if (self->ids_0x48 && self->items_count)
        ResetIds(self->ids_0x48, self->items_count);
    if (self->items_0x40 && self->items_count) {
        fn_71011f5eb4(reinterpret_cast<UnkGuiRenderLayer*>(&self->items_0x40[0]));
        for (u64 i = 1; i < self->items_count; ++i)
            fn_71011f5eb4(reinterpret_cast<UnkGuiRenderLayer*>(&self->items_0x40[i]));
    }
    self->items_count = 0;
    if (self->ids_0x48)
        self->alloc_0x60->Free(self->ids_0x48);
    if (self->items_0x40)
        self->alloc_0x60->Free(self->items_0x40);
    UnkOwned_l1b2638* owned38 = self->owned_0x38;
    self->owned_0x38 = nullptr;
    if (owned38) {
        if (owned38->data) {
            owned38->count = 0;
            owned38->alloc->Free(owned38->data);
        }
        ::operator delete(owned38);
    }
    if (self->ids_0x10) {
        if (self->ids_0x10_count)
            ResetIds(self->ids_0x10, self->ids_0x10_count);
        self->ids_0x10_count = 0;
        self->alloc_0x30->Free(self->ids_0x10);
        self->ids_0x10_cap = 0;
    }
    void* owned8 = self->owned_0x8;
    self->owned_0x8 = nullptr;
    if (owned8) {
        fn_7100b80fe8(owned8);
        ::operator delete(owned8);
    }
}
