// CPickableComponent's unit (tools/tu_map.py unit 1492): starts the pickable's ammo loop sound unless
// it is already playing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU2523.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

static inline bool Playing(const base::snd::SoundHandle& handle) {
    const base::snd::SoundSlot* ref = handle.ref;
    return ref && ref->serial == handle.serial && handle.serial != -1 && ref->object;
}

struct UnkPickableComponent_l9cd654 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* entity;  // 0x30
    u8 pad_0x38[0x28];
    base::snd::SoundHandle loop_sound;  // 0x60
};

void fn_71009cd654(UnkPickableComponent_l9cd654* self) {
    if (Playing(self->loop_sound))
        return;
    static CFilePathStrId s_path("generic/pickableammoloop.wav", true);
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.path = s_path;
    s_desc.field_0x38 = 1.0f;
    s_desc.field_0x3c = 500.0f;
    s_desc.field_0x40 = 2000.0f;
    s_desc.field_0x44 = 1.0f;
    s_desc.field_0x6c = true;
    s_desc.field_0x6d = true;
    s_desc.field_0x4c = 1.0f;
    self->loop_sound = fn_7100d7c374(self->entity, &s_desc, &base::global::CStrId::Empty(), false, true, true);
}
