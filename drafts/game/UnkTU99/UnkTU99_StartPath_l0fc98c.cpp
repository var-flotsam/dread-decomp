// Unit 99 (CTunableSoundSystemATK): starts a voice from its description when its group and bus have room
// and its file path is a known one, sets its path, fades and levels, and returns its handle (the empty
// handle otherwise). Names and layouts are placeholders.
#include <new>

#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/UnkPathIdSlot.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/tunable/CTunable.h"
#include "game/UnkMutexLock.h"
#include "game/UnkTU101.h"
#include "game/UnkTU104.h"
#include "game/UnkTU99.h"
#include "game/operator_new.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::snd::SoundHandle;
using base::snd::UnkSoundSystemATK;

struct UnkUnit100Table;
struct UnkCounters_ovb0259;
struct UnkSoundSystemStarts;
struct UnkSoundVoiceDesc;
struct UnkSoundStartedVoice;
struct UnkVoicePool_b56;
struct UnkSoundVoice2_b56;
struct UnkVoiceStats_b56;
struct UnkInterp_7100105f1c;

struct UnkVoiceStat_b56 {
    u64 field_0x0;
    u64 released;
};

bool fn_7100104a94(UnkUnit100Table* self, const u32* key);
bool fn_7100104940(UnkCounters_ovb0259* self, const u32* key);
UnkSoundStartedVoice* fn_71000fce40(UnkSoundSystemStarts* self, const UnkSoundVoiceDesc* desc);
SoundHandle fn_71000fcd10(UnkSoundSystemATK* self, const CStrId& id, bool lowest);
void fn_7100105f1c(UnkInterp_7100105f1c* self, s32 value, f32 time);
UnkVoiceStat_b56& fn_7100103da0(UnkVoiceStats_b56* self, u32 index);
extern const f32 g_unk_71016479f8[] __attribute__((visibility("hidden")));  // level values

static const s32 kNone = 0x7fffffff;

struct UnkPlayDesc {
    s32 channel;
    u32 key;
    s32 group;
    s32 bus;
    s32 level;
    u8 pad_0x14[0x4];
    CStrId name;
    CFilePathStrId path;
    u8 pad_0x28[0x10];
    f32 volume;
    u8 pad_0x3c[0x10];
    f32 fade_time;
    u8 pad_0x50[0x4];
    f32 priority;
};
static_assert(__builtin_offsetof(UnkPlayDesc, priority) == 0x54, "");

struct UnkPlayVoice {
    u8 pad_0x0[0x90];
    CFilePathStrId path;
    u8 pad_0x98[0x70];
    f32 priority;
    u8 pad_0x10c[0xd];
    bool field_0x119;
};
static_assert(__builtin_offsetof(UnkPlayVoice, field_0x119) == 0x119, "");

struct UnkPathNode {
    u64 key;
    u8 pad_0x8[0x18];
    UnkPathNode* next;
};

struct UnkPathSet {
    UnkPathNode** buckets;
    u32 count;
    u32 bucket_count;

    bool Contains(u64 key) const {
        if (count == 0)
            return false;
        UnkPathNode** bucket = &buckets[static_cast<u32>(key) % bucket_count];
        if (!bucket)
            return false;
        for (UnkPathNode* node = *bucket; node; node = node->next) {
            if (node->key == key)
                return true;
        }
        return false;
    }
};

struct UnkChannelFade {
    s32 level;
    u8 pad_0x4[0x10];
};

struct UnkPlaySystem {
    u8 pad_0x0[0xf0];
    u32 fade_mask;
    u8 pad_0xf4[0x8];
    UnkChannelFade fades[19];
    u8 counters[0x30];
    s32 group_limit[8];
    s32 bus_limit[11];
    s32 group_count[8];
    s32 bus_count[11];
    u8 pad_0x340[0x8];
    u32 level_mask;
    s32 level_index[19];
    u8 pool[0x28];
    u8 stats[0x108];
    UnkPathSet paths;
    u8 pad_0x4d8[0x400568 - 0x4d8];
    nn::os::MutexType mutex;
};
static_assert(__builtin_offsetof(UnkPlaySystem, counters) == 0x278, "");
static_assert(__builtin_offsetof(UnkPlaySystem, group_count) == 0x2f4, "");
static_assert(__builtin_offsetof(UnkPlaySystem, bus_count) == 0x314, "");
static_assert(__builtin_offsetof(UnkPlaySystem, level_index) == 0x34c, "");
static_assert(__builtin_offsetof(UnkPlaySystem, stats) == 0x3c0, "");
static_assert(__builtin_offsetof(UnkPlaySystem, paths) == 0x4c8, "");

SoundHandle fn_71000fc98c(UnkSoundSystemATK* self, const UnkPlayDesc* desc) {
    if (g_unk_7108b6ab60 == 1)
        return g_unk_7108b6c460;
    UnkPlaySystem* system = reinterpret_cast<UnkPlaySystem*>(self);
    fn_7100132cd0();
    UnkMutexLock lock(&system->mutex);

    if (desc->group == kNone || system->group_count[desc->group] >= system->group_limit[desc->group])
        return g_unk_7108b6c460;
    if (desc->bus == kNone || system->bus_count[desc->bus] >= system->bus_limit[desc->bus])
        return g_unk_7108b6c460;
    if (desc->volume <= 0.0f)
        return g_unk_7108b6c460;
    const u32* key = &desc->key;
    if (!fn_7100104a94(reinterpret_cast<UnkUnit100Table*>(system->counters), key))
        return g_unk_7108b6c460;
    if (desc->priority > 0.0f) {
        SoundHandle playing = fn_71000fcd10(self, desc->name, true);
        if (playing.ref && playing.serial != -1 && playing.ref->serial == playing.serial &&
            playing.ref->object &&
            reinterpret_cast<UnkPlayVoice*>(playing.ref->object)->priority < desc->priority)
            return g_unk_7108b6c460;
    }

    UnkPathIdSlot slot;
    new (&slot.id) CFilePathStrId(fn_71000f63b0(desc->path));
    StringPoolEntry* data = slot.id.data;
    SoundHandle result;
    UnkPlayVoice* voice = nullptr;
    s32 channel;
    if (system->paths.Contains(data->Key())) {
        channel = desc->channel;
        if (channel == kNone)
            channel = desc->group;
        voice = reinterpret_cast<UnkPlayVoice*>(
            fn_71000fce40(reinterpret_cast<UnkSoundSystemStarts*>(self),
                          reinterpret_cast<const UnkSoundVoiceDesc*>(desc)));
        if (voice->path.data != data) {
            StringPool* pool = g_file_path_pool;
            if (data != &pool->empty)
                ++data->ref_count;
            if (voice->path.data != &pool->empty) {
                --voice->path.data->ref_count;
                if (voice->path.data->ref_count == 0)
                    StringPool_Release(pool, voice->path.data);
            }
            voice->path.data = data;
        }
        fn_7100104940(reinterpret_cast<UnkCounters_ovb0259*>(system->counters), key);
    }
    if (voice) {
        if (desc->volume > 0.0f) {
            fn_71001059f0(reinterpret_cast<UnkInterp_7100105d34*>(voice), desc->fade_time);
            voice->field_0x119 = false;
        }
        if (system->level_mask & (1 << channel))
            fn_7100105ef4(voice, g_unk_71016479f8[system->level_index[channel]], 0.0f, true);
        bool faded = false;
        if (system->fade_mask & (1 << channel)) {
            s32 level = system->fades[channel].level;
            if (level != fn_710010aaa0(0) &&
                (desc->level == 0 || level > fn_710010aaa0(desc->level))) {
                fn_7100105f1c(reinterpret_cast<UnkInterp_7100105f1c*>(voice), level, 0.0f);
                faded = true;
            }
        }
        if (!faded && desc->level != 0)
            fn_7100105f94(reinterpret_cast<UnkInterp_7100105f94*>(voice), desc->level, 0.0f);
        u32 index = BlockFreeList_IndexOf(reinterpret_cast<UnkVoicePool_b56*>(system->pool),
                                          reinterpret_cast<UnkSoundVoice2_b56*>(voice));
        UnkVoiceStat_b56& stat =
            fn_7100103da0(reinterpret_cast<UnkVoiceStats_b56*>(system->stats), index);
        result = {reinterpret_cast<base::snd::SoundSlot*>(&stat), static_cast<s64>(stat.released)};
    } else {
        result = g_unk_7108b6c460;
    }
    if (StringPool* pool = g_file_path_pool) {
        if (data && data != &pool->empty) {
            if (--data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_file_path_pool;
            }
        }
        slot.id.data = &pool->empty;
    }
    return result;
}
