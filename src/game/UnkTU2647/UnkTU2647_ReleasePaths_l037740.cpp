// Unit 2647 (sound::CAudioPreset): unless the preset's field 0x54 is set, hands every file-path id of
// the first list of each of its sixteen list pairs back to the sound system.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/CSoundSystem.h"
#include "game/AudioMaterial.h"
#include "game/UnkTU23.h"
#include "types.h"

struct UnkAudioPreset_l037740 {
    u8 pad_0x0[0x54];
    u32 field_0x54;
    u8 pad_0x58[0x10];
    sound::CAudioMaterial items[16];  // 0x68
};
static_assert(__builtin_offsetof(UnkAudioPreset_l037740, items) == 0x68, "layout");

void fn_7101037740(UnkAudioPreset_l037740* self) {
    if (self->field_0x54 != 0)
        return;
    for (sound::CAudioMaterial& pair : self->items) {
        for (u32 i = 0; i < pair.vFiles.count; ++i)
            fn_7100108094(g_unk_7101d4d820, reinterpret_cast<UnkPathNode_CEntity_2*>(&pair.vFiles.data[i]));
    }
}
