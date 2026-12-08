// Unit 99 (CTunableSoundSystemATK): under the voice mutex, either hands the path and value on to
// fn_71000fdfd8 or (when `byVoice` is set) runs fn_7100105b90 on the first voice in the second list whose
// file path is the one named. False while the sound is off. Names and layouts are placeholders.
#include <new>

#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/UnkPathIdSlot.h"
#include "base/global/CFilePathStrId.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU99.h"

using base::global::CFilePathStrId;
using base::snd::UnkSoundSystemATK;

struct UnkVoicePath_fe0dc {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkPathVoice_fe0dc {
    u8 pad_0x0[0x90];
    UnkVoicePath_fe0dc* path;
};

struct UnkPathSystem_fe0dc {
    u8 pad_0x0[0x418];
    UnkPathVoice_fe0dc** list_0x418;
    u32 count_0x420;
    u8 pad_0x424[0x400568 - 0x424];
    nn::os::MutexType mutex;
};

bool fn_71000fdfd8(UnkSoundSystemATK* self, const CFilePathStrId& path, f32 value);
void fn_7100105b90(UnkPathVoice_fe0dc* voice);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71000fe0dc(UnkSoundSystemATK* self, const CFilePathStrId& path, bool byVoice, f32 value) {
    bool result = false;
    if (!__builtin_expect(g_unk_7108b6ab60 & 1, 1)) {
        UnkPathSystem_fe0dc* system = reinterpret_cast<UnkPathSystem_fe0dc*>(self);
        fn_7100132cd0();
        fn_710006691c(&system->mutex);
        if (byVoice) {
            UnkPathIdSlot slot;
            new (&slot.id) CFilePathStrId(fn_71000f63b0(path));
            base::global::StringPoolEntry* data = slot.id.data;
            u64 key = data->Key();
            if (base::global::StringPool* pool = g_file_path_pool) {
                if (data && data != &pool->empty) {
                    if (--data->ref_count == 0) {
                        StringPool_Release(pool, data);
                        pool = g_file_path_pool;
                    }
                }
                slot.id.data = &pool->empty;
            }
            for (UnkPathVoice_fe0dc **it = system->list_0x418, **end = it + system->count_0x420; it != end;
                 ++it) {
                if ((*it)->path->key == key) {
                    fn_7100105b90(*it);
                    result = true;
                    break;
                }
            }
        } else {
            result = fn_71000fdfd8(self, path, value);
        }
        fn_7100066920(&system->mutex);
    }
    return result;
}
