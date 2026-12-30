// UnkTU2727 (main menu script unit): starts a sound (group 7, volume 1.4) unless the one already
// started through this object is still playing; the handle is kept at +0x440.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkBlock_7100108620.h"
#include "game/UnkTU23.h"
#include "types.h"

using base::global::CStrId;

using UnkPathMember_l191198 = base::UnkStrIdMemberOf<g_file_path_pool>;

struct UnkSoundSystemPlayView_ovb0074;
struct UnkSoundDesc_ovb0074;
struct UnkPlayingRef_l191198 {
    void* sound;
    u64 serial;
};
struct UnkPlayingHandle_ovb0074 {
    UnkPlayingRef_l191198* ref;
    u64 serial;
};
struct UnkSoundMgr;
__attribute__((visibility("hidden"))) extern UnkPathMember_l191198 g_unk_7172a0b9c0;

struct UnkMenuSoundOwner_l191198 {
    u8 pad_0x0[0x440];
    UnkPlayingHandle_ovb0074 handle;  // 0x440
};

void fn_7101191198(UnkMenuSoundOwner_l191198* self, f32 value) {
    UnkPlayingRef_l191198* ref = self->handle.ref;
    if (ref && ref->serial == self->handle.serial && self->handle.serial != ~0ull && ref->sound)
        return;
    UnkBlock_7100108620 desc;
    desc.field_0x0 = 7;
    desc.path = g_unk_7172a0b9c0;
    desc.field_0x18 = -1;
    desc.field_0x2c = 1.4f;
    desc.field_0x30 = 1.0f;
    desc.field_0x38 = value;
    self->handle = CSoundSystem_PlayOrRestartSound(reinterpret_cast<UnkSoundSystemPlayView_ovb0074*>(g_unk_7101d4d820),
                                 reinterpret_cast<UnkSoundDesc_ovb0074*>(&desc));
}
