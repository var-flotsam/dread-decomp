// CLightManager's unit (2556): returns a handle to the entry a device path names, counting one more user; when
// the manager has no such entry it reads the path's file into the entries and then requests the entry's
// resource.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCache.h"
#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CLightManager.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2528.h"
#include "game/UnkTU56.h"
#include "base/UnkStrPair.h"
#include "base/UnkFileReader.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkDevicePath_ovb0109;

struct UnkLightRes_le0a9dc {
    u8 pad_0x0[0x54];
    u32 users;  // 0x54
    u8 pad_0x58[0x48];
};
static_assert(sizeof(UnkLightRes_le0a9dc) == 0xa0, "value");

struct UnkLightNode_le0a9dc {
    StringPoolEntry* key;
    UnkLightRes_le0a9dc value;    // 0x8
    UnkLightNode_le0a9dc* chain;  // 0xa8
};

struct UnkLightMap_le0a9dc {
    u8 pad_0x0[0x10];
    UnkLightNode_le0a9dc** buckets;  // 0x10
    u32 count;                       // 0x18
    u32 capacity;                    // 0x1c: the hash modulus

    UnkLightNode_le0a9dc* Find(StringPoolEntry* const& key) const {
        if (!count)
            return nullptr;
        u32 i = key->Hash() % capacity;
        UnkLightNode_le0a9dc** slot = buckets + i;
        if (!slot)
            return nullptr;
        UnkLightNode_le0a9dc* n = *slot;
        while (n && n->key != key)
            n = n->chain;
        return n;
    }
};

struct UnkLightManager_le0a9dc {
    u8 pad_0x0[0x148];
    UnkLightMap_le0a9dc entries;  // 0x148
};

struct UnkLightPath_le0a9dc {
    CStrId device;        // 0x0
    CFilePathStrId path;  // 0x8
};

// A counted reference to an entry's value.
struct UnkLightHandle_le0a9dc {
    UnkLightRes_le0a9dc* res;

    explicit UnkLightHandle_le0a9dc(UnkLightRes_le0a9dc* value) : res(nullptr) {
        if (value) {
            ++value->users;
            res = value;
        }
    }
    UnkLightHandle_le0a9dc(const UnkLightHandle_le0a9dc& other);
};

// The file and the read target, each released when it goes out of scope.
struct UnkFileScope_le0a9dc : UnkFileReader {
    ~UnkFileScope_le0a9dc() { fn_710007c0e4(&file); }
};

struct UnkTargetScope_le0a9dc : UnkReadTarget {
    ~UnkTargetScope_le0a9dc() {
        for (u64 i = 0; i < count; ++i) {
            UnkReadEntry& e = entries[i];
            if (e.ops) {
                e.ops->destroy(e.storage);
                e.ops = nullptr;
            }
        }
    }
};

// This unit's parser callbacks.

static inline s32 ParseResult(UnkFileReader* reader, UnkReadTarget* target) {
    UnkParseContext ctx(g_unk_71727c0540, reader, target);
    UnkReadEntry* end = target->entries + target->count;
    return fn_710000f750(&ctx, target->count ? end[-1].field_0x0->field_0x10 : nullptr);
}

// CLEANUP(steering): union: UnkPathId_ovb0109 holds its id in one, so the id is built and released as here.
UnkLightHandle_le0a9dc fn_7100e0a9dc(UnkLightManager_le0a9dc* self, const UnkLightPath_le0a9dc& path) {
    if (path.device.data == &g_string_pool->empty || path.path.data == &g_file_path_pool->empty)
        return UnkLightHandle_le0a9dc(nullptr);
    CFilePathStrId key = fn_7100d9b3e0(fn_710008dd5c(reinterpret_cast<const UnkDevicePath_ovb0109*>(
        &static_cast<const UnkPathPairTemp_b45a1&>(fn_710001ab24(const_cast<UnkLightPath_le0a9dc*>(&path))))));
    if (self->entries.Find(key.data))
        return UnkLightHandle_le0a9dc(&self->entries.Find(key.data)->value);

    UnkFileScope_le0a9dc reader;
    {
        UnkPathPairTemp_b45a1 pair = fn_710001ab24(const_cast<UnkLightPath_le0a9dc*>(&path));
        fn_710007be8c(&reader.file, 0x16, nullptr);
        reader.field_0x38 = 3;
        reader.field_0x3c = 2;
        bool opened;
        {
            CRntString mode("rb");
            opened = fn_710007c1ac(&reader, reinterpret_cast<const UnkStrPair_0x10*>(&pair), &mode);
        }
        if (opened)
            fn_710000ccd8(&reader);
    }
    UnkTargetScope_le0a9dc target;
    {
        base::reflection::UnkReflValue value;
        value.data = nullptr;
        value.type = nullptr;
        value.alloc_flags = 2;
        fn_71000a18d4(&value, &g_unk_7172756e50, g_unk_7172757530, true);
        fn_71000f0568(&target, &value, 0xb);
        fn_71000a1c60(&value);
    }
    if (reader.file.position < reader.file.size && reader.field_0x38 == 0) {
        if (ParseResult(&reader, &target)) {
            if (self->entries.Find(key.data)) {
                UnkLightRes_le0a9dc* found = &self->entries.Find(key.data)->value;
                fn_71000171a0(found, reinterpret_cast<const char*>(&path), nullptr);
                return UnkLightHandle_le0a9dc(found);
            }
        }
    }
    return UnkLightHandle_le0a9dc(nullptr);
}
