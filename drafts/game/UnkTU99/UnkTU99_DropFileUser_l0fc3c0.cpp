// Unit 99 (CTunableSoundSystemATK): if the file table holds the path named (sanitised by fn_71000f63b0),
// queues command 5 for it and counts one user less, taking the file off the list when none is left;
// false when the path is not there or the queue is off. Names and layouts are placeholders.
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

struct UnkFileDropNode {
    u64 key;
    s32 users;  // 0x8
    u8 pad_0xc[0x14];
    UnkFileDropNode* chain;  // 0x20
};

struct UnkFileDropSystem {
    u8 pad_0x0[0x468];
    base::global::CRntVector<u64> file_keys;  // 0x468
    u8 pad_0x490[0x4c8 - 0x490];
    UnkFileDropNode** buckets;  // 0x4c8
    u32 count;                  // 0x4d0
    u32 capacity;               // 0x4d4
    u8 pad_0x4d8[0x400568 - 0x4d8];
    nn::os::MutexType mutex;

    // The node of a key, or null.
    UnkFileDropNode* Find(u64 key) const {
        if (!count)
            return nullptr;
        u32 i = static_cast<u32>(key) % capacity;
        UnkFileDropNode** slot = buckets + i;
        if (!slot)
            return nullptr;
        UnkFileDropNode* n = *slot;
        while (n && n->key != key)
            n = n->chain;
        return n;
    }

    // The node of a key known to be there.
    UnkFileDropNode* At(u64 key) const {
        u32 i = static_cast<u32>(key) % capacity;
        UnkFileDropNode* n = buckets[i];
        while (n->key != key)
            n = n->chain;
        return n;
    }
};
static_assert(__builtin_offsetof(UnkFileDropSystem, mutex) == 0x400568, "layout");

// The command's payload: the file's key and a zero word.
struct UnkFileDropPayload {
    u64 key;
    u32 value;
};

bool fn_71000fc3c0(UnkSoundSystemATK* self, const CFilePathStrId& id) {
    if (g_unk_7108b6ab60 != 0)
        return false;
    UnkFileDropSystem* system = reinterpret_cast<UnkFileDropSystem*>(self);
    fn_7100132cd0();
    fn_710006691c(&system->mutex);
    UnkPathIdSlot slot;
    new (&slot.id) CFilePathStrId(fn_71000f63b0(id));
    base::global::StringPoolEntry* data = slot.id.data;
    u64 key = data->Key();
    bool dropped = false;
    if (system->Find(key)) {
        UnkFileDropPayload payload = {key, 0};
        fn_71000faac4(self, 5, &payload);
        UnkFileDropNode* node = system->At(key);
        if (--node->users == 0)
            system->file_keys.Remove(key);
        dropped = true;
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
    return dropped;
}
