// sound::CMusicManager::CTunableMusicManager's unit: the music manager's entry for a name in its map at
// +0x208, created (default-built, then named) when the map has none. Names and layouts are placeholders.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2640.h"
#include "types.h"

using base::global::CStrId;

void fn_7100f89e44(void*);
void fn_7100fee558(void*, void*);

// The 0x50-byte value kept under a name; built, moved and destroyed out of line.
struct UnkMusicValue_lfdcd48 {
    base::global::StringPoolEntry* name;  // 0x0, a string id
    u8 pad_0x8[0x48];

    UnkMusicValue_lfdcd48() { fn_7100f89e44(this); }
    UnkMusicValue_lfdcd48(UnkMusicValue_lfdcd48&& other) { fn_7100fee558(this, &other); }
    ~UnkMusicValue_lfdcd48() { fn_7100fee034(this); }

    void SetName(const CStrId& id) {
        reinterpret_cast<CStrId&>(name) = id;
    }
};
static_assert(sizeof(UnkMusicValue_lfdcd48) == 0x50);

struct UnkMusicNode_lfdcd48 {
    CStrId key;
    UnkMusicValue_lfdcd48 value;    // 0x8
    UnkMusicNode_lfdcd48* next;     // 0x58
    UnkMusicNode_lfdcd48* prev;     // 0x60
    UnkMusicNode_lfdcd48* chain;    // 0x68

    UnkMusicNode_lfdcd48(const CStrId& k, UnkMusicValue_lfdcd48&& v)
        : key(k), value(static_cast<UnkMusicValue_lfdcd48&&>(v)), next(nullptr), prev(nullptr), chain(nullptr) {}

    UnkMusicNode_lfdcd48*& Next() { return next; }
    UnkMusicNode_lfdcd48*& Prev() { return prev; }
};
static_assert(sizeof(UnkMusicNode_lfdcd48) == 0x70);

// A hash map by name whose nodes are also kept in a list.
struct UnkMusicMap_lfdcd48 {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;  // 0xc
    UnkMusicNode_lfdcd48** buckets;
    u32 bucket_count;
    u32 divisor;
    u8 pad_0x20[0x18];
    UnkMusicNode_lfdcd48* tail;  // 0x38
    UnkMusicNode_lfdcd48* head;  // 0x40

    UnkMusicNode_lfdcd48* Find(const CStrId& key) {
        UnkMusicNode_lfdcd48** bucket = nullptr;
        if (bucket_count != 0) {
            u32 i = key.Hash() % divisor;
            bucket = buckets + i;
        }
        if (!bucket)
            return nullptr;
        for (UnkMusicNode_lfdcd48* n = *bucket; n; n = n->chain)
            if (n->key.data == key.data)
                return n;
        return nullptr;
    }
    UnkMusicNode_lfdcd48* Insert(const CStrId& key, UnkMusicValue_lfdcd48&& value) {
        UnkMusicNode_lfdcd48** bucket = nullptr;
        if (bucket_count != 0) {
            u32 i = key.Hash() % divisor;
            bucket = buckets + i;
        }
        UnkMusicNode_lfdcd48* old = *bucket;
        auto* node = static_cast<UnkMusicNode_lfdcd48*>(allocator->Allocate(sizeof(UnkMusicNode_lfdcd48), 8, flags));
        new (node) UnkMusicNode_lfdcd48(key, static_cast<UnkMusicValue_lfdcd48&&>(value));
        node->chain = old;
        *bucket = node;
        if (!head)
            head = node;
        else if (tail) {
            node->Prev() = tail;
            tail->Next() = node;
        }
        tail = node;
        ++count;
        return node;
    }
};

struct UnkMusicManager_lfdcd48 {
    u8 pad_0x0[0x208];
    UnkMusicMap_lfdcd48 values;  // 0x208
};

UnkMusicValue_lfdcd48* fn_7100fdcd48(UnkMusicManager_lfdcd48* self, const CStrId& name) {
    if (self->values.Find(name))
        return &self->values.Find(name)->value;
    UnkMusicValue_lfdcd48* value = &self->values.Insert(name, UnkMusicValue_lfdcd48())->value;
    value->SetName(name);
    return value;
}
