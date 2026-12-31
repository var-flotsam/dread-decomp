// sound::SGUISoundEventsSelector's unit: clears a sound list, dropping its counted resource and
// stopping the sounds and rumbles its entries still hold.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/UnkTU50.h"
#include "game/sound/UnkSoundMap.h"
#include "types.h"

struct UnkRumbleEffect_l073f48;

struct UnkSoundList_lfca47c {
    UnkSoundMap sounds;
    u8 pad_0x28[0x10];
    base::core::CAsset* resource;  // 0x38
};
static_assert(__builtin_offsetof(UnkSoundList_lfca47c, resource) == 0x38, "layout");

void fn_7100fca47c(UnkSoundList_lfca47c* self) {
    if (base::core::CAsset* resource = self->resource) {
        if (--resource->ref_count == 0)
            fn_710001737c(resource);
        self->resource = nullptr;
    }
    for (UnkSoundMapEntry entry : self->sounds) {
        if (void* sound = entry.sound.Get())
            fn_7100105034(sound);
        if (void* rumble = entry.rumble.Get())
            fn_7100071e9c(static_cast<UnkRumbleEffect_l073f48*>(rumble));
    }
    self->sounds.count = 0;
}
