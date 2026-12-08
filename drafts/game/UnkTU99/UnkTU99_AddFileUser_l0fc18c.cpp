// Unit 99 (CTunableSoundSystemATK): if the file table holds the path named (sanitised by fn_71000f63b0),
// queues command 4 for it and counts one more user, listing the file when it had none; false when the
// path is not there or the queue is off. Names and layouts are placeholders.
#include <new>

#include <nn/os.h>

#include "base/UnkPathIdSlot.h"
#include "base/UnkDefaultAllocator.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU99.h"

using base::global::CFilePathStrId;
using base::snd::UnkSoundSystemATK;

struct UnkFileUserNode {
    u64 key;
    s32 users;  // 0x8
    u8 pad_0xc[0x14];
    UnkFileUserNode* chain;  // 0x20
};

struct UnkFileUserSystem {
    u8 pad_0x0[0x468];
    base::global::CRntVector<u64> file_keys;  // 0x468
    u8 pad_0x490[0x4c8 - 0x490];
    UnkFileUserNode** buckets;  // 0x4c8
    u32 count;                  // 0x4d0
    u32 capacity;               // 0x4d4
    u8 pad_0x4d8[0x400568 - 0x4d8];
    nn::os::MutexType mutex;

    // The node of a key, or null.
    UnkFileUserNode* Find(u64 key) const {
        if (!count)
            return nullptr;
        u32 i = static_cast<u32>(key) % capacity;
        UnkFileUserNode** slot = buckets + i;
        if (!slot)
            return nullptr;
        UnkFileUserNode* n = *slot;
        while (n && n->key != key)
            n = n->chain;
        return n;
    }

    // The node of a key known to be there.
    UnkFileUserNode* At(u64 key) const {
        u32 i = static_cast<u32>(key) % capacity;
        UnkFileUserNode* n = buckets[i];
        while (n->key != key)
            n = n->chain;
        return n;
    }
};
static_assert(__builtin_offsetof(UnkFileUserSystem, mutex) == 0x400568, "layout");

bool fn_71000fc18c(UnkSoundSystemATK* self, const CFilePathStrId& id) {
    if (g_unk_7108b6ab60 != 0)
        return false;
    UnkFileUserSystem* system = reinterpret_cast<UnkFileUserSystem*>(self);
    fn_7100132cd0();
    fn_710006691c(&system->mutex);
    UnkPathIdSlot slot;
    new (&slot.id) CFilePathStrId(fn_71000f63b0(id));
    base::global::StringPoolEntry* data = slot.id.data;
    u64 key = data->Key();
    bool added = false;
    if (system->Find(key)) {
        u64 payload = key;
        fn_71000faac4(self, 4, &payload);
        UnkFileUserNode* node = system->At(key);
        if (node->users == 0)
            system->file_keys.PushBack(key);
        ++node->users;
        added = true;
    }
    if (base::global::StringPool* pool = g_file_path_pool) {
        if (data && data != &pool->empty) {
            if (--data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_file_path_pool;
            }
        }
        slot.id.data = &pool->empty;
    }
    fn_7100066920(&system->mutex);
    return added;
}
