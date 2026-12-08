// sound::SGUISoundEventsSelector's unit: stops the sounds a list's entries still hold, empties the
// list and hands it on to fn_7100fc9990. Names and layouts are placeholders.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkHandle.h"
#include "game/UnkHandleTarget.h"
#include "game/UnkTU101.h"
#include "game/UnkTU50.h"
#include "types.h"

struct UnkSoundEntry_lfc9808 {
    base::snd::SoundHandle sound;
    UnkHandle rumble;
};

struct UnkSoundList_lfc9808 {
    u8 pad_0x0[0x10];
    UnkSoundEntry_lfc9808* entries;
    u8 pad_0x18[8];
    u32 count;
};

struct UnkStateSink;  // The owner of the GUI's sound selector; its sound list is viewed as above.

void fn_7100fc9990(UnkStateSink* sink);

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

inline void* TargetOf(const UnkHandle& h) {
    if (h.target && h.target->field_0x8 == h.serial && h.serial != ~0ull)
        return h.target->field_0x0;
    return nullptr;
}

void fn_7100fc9808(UnkStateSink* sink) {
    UnkSoundList_lfc9808* self = reinterpret_cast<UnkSoundList_lfc9808*>(sink);
    if (self->count != 0) {
        for (UnkSoundEntry_lfc9808 *it = self->entries, *end = it + self->count; it != end; ++it) {
            base::snd::SoundHandle sound = it->sound;
            UnkHandle rumble = it->rumble;
            if (sound.Get() != g_unk_7108b6c460.Get())
                fn_7100105034(sound.Get());
            // The original stops the entry's sound again here, not the rumble.
            if (TargetOf(rumble) != TargetOf(g_unk_7101d586c0))
                fn_7100105034(sound.Get());
        }
    }
    self->count = 0;
    fn_7100fc9990(sink);
}
