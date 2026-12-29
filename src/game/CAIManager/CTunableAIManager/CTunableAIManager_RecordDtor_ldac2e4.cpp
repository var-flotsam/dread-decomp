// CAIManager::CTunableAIManager's unit: destructor of the record fn_7100dac280 builds (vtable
// g_unk_7101aa9328). Fades out its two sounds, lifts the sound manager's mutes it set, then drops its
// counted references.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/CSoundSystem.h"
#include "base/snd/UnkSound.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkEmmyRegistry_b55.h"
#include "game/UnkTU101.h"
#include "game/UnkTU23.h"
#include "game/UnkTU39.h"
#include "base/snd/SoundHandle.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);

struct UnkAIRecord_dac2e4;

// One counted reference less; the last one deletes the object (vtable slot 0x10).
static inline void Release(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

static inline void FadeOut(base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1) {
        if (UnkSound* sound = reinterpret_cast<UnkSound*>(handle.ref->object)) {
            fn_7100105a80(sound, 0.2f, 0.0f);
            handle = g_unk_7108b6c460;
        }
    }
}

void fn_7100dac2e4(UnkAIRecord_dac2e4* record) {
    auto* self = reinterpret_cast<UnkEmmyRegistry_b55*>(record);
    self->vtable = reinterpret_cast<char*>(g_unk_7101aa9328) + 0x10;
    FadeOut(self->field_0x20);
    FadeOut(self->field_0x30);

    UnkSoundMgr*& sound = g_unk_7101d4d820;
    alignas(8) u32 duck_mask;
    alignas(8) u32 mute_mask;
    if (self->field_0x45) {
        self->field_0x45 = false;
        mute_mask = 0x41;
        fn_7100108be8(sound, &mute_mask, 0.0f);
    }
    fn_7100108c24(sound, 6);
    if (self->field_0x46) {
        self->field_0x46 = false;
        duck_mask = 0x40;
        fn_7100108c2c(sound, &duck_mask, 0, 0.2f);
    }

    Release(self->field_0x130);
    Release(self->field_0x128);
    Release(self->field_0x118);
    fn_710002f67c(self->field_0x68);
    Release(self->field_0x58);
    Release(self->field_0x50);
    Release(self->field_0x48);
    for (u64 i = 0; i < self->field_0x8.count; ++i)
        Release(reinterpret_cast<UnkRefObject*>(self->field_0x8.items()[i].h.ptr));
    self->field_0x8.count = 0;
}
