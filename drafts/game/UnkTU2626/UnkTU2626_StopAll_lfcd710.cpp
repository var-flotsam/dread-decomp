// UnkTU2626: stops every sound handle in the list that refers to a sound, then empties the list.
// Names and layouts are placeholders.
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

static inline UnkSound* GetSound_lfcd710(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->ref->serial == handle->serial && handle->serial != -1)
        return handle->ref->object;
    return nullptr;
}

static inline UnkSound* GetSoundCopy_lfcd710(base::snd::SoundHandle handle) {
    if (handle.ref && handle.serial != -1 && handle.ref->serial == handle.serial)
        return handle.ref->object;
    return nullptr;
}

struct UnkSoundList_lfcd710 {
    u8 pad_0x0[0x10];
    base::snd::SoundHandle* handles;
    u8 pad_0x18[8];
    u32 count;
};
static_assert(__builtin_offsetof(UnkSoundList_lfcd710, count) == 0x20, "layout");

void fn_7100fcd710(UnkSoundList_lfcd710* self) {
    base::snd::SoundHandle* end = self->handles + self->count;
    for (base::snd::SoundHandle* handle = self->handles; handle != end; handle++) {
        base::snd::SoundHandle current = *handle;
        if (GetSoundCopy_lfcd710(current) != GetSound_lfcd710(&g_unk_7108b6c460))
            fn_7100105034(GetSoundCopy_lfcd710(current));
    }
    self->count = 0;
}
