// CSamusAirMovementState::CParams' unit (tools/tu_map.py): plays the spider ball's oil-out sound on the owner
// (+0x30) from a sound description kept in a static, its path picked at random.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2772.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"
#include "game/UnkTU2523.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkEntityWithSound;

struct UnkAirParams_l98cb6c {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;  // 0x30
};

// Gives the description one of two paths, picked at random.
inline void SetRandomPath_l98cb6c(UnkSoundDesc& desc, const CFilePathStrId& first, const CFilePathStrId& second) {
    if (fn_71012395a0() & 1)
        desc.path = second;
    else
        desc.path = first;
}

base::snd::SoundHandle fn_710098cb6c(UnkAirParams_l98cb6c* self) {
    static const CFilePathStrId s_oil_out_1("actors/morphball/spiderball_oil_out_01.wav", true);
    static const CFilePathStrId s_oil_out_2("actors/morphball/spiderball_oil_out_02.wav", true);
    static UnkSoundDesc s_desc;
    s_desc.field_0x6d = true;
    s_desc.kind.field_0x0 = 0;
    s_desc.field_0x38 = 0.65f;
    s_desc.field_0x3c = 500.0f;
    s_desc.field_0x40 = 50000.0f;
    s_desc.field_0x44 = 1.3f;
    // Both draws pick the first sound in the original.
    SetRandomPath_l98cb6c(s_desc, s_oil_out_1, s_oil_out_1);
    return fn_7100d7c374(self->owner, &s_desc, &g_empty_str_id, false, true, true);
}
