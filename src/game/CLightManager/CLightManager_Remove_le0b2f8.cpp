// CLightManager's unit (2556): removes the entry an object's file path names from the manager's map of
// path-keyed entries, when the entry is not in use: it is released (fn_7100019fc0), unlinked from its bucket
// chain and from the list of all entries, destroyed and freed. Names and layouts are placeholders.
#include "base/UnkCache.h"
#include "base/UnkStrIdPathPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CLightManager.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2528.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::StringPoolEntry;

struct UnkDevicePath_ovb0109;

// A file-path id, either copied or built from a string out of line (fn_710001a270).
struct UnkPathId_ovb0109 {
    union {
        CFilePathStrId id;
    };

    UnkPathId_ovb0109(const CFilePathStrId& other) : id(other) {}
    explicit UnkPathId_ovb0109(const CRntString& str) { fn_710001a270(&id, str, true); }
    ~UnkPathId_ovb0109() { id.~CFilePathStrId(); }
};

struct UnkHashedStr_le0b2f8 {
    u8 pad_0x0[0x30];
    u32 hash_lo;
    u32 hash_hi;
};

struct UnkLightRes_le0b2f8 {
    u8 pad_0x0[0x54];
    u32 users;  // 0x54
    u8 pad_0x58[0x38];
};

struct UnkLightNode_le0b2f8 {
    CFilePathStrId key;
    UnkLightRes_le0b2f8 res;       // 0x8
    UnkLightNode_le0b2f8* prev;    // 0x98
    UnkLightNode_le0b2f8* next;    // 0xa0
    UnkLightNode_le0b2f8* chain;   // 0xa8
};

struct UnkLightMap_le0b2f8 {
    base::IAllocator* allocator;
    u8 pad_0x8[0x4];
    u32 size;                        // 0xc
    UnkLightNode_le0b2f8** buckets;  // 0x10
    u32 count;                       // 0x18
    u32 bucket_count;                // 0x1c
    u8 pad_0x20[0x18];
    UnkLightNode_le0b2f8* tail;  // 0x38
    UnkLightNode_le0b2f8* head;  // 0x40

    u32 Bucket(StringPoolEntry* key) const {
        const UnkHashedStr_le0b2f8* h = reinterpret_cast<const UnkHashedStr_le0b2f8*>(key);
        return (h->hash_lo ^ h->hash_hi) % bucket_count;
    }
    bool Contains(StringPoolEntry* key) const {
        if (!count)
            return false;
        u32 b = Bucket(key);
        UnkLightNode_le0b2f8** slot = buckets + b;
        if (!slot)
            return false;
        for (UnkLightNode_le0b2f8* n = *slot; n; n = n->chain)
            if (n->key.data == key)
                return true;
        return false;
    }
    UnkLightNode_le0b2f8* At(StringPoolEntry* key) const {
        u32 b = Bucket(key);
        UnkLightNode_le0b2f8* n = buckets[b];
        while (n->key.data != key)
            n = n->chain;
        return n;
    }
    void Erase(StringPoolEntry* key) {
        u32 b = Bucket(key);
        UnkLightNode_le0b2f8** link = buckets + b;
        UnkLightNode_le0b2f8* n = *link;
        if (!n)
            return;
        if (n->key.data != key) {
            UnkLightNode_le0b2f8* before;
            do {
                before = n;
                n = n->chain;
                if (!n)
                    return;
            } while (n->key.data != key);
            link = &before->chain;
        }
        *link = n->chain;
        if (head == n)
            head = n->prev;
        if (tail == n)
            tail = n->next;
        if (n->next)
            n->next->prev = n->prev;
        if (n->prev)
            n->prev->next = n->next;
        fn_7100e0da38(n);
        allocator->Free(n);
        --size;
    }
};

struct UnkLightManager_le0b2f8 {
    u8 pad_0x0[0x148];
    UnkLightMap_le0b2f8 entries;  // 0x148
};

struct UnkLightSource_le0b2f8 {
    u8 pad_0x0[0x8];
    CFilePathStrId path;  // 0x8
};

static_assert(__builtin_offsetof(UnkLightManager_le0b2f8, entries.head) == 0x188, "");

// The id and path pair read as a device path.
inline const UnkDevicePath_ovb0109* AsDevicePath(const UnkPathPairTemp_b45a1& pair) {
    return reinterpret_cast<const UnkDevicePath_ovb0109*>(&pair);
}

void fn_7100e0b2f8(UnkLightManager_le0b2f8* self, UnkLightSource_le0b2f8* source) {
    if (!source)
        return;
    CFilePathStrId key = fn_7100d9b3e0(fn_710008dd5c(AsDevicePath(fn_710001ab24(&source->path))));
    if (!self->entries.Contains(key.data))
        return;
    UnkLightNode_le0b2f8* n = self->entries.At(key.data);
    if (n->res.users == 0) {
        fn_7100019fc0(&n->res, false);
        self->entries.Erase(key.data);
    }
}
