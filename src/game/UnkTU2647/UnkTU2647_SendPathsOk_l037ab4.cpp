// Unit 2647 (sound::CAudioPreset): walks the bank's sixteen presets in table order and hands every
// non-empty file-path id of their first lists to the sound system.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkAudioPresetBank_b0192.h"
#include "game/UnkAudioPresetPair_b0192_l037664.h"
#include "game/UnkPathIdList_b0192.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2647.h"
#include "types.h"

using base::global::CFilePathStrId;


bool fn_7101037ab4(UnkAudioPresetBank_b0192* self) {
    for (u32 index : g_unk_710164c2d4) {
        UnkPathIdList_b0192& list = self->items[index].first;
        for (u32 i = 0; i < list.count; ++i) {
            UnkPathNode_CEntity_2* path = reinterpret_cast<UnkPathNode_CEntity_2*>(&list.data[i]);
            if (*reinterpret_cast<void**>(path) != &g_file_path_pool->empty)
                fn_710010808c(g_unk_7101d4d820, path);
        }
    }
    return true;
}
