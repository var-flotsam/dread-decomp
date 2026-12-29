// Unit 2622 (no reliable name): the scenario load request's entries (clear, append, reserve) and the directory iterator step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkTU2621.h"
#include "game/UnkTU2622.h"
#include "game/UnkTU57.h"
#include "types.h"
#include "base/UnkVtableList.h"

using base::global::CRntString;

struct UnkRequestListNode_b0246 {
    void* value;
    UnkRequestListNode_b0246* next;
};

struct UnkRequestList_b0246 : base::UnkVtableList<UnkRequestListNode_b0246> {
    ~UnkRequestList_b0246() {
        vtable = reinterpret_cast<void**>(g_unk_7101aa9ac0 + 0x10);
        Clear();
    }
};

// One request (0x208 bytes): the scenario's strings and the blackboards it is given.
struct UnkLoadEntry_b0246 {
    CRntString scenario;  // 0x0
    CRntString name;      // 0x30
    CRntString project;   // 0x60
    CRntString s2;        // 0x90
    CRntString s3;        // 0xc0
    UnkRequestList_b0246 blackboards;  // 0xf0
    CRntString c;         // 0x120
    bool field_0x150;
    u8 pad_0x151[7];
    u8 field_0x158;
    u8 pad_0x159[0x2b];
    u32 field_0x184;
    u8 pad_0x188[0x18];
    u32 field_0x1a0;
    u8 field_0x1a4;
    u8 field_0x1a5;
    u8 field_0x1a6;
    u8 field_0x1a7;
    u32 field_0x1a8;
    u32 field_0x1ac;
    u32 field_0x1b0;
    u32 field_0x1b4;
    u32 field_0x1b8;
    u32 field_0x1bc;
    u8 field_0x1c0;
    u8 field_0x1c1;
    u8 pad_0x1c2[2];
    u32 field_0x1c4;
    u32 field_0x1c8;
    u32 field_0x1cc;
    u32 field_0x1d0;
    u32 field_0x1d4;
    CRntString field_0x1d8;

    inline ~UnkLoadEntry_b0246() {}
};
static_assert(sizeof(UnkLoadEntry_b0246) == 0x208, "UnkLoadEntry_b0246 layout");

struct UnkLoadRequest_b0246 {
    u32 kind;
    bool flag;
    void (*fn)();
    base::global::CRntVector<UnkLoadEntry_b0246> entries;  // 0x10
    bool pending;  // 0x38
};
static_assert(__builtin_offsetof(UnkLoadRequest_b0246, pending) == 0x38, "UnkLoadRequest_b0246 layout");

// The element as raw storage: copied out of line, destroyed in place.
struct alignas(8) UnkEntryRaw_b0246 {
    u8 raw[0x208];

    UnkEntryRaw_b0246(const UnkEntryRaw_b0246& other) {
        fn_7100fc6fc0(reinterpret_cast<UnkEntry_b0235*>(this), reinterpret_cast<const UnkEntry_b0235*>(&other));
    }
    inline ~UnkEntryRaw_b0246() { reinterpret_cast<UnkLoadEntry_b0246*>(this)->~UnkLoadEntry_b0246(); }
};

struct UnkScenarioLoadEntry;
struct UnkString_7100fc4b34;

static inline void InitEntry_b0246(UnkLoadEntry_b0246* e) {
    new (&e->scenario) CRntString(g_empty_text);
    new (&e->name) CRntString(g_empty_text);
    new (&e->project) CRntString(g_empty_text);
    new (&e->s2) CRntString(g_empty_text);
    new (&e->s3) CRntString(g_empty_text);
    e->blackboards.vtable = reinterpret_cast<void**>(g_unk_7101aa9ac0 + 0x10);
    e->blackboards.count = 0;
    e->blackboards.head = nullptr;
    e->blackboards.tail = nullptr;
    e->blackboards.allocator = GetDefaultAllocator();
    e->blackboards.flags = 3;
    new (&e->c) CRntString(g_empty_text);
    u8* raw = reinterpret_cast<u8*>(e);
    e->field_0x150 = true;
    e->field_0x158 = 0;
    e->field_0x184 = 0;
    __builtin_memset(raw + 0x15c, 0, 0x25);
    e->field_0x1a0 = 0;
    e->field_0x1a4 = 0;
    e->field_0x1a5 = 0;
    e->field_0x1a6 = 0;
    e->field_0x1a7 = 1;
    e->field_0x1a8 = 0;
    e->field_0x1ac = 0;
    e->field_0x1b0 = 0;
    e->field_0x1b4 = 0;
    e->field_0x1b8 = 0;
    e->field_0x1bc = 0;
    e->field_0x1c0 = 0;
    e->field_0x1c1 = 0;
    e->field_0x1c4 = 0;
    e->field_0x1c8 = 0;
    e->field_0x1cc = 0;
    e->field_0x1d0 = 0;
    e->field_0x1d4 = 0;
    fn_710007eba0(reinterpret_cast<UnkString_7100fc4b34*>(&e->field_0x1d8), 0);
    __builtin_memset(raw + 0x196, 0, 8);
    __builtin_memset(raw + 0x188, 0, 16);
}

UnkScenarioLoadEntry* fn_7100fc77b0(base::global::CRntVector<UnkScenarioLoadEntry>* entries_) {
    auto* entries = reinterpret_cast<base::global::CRntVector<UnkEntryRaw_b0246>*>(entries_);
    u32 n = entries->count;
    u32 want = n + 1;
    fn_7100fc7d94(entries, want);
    if (entries->count < want) {
        for (u32 i = entries->count; i < want; ++i)
            InitEntry_b0246(reinterpret_cast<UnkLoadEntry_b0246*>(&entries->data[i]));
    }
    entries->count = want;
    UnkEntryRaw_b0246* end = &entries->data[want];
    return reinterpret_cast<UnkScenarioLoadEntry*>(want ? end - 1 : end);
}

void fn_7100fc7d94(base::global::CRntVector<UnkEntryRaw_b0246>* self, u32 capacity) {
    if (self->capacity < capacity) {
        auto* p = static_cast<UnkEntryRaw_b0246*>(self->allocator->Allocate((u64)capacity * sizeof(UnkEntryRaw_b0246), 8, self->flags));
        if (self->data) {
            UnkEntryRaw_b0246* src = self->data;
            UnkEntryRaw_b0246* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                new (dst) UnkEntryRaw_b0246(static_cast<UnkEntryRaw_b0246&&>(*src));
                src->~UnkEntryRaw_b0246();
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = capacity;
    }
}

struct UnkScenarioLoadRequest;

void fn_7100fc73f4(UnkScenarioLoadRequest* request, void (*fn)()) {
    UnkLoadRequest_b0246* self = reinterpret_cast<UnkLoadRequest_b0246*>(request);
    self->kind = 5;
    self->flag = true;
    self->fn = fn;
    for (u64 i = 0; i < self->entries.count; ++i)
        self->entries.data[i].~UnkLoadEntry_b0246();
    self->entries.count = 0;
    self->pending = true;
}

using base::global::CRntString;

struct UnkDirIter_b0235;

struct UnkIterPart_b0246 {
    u8 pad_0x0[0x10];
    CRntString name;  // 0x10
    u8 pad_0x40[4];
    u32 uses;  // 0x44
};

struct UnkIterInner_b0246 {
    u8 pad_0x0[8];
    UnkIterPart_b0246* part;  // 0x8
};

struct UnkIterSub_b0246 {
    u8 pad_0x0[8];
    UnkIterInner_b0246* inner;  // 0x8
    UnkIterSub_b0246* next;     // 0x10
};

struct UnkIterObj_b0246 {
    u8 pad_0x0[0x3c];
    u32 count;  // 0x3c
    u8 pad_0x40[0x30];
    UnkIterSub_b0246* first;  // 0x70
};

struct UnkIterNode_b0246 {
    UnkIterObj_b0246* obj;
    UnkIterNode_b0246* next;
};

struct UnkIterDir_b0246 {
    u8 pad_0x0[0x120];
    CRntString filter;  // 0x120
};

struct UnkIterOwner_b0246 {
    u8 pad_0x0[0x10];
    UnkIterDir_b0246* dir;  // 0x10
};

struct UnkIterState_b0246 {
    UnkIterOwner_b0246* owner;  // 0x0
    u32 index;                  // 0x8
    UnkIterNode_b0246* node;    // 0x10
    UnkIterSub_b0246* sub;      // 0x18
};

bool fn_7100fc7b78(UnkDirIter_b0235* iter) {
    UnkIterState_b0246* it = reinterpret_cast<UnkIterState_b0246*>(iter);
    if (!it->owner)
        return false;
    UnkIterNode_b0246* node = it->node;
    if (!node)
        goto tail;
    if (node->obj->count != 0) {
        for (;;) {
            UnkIterSub_b0246* sub = it->sub->next;
            it->sub = sub;
            if (!sub)
                break;
            const CRntString* filter = &it->owner->dir->filter;
            if (!filter->data || *filter->data == 0)
                goto done;
            UnkIterInner_b0246* inner = sub->inner;
            inner->part->uses++;
            if (CRntString_KeysDiffer(&inner->part->name, &it->owner->dir->filter))
                continue;
            if (it->sub)
                goto done;
            break;
        }
        node = it->node;
    }
    node = node->next;
    it->node = node;
    if (node)
        it->sub = node->obj->first;
done:
    it->index++;
    if (!it->owner)
        return false;
tail:
    // keeps the node read at the end from being folded into the early exit
    asm volatile("" ::: "memory");
    return it->node != nullptr;
}
