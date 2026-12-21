// CLightManager's unit (2556): loads the file a device path names, parsing it into the manager's entries, and
// returns a handle to the entry the path then names, counting one more user. Names and layouts are placeholders.
#include "base/UnkFileReader.h"
#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2528.h"
#include "game/UnkTU56.h"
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

char* fn_7100d9ec74(char* p0);

struct UnkHashedStr_le0adac {
    u8 pad_0x0[0x30];
    u32 hash_lo;
    u32 hash_hi;
};

struct UnkLightRes_le0adac {
    u8 pad_0x0[0x54];
    u32 users;  // 0x54
    u8 pad_0x58[0x38];
};

struct UnkLightNode_le0adac {
    CFilePathStrId key;
    UnkLightRes_le0adac res;       // 0x8
    UnkLightNode_le0adac* prev;    // 0x98
    UnkLightNode_le0adac* next;    // 0xa0
    UnkLightNode_le0adac* chain;   // 0xa8
};

struct UnkLightMap_le0adac {
    void* allocator;
    u8 pad_0x8[0x4];
    u32 size;                        // 0xc
    UnkLightNode_le0adac** buckets;  // 0x10
    u32 count;                       // 0x18
    u32 bucket_count;                // 0x1c

    u32 Bucket(StringPoolEntry* key) const {
        const UnkHashedStr_le0adac* h = reinterpret_cast<const UnkHashedStr_le0adac*>(key);
        return (h->hash_lo ^ h->hash_hi) % bucket_count;
    }
    UnkLightNode_le0adac* Find(const CFilePathStrId& key) const {
        if (!count)
            return nullptr;
        u32 b = Bucket(key.data);
        UnkLightNode_le0adac** slot = buckets + b;
        if (!slot)
            return nullptr;
        for (UnkLightNode_le0adac* n = *slot; n; n = n->chain)
            if (n->key == key)
                return n;
        return nullptr;
    }
};

struct UnkLightManager_le0adac {
    u8 pad_0x0[0x148];
    UnkLightMap_le0adac entries;  // 0x148
};

struct UnkLightPath_le0adac {
    CStrId device;        // 0x0
    CFilePathStrId path;  // 0x8
};

struct UnkLightHandle_le0adac {
    UnkLightRes_le0adac* res;

    UnkLightHandle_le0adac() = default;
    UnkLightHandle_le0adac(const UnkLightHandle_le0adac& other);
};

// This unit's parser callbacks.
extern UnkParseCallbacks g_unk_71727c0540 __attribute__((visibility("hidden")));

inline const UnkDevicePath_ovb0109* AsDevicePath(const UnkPathPairTemp_b45a1& pair) {
    return reinterpret_cast<const UnkDevicePath_ovb0109*>(&pair);
}

// Parses the file into the target, starting from its last entry's node.
static inline bool Parse(UnkFileReader* reader, UnkReadTarget* target) {
    UnkParseContext ctx(g_unk_71727c0540, reader, target);
    UnkReadEntry* end = target->entries + target->count;
    return fn_710000f750(&ctx, target->count ? end[-1].field_0x0->field_0x10 : nullptr);
}

UnkLightHandle_le0adac fn_7100e0adac(UnkLightManager_le0adac* self, UnkLightPath_le0adac* path) {
    UnkLightHandle_le0adac handle;
    if (path->device.data == &g_string_pool->empty || path->path.data == &g_file_path_pool->empty) {
        handle.res = nullptr;
        return handle;
    }
    CFilePathStrId key = fn_7100d9b3e0(fn_710008dd5c(AsDevicePath(fn_710001ab24(path))));
    UnkLightNode_le0adac* old = self->entries.Find(key);
    u32 oldUsers = old ? old->res.users : 0;

    UnkFileReader reader;
    {
        UnkPathPairTemp_b45a1 s = fn_710001ab24(path);
        fn_710007be8c(&reader.file, 0x16, nullptr);
        reader.field_0x38 = 3;
        reader.field_0x3c = 2;
        bool opened;
        {
            CRntString mode("rb");
            opened = fn_710007c1ac(&reader, reinterpret_cast<UnkStrPair_0x10*>(&s), &mode);
        }
        if (opened)
            fn_710000ccd8(&reader);
    }
    UnkReadTarget target;
    {
        base::reflection::UnkReflValue value;
        value.data = nullptr;
        value.type = nullptr;
        value.kind = 2;
        fn_71000a18d4(&value, &g_unk_7172756e50, g_unk_7172757530, true);
        fn_71000f0568(&target, &value, 0xb);
        fn_71000a1c60(&value);
    }
    UnkLightNode_le0adac* n = nullptr;
    if (reader.file.position < reader.file.size && reader.field_0x38 == 0) {
        if (Parse(&reader, &target))
            n = self->entries.Find(key);
    }
    if (n) {
        s32 d = static_cast<s32>(oldUsers - n->res.users);
        n->res.users += d > 1 ? d : 1;
        fn_7100d9ec74(reinterpret_cast<char*>(&n->res));
        handle.res = nullptr;
        ++n->res.users;
        handle.res = &n->res;
    } else {
        handle.res = nullptr;
    }
    for (u64 i = 0; i < target.count; ++i) {
        UnkReadEntry& e = target.entries[i];
        if (e.ops) {
            e.ops->destroy(e.storage);
            e.ops = nullptr;
        }
    }
    fn_710007c0e4(&reader.file);
    return handle;
}
