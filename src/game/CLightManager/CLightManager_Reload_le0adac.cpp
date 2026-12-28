// CLightManager's unit (2556): reads the file a device path names into the entries again, keeping the entry's
// users counted, and returns a handle to the entry (or an empty one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

char* fn_7100d9ec74(char* p0);

struct UnkLightRes_le0adac {
    u8 pad_0x0[0x54];
    u32 users;  // 0x54
    u8 pad_0x58[0x48];
};
static_assert(sizeof(UnkLightRes_le0adac) == 0xa0, "value");

struct UnkLightNode_le0adac {
    StringPoolEntry* key;
    UnkLightRes_le0adac value;    // 0x8
    UnkLightNode_le0adac* chain;  // 0xa8
};

struct UnkLightMap_le0adac {
    u8 pad_0x0[0x10];
    UnkLightNode_le0adac** buckets;  // 0x10
    u32 count;                       // 0x18
    u32 capacity;                    // 0x1c: the hash modulus

    UnkLightNode_le0adac* Find(StringPoolEntry* const& key) const {
        if (!count)
            return nullptr;
        u32 i = key->Hash() % capacity;
        UnkLightNode_le0adac** slot = buckets + i;
        if (!slot)
            return nullptr;
        UnkLightNode_le0adac* n = *slot;
        while (n && n->key != key)
            n = n->chain;
        return n;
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

// A counted reference to an entry's value.
struct UnkLightHandle_le0adac {
    UnkLightRes_le0adac* res;

    explicit UnkLightHandle_le0adac(UnkLightRes_le0adac* value) : res(nullptr) {
        if (value) {
            ++value->users;
            res = value;
        }
    }
    UnkLightHandle_le0adac(const UnkLightHandle_le0adac& other);
};

// The file and the read target, each released when it goes out of scope.
struct UnkFileScope_le0adac : UnkFileReader {
    ~UnkFileScope_le0adac() { fn_710007c0e4(&file); }
};

struct UnkTargetScope_le0adac : UnkReadTarget {
    ~UnkTargetScope_le0adac() {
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
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkLightHandle_le0adac fn_7100e0adac(UnkLightManager_le0adac* self, const UnkLightPath_le0adac& path) {
    if (path.device.data == &g_string_pool->empty || path.path.data == &g_file_path_pool->empty)
        return UnkLightHandle_le0adac(nullptr);
    CFilePathStrId key = fn_7100d9b3e0(fn_710008dd5c(reinterpret_cast<const UnkDevicePath_ovb0109*>(
        &static_cast<const UnkPathPairTemp_b45a1&>(fn_710001ab24(const_cast<UnkLightPath_le0adac*>(&path))))));
    u32 users = self->entries.Find(key.data) ? self->entries.Find(key.data)->value.users : 0;

    UnkFileScope_le0adac reader;
    {
        UnkPathPairTemp_b45a1 pair = fn_710001ab24(const_cast<UnkLightPath_le0adac*>(&path));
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
    UnkTargetScope_le0adac target;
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
                UnkLightRes_le0adac* found = &self->entries.Find(key.data)->value;
                s32 kept = static_cast<s32>(users - found->users);
                found->users += kept > 1 ? kept : 1;
                fn_7100d9ec74(reinterpret_cast<char*>(found));
                return UnkLightHandle_le0adac(found);
            }
        }
    }
    return UnkLightHandle_le0adac(nullptr);
}
