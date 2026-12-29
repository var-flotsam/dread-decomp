// sound::SGUISoundEventsSelector's unit: forgets the playing event whose sound is the given one, moving
// the last entry into its place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundSlot.h"
#include "game/sound/UnkSoundMap.h"

struct UnkPlayingEvents_lfcabdc;

void fn_7100fcabdc(UnkPlayingEvents_lfcabdc* events, UnkSound* sound) {
    auto* self = reinterpret_cast<UnkSoundMap*>(events);
    if (!sound)
        return;
    for (auto it = self->begin(); it != self->end(); ++it) {
        if ((*it).sound.Get() == sound) {
            self->Remove(self->keys[static_cast<u32>(it.entry - self->entries)]);
            return;
        }
    }
}
