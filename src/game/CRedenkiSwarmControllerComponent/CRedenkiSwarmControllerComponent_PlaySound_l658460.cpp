// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py, unit 977): plays the sound a pending swarm
// change asks for (mode 1, 2 or 4 at +0x544), at the level the swarm's size reaches (the settings'
// thresholds at +0x8c and +0x90), then clears the request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkAssetLink_7100027118.h"
#include "game/UnkTU2523.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CRntVector;

struct UnkEntityWithSound;

// The player's sound call (src/game/CEntity_2.cpp), as called here: with flags last.
using UnkPlayAtFn_l658460 = base::snd::SoundHandle (*)(UnkEntityWithSound*, const UnkStrIdPathPair*, void*, void*, u32);

struct UnkSwarmSoundSettings_l658460 {
    u8 pad_0x0[0x8c];
    u32 iMaxPopulationForSmallGroup;  // the swarm size the second level starts at
    u32 field_0x90;  // the swarm size the third level starts at
    u8 pad_0x94[0x750 - 0x94];
    UnkAssetLink_7100027118 field_0x750[3];  // for mode 1, by level
    UnkAssetLink_7100027118 field_0x798[3];  // for mode 2
    UnkAssetLink_7100027118 field_0x7e0[3];  // for mode 4

    // The sound of `sounds` for a swarm of `size`.
    UnkAssetLink_7100027118 Pick(const UnkAssetLink_7100027118* sounds, u32 size) const {
        u32 level;
        if (size < iMaxPopulationForSmallGroup)
            level = 0;
        else
            level = size < field_0x90 ? 1 : 2;
        return sounds[level];
    }
};

// A group of the swarm: its count first.
struct UnkSwarmGroup_l658460 {
    u32 count;
    u8 pad_0x4[0xc];
};

struct UnkSwarmController_l658460 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* owner;  // 0x30
    u8 pad_0x38[0x544 - 0x38];
    u32 mode;              // 0x544: the pending sound request, 0 when none
    u8 field_0x548[0x18];  // where the sound plays
    UnkSwarmSoundSettings_l658460* settings;  // 0x560
};
static_assert(__builtin_offsetof(UnkSwarmController_l658460, settings) == 0x560, "UnkSwarmController_l658460 layout");

void fn_7100658460(UnkSwarmController_l658460* self, const CRntVector<UnkSwarmGroup_l658460>* groups) {
    if (!self->mode)
        return;
    u32 size = 0;
    for (u32 i = 0; i < groups->count; ++i)
        size += groups->data[i].count;
    UnkAssetLink_7100027118 sound;
    switch (self->mode) {
    case 1:
        sound = self->settings->Pick(self->settings->field_0x750, size);
        self->mode = 0;
        break;
    case 2:
        sound = self->settings->Pick(self->settings->field_0x798, size);
        self->mode = 0;
        break;
    case 4:
        sound = self->settings->Pick(self->settings->field_0x7e0, size);
        self->mode = 0;
        break;
    }
    if (sound.IsSet())
        reinterpret_cast<UnkPlayAtFn_l658460>(&fn_7100d7c42c)(
            self->owner, reinterpret_cast<const UnkStrIdPathPair*>(&sound), self->field_0x548, nullptr, 0);
}
