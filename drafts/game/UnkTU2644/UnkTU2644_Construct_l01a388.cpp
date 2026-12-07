// Unit 2644 (sound::CMusicVolumeOverride tunable): constructs the tunable in place: zeroed, the base
// tunable constructor, its vtable, every volume override set to -1 (unset), then the post-construction
// virtual call (slot 3). Names and layouts are placeholders.
#include <string.h>

#include "game/UnkTUProperty.h"
#include "types.h"

extern void* g_unk_7101cac548[];

struct UnkMusicVolumeTunable {
    void** vtable;
    u8 pad_0x8[0x1c];
    f32 volumes[73];
};
static_assert(sizeof(UnkMusicVolumeTunable) == 0x148, "size");

void fn_710101a388(UnkMusicVolumeTunable* self) {
    memset(self, 0, sizeof(UnkMusicVolumeTunable));
    fn_7100136ecc(reinterpret_cast<UnkTunable*>(self));
    self->vtable = g_unk_7101cac548 + 2;
    for (int i = 0; i < 73; i++)
        self->volumes[i] = -1.0f;
    reinterpret_cast<void (*)(UnkMusicVolumeTunable*)>(self->vtable[3])(self);
}
