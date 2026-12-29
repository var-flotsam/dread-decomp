// CPositionalSoundComponent's unit: the component's sound listener (its base at +0x40) empties the first of the two
// sound handles (+0x88, +0x98) that still refers to a finished sound, as fn_710114cc50 does through the component
// itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkTU101.h"
#include "types.h"

struct UnkSoundListener_l14ccd0 {
    void** vtable;
};

struct UnkPositionalSound_l14ccd0 {
    u8 pad_0x0[0x40];
    UnkSoundListener_l14ccd0 listener;  // 0x40
    u8 pad_0x48[0x40];
    base::snd::SoundHandle handles[2];  // 0x88
};

// The sound `handle` is on, or null once it is gone.
static inline UnkSound* GetSound_l14ccd0(const base::snd::SoundHandle* handle) {
    if (handle->ref && handle->ref->serial == handle->serial && handle->serial != -1)
        return handle->ref->object;
    return nullptr;
}

// Empties the handle whose sound is `sound`.
static inline void Forget_l14ccd0(UnkPositionalSound_l14ccd0* self, UnkSound* sound) {
    if (!sound)
        return;
    for (int i = 0; i < 2; ++i) {
        UnkSound* current = GetSound_l14ccd0(&self->handles[i]);
        if (current && current == sound) {
            self->handles[i] = g_unk_7108b6c460;
            return;
        }
    }
}

// The component a listener is part of.
static inline UnkPositionalSound_l14ccd0* ComponentOf_l14ccd0(UnkSoundListener_l14ccd0* listener) {
    return reinterpret_cast<UnkPositionalSound_l14ccd0*>(reinterpret_cast<u64>(listener) -
                                                         __builtin_offsetof(UnkPositionalSound_l14ccd0, listener));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710114ccd0(UnkSoundListener_l14ccd0* listener, UnkSound* sound) {
    Forget_l14ccd0(ComponentOf_l14ccd0(listener), sound);
}
