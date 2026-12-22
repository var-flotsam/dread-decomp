// UnkTU2661 (CCutscene::CTunableCutscene unit): finishes the cutscene step unless it is not forced and
// cannot end yet: plays the closing effect, sets the state to 6 and stops its sound.
// Names and layouts are placeholders.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkCutscenePlayer.h"
#include "game/CBossAIComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

inline UnkSound* base::snd::SoundHandle::Get() const {
    return ref && (ref->serial == serial) & (serial != -1) ? ref->object : nullptr;
}

struct UnkAccessPointTarget_ovb0085;
bool fn_71010692a0(UnkAccessPointTarget_ovb0085* self, bool flag);
struct UnkSurvivalState_b46a3;
bool fn_7100dca1bc(UnkSurvivalState_b46a3* self);

struct UnkTeamEntry_l069138 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkTeamInstance_l069138 {
    u8 pad_0x0[0x100];
    UnkTeamEntry_l069138* field_0x100;
};

struct UnkColor_l069138 {
    UnkColor_l069138(f32 r, f32 g, f32 b) : r(r), g(g), b(b) {}

    f32 r, g, b;
};

inline UnkTeamInstance_l069138* TeamInstance() {
    char* instance = g_unk_71726b2398;
    if (!instance) {
        instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(instance);
        g_unk_71726b2398 = instance;
    }
    return reinterpret_cast<UnkTeamInstance_l069138*>(instance);
}

inline bool TeamHasEntry() {
    UnkTeamEntry_l069138* entry = TeamInstance()->field_0x100;
    return entry && entry->field_0x10;
}

inline void PlayClosingEffect(void* effects, f32 duration, const UnkColor_l069138& color) {
    fn_7101053850(effects, reinterpret_cast<UnkVec_710048a194*>(const_cast<UnkColor_l069138*>(&color)), 1, duration, 1.0f);
}

inline void StopSound(base::snd::SoundHandle& handle) {
    if (UnkSound* sound = handle.Get()) {
        fn_7100105a80(sound, 0.0f, 0.0f);
        handle = g_unk_7108b6c460;
    }
}

bool fn_7101069138(UnkCutscenePlayer_b43a2* self, bool force) {
    if (!force && !fn_71010692a0(reinterpret_cast<UnkAccessPointTarget_ovb0085*>(self), false)) {
        return false;
    }

    if (self->field_0x504) {
        // In the one mode, and while the team instance has no entry set, the closing effect is white.
        UnkModeFlags* mode = g_unk_71726bc570;
        if (mode->field_0xb8 && fn_7100dca1bc(reinterpret_cast<UnkSurvivalState_b46a3*>(mode)) && !TeamHasEntry()) {
            PlayClosingEffect(&g_unk_7101d47310->field_0x1040, self->duration, UnkColor_l069138(1.0f, 1.0f, 1.0f));
        } else {
            PlayClosingEffect(&g_unk_7101d47310->field_0x1040, self->duration, UnkColor_l069138(0.0f, 0.0f, 0.0f));
        }
    }

    self->state = 6;
    self->timer = self->duration;
    StopSound(self->sound);
    return true;
}
