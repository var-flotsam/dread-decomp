// Unit 99 (CTunableSoundSystemATK): applies a second fade (value) in or out to the first voice in the second list
// whose file path is the one named (sanitised by fn_71000f63b0); returns whether one was found. Names and
// layouts are placeholders.
#include <new>

#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CFilePathStrId.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU101.h"
#include "game/UnkTU99.h"

using base::global::CFilePathStrId;
using base::snd::UnkSoundSystemATK;

struct UnkVoicePath {
    u8 pad_0x0[0x30];
    u64 key;
};

// Storage for a file-path id whose release is written out by hand.
union UnkPathIdSlot_l0fe774 {
    CFilePathStrId id;
    UnkPathIdSlot_l0fe774() {}
    ~UnkPathIdSlot_l0fe774() {}
};

struct UnkPathVoice_l0fe774 {
    u8 pad_0x0[0x90];
    UnkVoicePath* path;
};

struct UnkPathSystem_l0fe774 {
    u8 pad_0x0[0x418];
    UnkPathVoice_l0fe774** list_0x418;
    u32 count_0x420;
    u8 pad_0x424[0x400568 - 0x424];
    nn::os::MutexType mutex;
};

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_71000fe774(UnkSoundSystemATK* self, const CFilePathStrId& path, f32 value, bool on) {
    bool found;
    if (__builtin_expect(g_unk_7108b6ab60 & 1, 1)) {
        found = false;
    } else {
        UnkPathSystem_l0fe774* system = reinterpret_cast<UnkPathSystem_l0fe774*>(self);
        fn_7100132cd0();
        fn_710006691c(&system->mutex);
        UnkPathIdSlot_l0fe774 slot;
        new (&slot.id) CFilePathStrId(fn_71000f63b0(path));
        base::global::StringPoolEntry* data = slot.id.data;
        u64 key = data->Key();
        // The sanitised id is released by hand, as the original does.
        if (base::global::StringPool* pool = g_file_path_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_file_path_pool;
                }
            }
            slot.id.data = &pool->empty;
        }
        found = false;
        for (UnkPathVoice_l0fe774 **it = system->list_0x418, **end = it + system->count_0x420; it != end; ++it) {
            if ((*it)->path->key == key) {
                if (on)
                    fn_7100105c9c(reinterpret_cast<UnkPlayingSound_ovb0074*>(*it), value);
                else
                    fn_7100105cf0(reinterpret_cast<UnkPlayingSound_ovb0074*>(*it), value);
                found = true;
                break;
            }
        }
        fn_7100066920(&system->mutex);
    }
    return found;
}
