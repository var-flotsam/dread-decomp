// CAIManager::CTunableAIManager's unit: keeps a looping sound going while a level is above a threshold.
// Starts the sound at that level if it is not playing, updates its level while it plays, and fades it out
// once the level drops to the threshold.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/UnkNoArg.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::global::CFilePathStrId;

// The level below which the sound stays quiet.
extern f32 g_unk_7101647adc;

static inline bool Playing(const base::snd::SoundHandle& handle) {
    return handle.ref && handle.ref->serial == handle.serial && handle.serial != -1 && handle.ref->object;
}

void fn_7100dadb30(UnkNoArg, f32 level, const CFilePathStrId* path, base::snd::SoundHandle* handle) {
    bool idle = !Playing(*handle);
    f32 threshold = g_unk_7101647adc;
    if (idle && threshold < level) {
        static UnkSoundDesc s_desc;
        s_desc.kind.field_0x0 = 0;
        s_desc.path = *path;
        s_desc.position[0] = 0.0f;
        s_desc.position[1] = 0.0f;
        s_desc.position[2] = 0.0f;
        s_desc.field_0x38 = level;
        s_desc.field_0x3c = 1.0f;
        s_desc.field_0x40 = 0.0f;
        s_desc.field_0x44 = 1.0f;
        s_desc.field_0x6c = true;
        s_desc.field_0x6d = true;
        s_desc.field_0x4c = 1.0f;
        *handle = fn_71001080b0(g_unk_7101d4d820, reinterpret_cast<const UnkSoundRequest_b50*>(&s_desc));
    }
    if (Playing(*handle)) {
        if (threshold < level) {
            fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(handle->ref->object), level, false, 0.2f);
            return;
        }
        fn_7100105a80(reinterpret_cast<UnkSound*>(handle->ref->object), 1.0f, 0.0f);
        *handle = g_unk_7108b6c460;
    }
}
