// CPositionalSoundComponent unit: resets whichever of the two sound handles refers to the given object.
// Names and layouts are placeholders.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"

using base::snd::SoundHandle;
using base::snd::SoundSlot;

struct UnkPositionalSoundBase {
    u8 pad_0x0[0x88];
    SoundHandle handle_a;
    SoundHandle handle_b;
};

static inline bool HandleRefers(const SoundHandle& h, void* object) {
    SoundSlot* slot = h.ref;
    if (slot != nullptr && slot->serial == h.serial && h.serial != -1) {
        void* held = slot->object;
        if (held != nullptr)
            return held == object;
    }
    return false;
}

void fn_710114ccd0(u8* self, void* object) {
    if (object == nullptr)
        return;
    UnkPositionalSoundBase* base = (UnkPositionalSoundBase*)(self - 0x40);
    // keeps the owner-base address computed once, as the original does
    asm("" : "+r"(base));
    SoundHandle* hit;
    if (HandleRefers(base->handle_a, object))
        hit = &base->handle_a;
    else if (HandleRefers(base->handle_b, object))
        hit = &base->handle_b;
    else
        return;
    *hit = g_unk_7108b6c460;
}
