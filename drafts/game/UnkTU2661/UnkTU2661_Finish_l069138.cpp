// UnkTU2661 (CCutscene::CTunableCutscene unit): finishes the cutscene step unless it is not forced and
// cannot end yet: plays the closing effect (white in one mode when the team instance has nothing set),
// sets the state to 6, resets the timer and fades out its sound. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CBossAIComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

inline UnkSound* base::snd::SoundHandle::Get() const { if (ref && ref->serial == serial && serial != -1) return ref->object; return nullptr; }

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

struct UnkCutsceneStep_l069138 {
    u8 pad_0x0[0x300];
    base::snd::SoundHandle sound;  // +0x300
    u8 pad_0x310[0x1a0];
    s32 state;  // +0x4b0
    u8 pad_0x4b4[0xc];
    f32 timer;     // +0x4c0
    f32 duration;  // +0x4c4
    u8 pad_0x4c8[0x3c];
    bool field_0x504;
};
static_assert(__builtin_offsetof(UnkCutsceneStep_l069138, field_0x504) == 0x504, "layout");

static inline char* TeamInstance() {
    char* instance = g_unk_71726b2398;
    if (!instance) {
        instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(instance);
        g_unk_71726b2398 = instance;
    }
    return instance;
}

// In the one mode, and while the team instance has no entry set, the closing effect is white.
static inline bool WantsWhite() {
    UnkModeFlags* mode = g_unk_71726bc570;
    if (!mode->field_0xb8 || !fn_7100dca1bc(reinterpret_cast<UnkSurvivalState_b46a3*>(mode)))
        return false;
    UnkTeamEntry_l069138* entry = reinterpret_cast<UnkTeamInstance_l069138*>(TeamInstance())->field_0x100;
    return !entry || !entry->field_0x10;
}

bool fn_7101069138(UnkCutsceneStep_l069138* self, bool force) {
    if (!force && !fn_71010692a0(reinterpret_cast<UnkAccessPointTarget_ovb0085*>(self), false))
        return false;

    if (self->field_0x504) {
        // White is 1.0f in all three floats, black all zero.
        UnkVec_710048a194 color;
        if (WantsWhite()) {
            color = UnkVec_710048a194{0x3f8000003f800000ull, 0x3f800000};
            fn_7101053850(&g_unk_7101d47310->field_0x1040, &color, 1, self->duration, 1.0f);
        } else {
            color = UnkVec_710048a194{0, 0};
            fn_7101053850(&g_unk_7101d47310->field_0x1040, &color, 1, self->duration, 1.0f);
        }
    }

    self->state = 6;
    self->timer = self->duration;
    if (UnkSound* sound = self->sound.Get()) {
        fn_7100105a80(sound, 0.0f, 0.0f);
        self->sound = g_unk_7108b6c460;
    }
    return true;
}
