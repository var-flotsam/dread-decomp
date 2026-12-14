// Unit 99 (CTunableSoundSystemATK): under the lock, appends to a result list the stat entry of every active
// voice of the second list with the given id. Names and layouts are placeholders.
#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU99.h"
#include "types.h"

u32 BlockFreeList_IndexOf(void* pool, void* voice);

struct UnkColVoice {
    u8 pad_0x0[0xb0];
    s32 id;
    u8 pad_0xb4[0x64];
    u8 active;  // 0x118
};

struct UnkColStat {
    void* field_0x0;
    void* field_0x8;
};

// The result list's entry: a stat's two words, stored at a 4-byte offset (the list is packed after its count).
#pragma pack(push, 4)
struct UnkColEntry {
    UnkColStat* stat;
    void* field_0x8;
};

struct UnkColResult {
    u32 count;
    UnkColEntry entries[1];
};
#pragma pack(pop)

struct UnkColSystem {
    u8 pad_0x0[0x398];
    u8 pool[0x28];
    UnkColStat* stats;  // 0x3c0
    u8 pad_0x3c8[0x418 - 0x3c8];
    UnkColVoice** list_0x418;
    u32 count_0x420;
    u8 pad_0x424[0x400568 - 0x424];
    nn::os::MutexType mutex;
};

void fn_71000fee1c(UnkColSystem* self, s32 id, UnkColResult* out) {
    if (__builtin_expect(g_unk_7108b6ab60 & 1, 1))
        return;
    fn_7100132cd0();
    fn_710006691c(&self->mutex);
    for (UnkColVoice **it = self->list_0x418, **end = it + self->count_0x420; it != end; ++it) {
        UnkColVoice* voice = *it;
        if (voice->id != id || !voice->active)
            continue;
        UnkColStat* stat = self->stats + BlockFreeList_IndexOf(self->pool, voice);
        out->entries[out->count] = {stat, stat->field_0x8};
        out->count++;
    }
    fn_7100066920(&self->mutex);
}
