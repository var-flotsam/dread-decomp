// UnkTU2626: stops every sound handle in the list that refers to a sound, then empties the list.
// Names and layouts are placeholders.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "types.h"

struct UnkSoundList_lfcd710 {
    u8 pad_0x0[0x10];
    base::snd::SoundHandle* handles;
    u8 pad_0x18[8];
    u32 count;
};

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

void fn_7100fcd710(void* list) {
    UnkSoundList_lfcd710* self = static_cast<UnkSoundList_lfcd710*>(list);
    if (self->count != 0) {
        for (base::snd::SoundHandle *it = self->handles, *end = it + self->count; it != end; ++it) {
            base::snd::SoundHandle sound = *it;
            if (sound.Get() != g_unk_7108b6c460.Get())
                fn_7100105034(sound.Get());
        }
    }
    self->count = 0;
}
