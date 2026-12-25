// UnkTU2626: removes the entry of a sound from a list of sound handles with a parallel array of values
// (swap with the last entry).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundSlot.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

static inline UnkSound* GetSound_lfce47c(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->ref->serial == handle->serial && handle->serial != -1)
        return handle->ref->object;
    return nullptr;
}

struct UnkSoundList_lfce47c {
    u8 pad_0x0[8];
    base::snd::SoundHandle* handles;
    void** values;
    u32 count;

    void Remove(UnkSound* sound);
};
static_assert(__builtin_offsetof(UnkSoundList_lfce47c, count) == 0x18, "layout");

void UnkSoundList_lfce47c::Remove(UnkSound* sound) {
    if (!sound || !count)
        return;
    base::snd::SoundHandle* end = handles + count;
    base::snd::SoundHandle* found = end;
    for (base::snd::SoundHandle* handle = handles; handle != end; handle++) {
        if (GetSound_lfce47c(handle) == sound) {
            found = handle;
            break;
        }
    }
    if (found == end)
        return;
    void* value = values[(u32)(found - handles)];
    base::snd::SoundHandle* slot = handles;
    u64 i = 0;
    for (; i != count; i++, slot++) {
        if (values[i] == value)
            break;
    }
    if (i == count)
        return;
    u32 last = count - 1;
    if (last == i) {
        count = i;
        return;
    }
    *slot = handles[last];
    values[i] = values[count - 1];
    count--;
}

void fn_7100fce47c(UnkSoundList_lfce47c* self, UnkSound* sound) {
    self->Remove(sound);
}
