// Unit 2648: reloads the entry of a string-id map for a resource key: an entry the map already has is
// released and erased, the key's file is read with this unit's parser, and the entry that makes gets the old
// entry's count added; returns it (or null).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCache.h"
#include "base/UnkHashStream.h"
#include "base/UnkResKey.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkAudioPresetBank_b0192.h"
#include "game/UnkEntry_0x30.h"
#include "game/UnkIdNodeOf.h"
#include "game/UnkPathPairTemp_b45a1.h"
#include "game/UnkTU25.h"
#include "game/UnkTU2647.h"
#include "game/UnkTU2648.h"
#include "game/UnkTU56.h"
#include "base/UnkStrPair.h"
#include "base/UnkFileReader.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkAudioPreset_l037740;
void fn_7101037740(UnkAudioPreset_l037740* self);

// This unit's parser callbacks.

struct UnkEntry_l03f49c {
    u8 unk_0x0[0x54];
    u32 count;  // 0x54
    u8 unk_0x58[0x588];
};

static_assert(__builtin_offsetof(UnkIdNodeOf<UnkEntry_l03f49c>, chain) == 0x5e8, "chain");
static_assert(__builtin_offsetof(UnkIdNodeOf<UnkEntry_l03f49c>, value.count) == 0x5c, "count");

struct UnkIdMap_l03f49c {
    u8 unk_0x0[0x10];
    UnkIdNodeOf<UnkEntry_l03f49c>** buckets;  // 0x10
    u32 count;                                // 0x18
    u32 capacity;                             // 0x1c: the hash modulus

    UnkIdNodeOf<UnkEntry_l03f49c>* Find(StringPoolEntry* const& key) const {
        if (!count)
            return nullptr;
        u32 i = key->Hash() % capacity;
        UnkIdNodeOf<UnkEntry_l03f49c>** slot = buckets + i;
        if (!slot)
            return nullptr;
        UnkIdNodeOf<UnkEntry_l03f49c>* n = *slot;
        while (n && n->key != key)
            n = n->chain;
        return n;
    }
};

static inline s32 ParseResult(UnkFileReader* reader, UnkReadTarget* target) {
    UnkParseContext ctx(g_unk_71729fc168, reader, target);
    UnkReadEntry* end = target->entries + target->count;
    return fn_710000f750(&ctx, target->count ? end[-1].field_0x0->field_0x10 : nullptr);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkEntry_l03f49c* fn_710103f49c(UnkIdMap_l03f49c* self, const UnkResKey& key) {
    if (key.type.data == &g_string_pool->empty || key.path.data == &g_file_path_pool->empty)
        return nullptr;
    CStrId id = fn_710103edc0(key);
    u32 oldCount = 0;
    if (self->Find(id.data)) {
        UnkIdNodeOf<UnkEntry_l03f49c>* old = self->Find(id.data);
        oldCount = old->value.count;
        fn_7101037740(reinterpret_cast<UnkAudioPreset_l037740*>(&old->value));
        fn_710103f804(reinterpret_cast<UnkIdMap_l03f804*>(self), &id);
    }

    UnkEntry_l03f49c* result = nullptr;
    UnkFileReader reader;
    {
        UnkPathPairTemp_b45a1 path = fn_710001ab24(const_cast<UnkResKey*>(&key));
        fn_710007be8c(&reader.file, 0x16, nullptr);
        reader.field_0x38 = 3;
        reader.field_0x3c = 2;
        bool opened;
        {
            base::global::CRntString mode("rb");
            opened = fn_710007c1ac(&reader, reinterpret_cast<const UnkStrPair_0x10*>(&path), &mode);
        }
        if (opened)
            fn_710000ccd8(&reader);
    }
    UnkReadTarget target;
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
            if (self->Find(id.data)) {
                UnkIdNodeOf<UnkEntry_l03f49c>* node = self->Find(id.data);
                result = &node->value;
                if (oldCount)
                {
                    u32 total = oldCount;
                    total += node->value.count;
                    node->value.count = total;
                }
                fn_7101037664(reinterpret_cast<UnkAudioPresetBank_b0192*>(result));
            }
        }
    }
    for (u64 i = 0; i < target.count; ++i) {
        UnkReadEntry& e = target.entries[i];
        if (e.ops) {
            e.ops->destroy(e.storage);
            e.ops = nullptr;
        }
    }
    fn_710007c0e4(&reader.file);
    return result;
}
