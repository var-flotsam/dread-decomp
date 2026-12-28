// CAudioComponent: a reset (fn_710071f574). Stops its sounds (fn_7100719064 with true, false, true,
// true), then clears the 32 bytes at +0x118.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAudioComponent.h"
#include "types.h"

struct UnkEntitySoundComponent;

struct UnkAudioComponent {
    u8 pad_0x0[0x118];
    s32 field_0x118[8];
};

void fn_710071f574(UnkAudioComponent* self) {
    fn_7100719064(reinterpret_cast<UnkEntitySoundComponent*>(self), true, false, true, true);
    for (s32& level : self->field_0x118)
        level = 0;
}
