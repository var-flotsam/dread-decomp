// CLightManager's unit (2556): looks up the entry a device path names in the manager's map of path-keyed
// entries and returns a handle to its resource, counting one more user; an empty handle when the path is
// empty or not in the map. Names and layouts are placeholders.
#include "base/UnkStrIdPathPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2528.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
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

struct UnkHashedStr_le0b170 {
    u8 pad_0x0[0x30];
    u32 hash_lo;
    u32 hash_hi;
};

struct UnkLightRes_le0b170 {
    u8 pad_0x0[0x54];
    u32 users;  // 0x54
    u8 pad_0x58[0x38];
};

struct UnkLightNode_le0b170 {
    CFilePathStrId key;
    UnkLightRes_le0b170 res;       // 0x8
    UnkLightNode_le0b170* prev;    // 0x98
    UnkLightNode_le0b170* next;    // 0xa0
    UnkLightNode_le0b170* chain;   // 0xa8
};

struct UnkLightMap_le0b170 {
    void* allocator;
    u8 pad_0x8[0x4];
    u32 size;                        // 0xc
    UnkLightNode_le0b170** buckets;  // 0x10
    u32 count;                       // 0x18
    u32 bucket_count;                // 0x1c

    u32 Bucket(StringPoolEntry* key) const {
        const UnkHashedStr_le0b170* h = reinterpret_cast<const UnkHashedStr_le0b170*>(key);
        return (h->hash_lo ^ h->hash_hi) % bucket_count;
    }
    UnkLightNode_le0b170* Find(const CFilePathStrId& key) const {
        if (!count)
            return nullptr;
        u32 b = Bucket(key.data);
        UnkLightNode_le0b170** slot = buckets + b;
        if (!slot)
            return nullptr;
        for (UnkLightNode_le0b170* n = *slot; n; n = n->chain)
            if (n->key == key)
                return n;
        return nullptr;
    }
};

struct UnkLightManager_le0b170 {
    u8 pad_0x0[0x148];
    UnkLightMap_le0b170 entries;  // 0x148
};

// A device path: the device's name and the path on it.
struct UnkLightPath_le0b170 {
    CStrId device;        // 0x0
    CFilePathStrId path;  // 0x8
};

// A counted reference to an entry's resource, returned in memory.
struct UnkLightHandle_le0b170 {
    UnkLightRes_le0b170* res;

    UnkLightHandle_le0b170() = default;
    explicit UnkLightHandle_le0b170(UnkLightRes_le0b170* r) : res(r) {}
    UnkLightHandle_le0b170(const UnkLightHandle_le0b170& other);
};

// The id and path pair read as a device path.
inline const UnkDevicePath_ovb0109* AsDevicePath(const UnkPathPairTemp_b45a1& pair) {
    return reinterpret_cast<const UnkDevicePath_ovb0109*>(&pair);
}

UnkLightHandle_le0b170 fn_7100e0b170(UnkLightManager_le0b170* self, UnkLightPath_le0b170* path) {
    if (path->device.data == &g_string_pool->empty || path->path.data == &g_file_path_pool->empty)
        return UnkLightHandle_le0b170();
    CFilePathStrId key = fn_7100d9b3e0(fn_710008dd5c(AsDevicePath(fn_710001ab24(path))));
    UnkLightNode_le0b170* n = self->entries.Find(key);
    if (!n)
        return UnkLightHandle_le0b170();
    ++n->res.users;
    return UnkLightHandle_le0b170(&n->res);
}
