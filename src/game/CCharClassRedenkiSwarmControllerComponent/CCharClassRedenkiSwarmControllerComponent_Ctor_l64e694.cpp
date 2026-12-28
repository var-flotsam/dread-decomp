// CCharClassRedenkiSwarmControllerComponent's constructor (tools/tu_map.py unit 976): the base, the vtable, the
// twelve sound paths (four events, each for a small, a medium and a large group) as empty strings, and the array of
// links to the assets they name. The struct is a placeholder.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAssetLink.h"
#include "base/global/CRntString.h"
#include "game/UnkTU57.h"
#include "types.h"

void fn_7100732834(void* self);  // CCharClassSwarmControllerComponent's constructor
extern void* g_unk_7101a5ae60[];

// The sounds are a small, a medium and a large group's for each event: combat, preparation, the start of a charge
// and the collision with a wall (reflected/CCharClassRedenkiSwarmControllerComponent.h).
struct UnkRedenkiSwarmClass_l64e694 {
    static constexpr u32 kSounds = 4 * 3;

    void** vtable;
    u8 pad_0x8[0x4c0];
    base::global::CRntString sound_paths[kSounds];  // 0x4c8
    base::core::CAssetLink sounds[kSounds];         // 0x708
};
static_assert(__builtin_offsetof(UnkRedenkiSwarmClass_l64e694, sound_paths) == 0x4c8, "sound_paths");
static_assert(__builtin_offsetof(UnkRedenkiSwarmClass_l64e694, sounds) == 0x708, "sounds");

void fn_710064e694(UnkRedenkiSwarmClass_l64e694* self) {
    fn_7100732834(self);
    self->vtable = g_unk_7101a5ae60 + 2;
    for (base::global::CRntString& path : self->sound_paths)
        fn_710007e6c4(&path);
    for (base::core::CAssetLink& sound : self->sounds)
        new (&sound) base::core::CAssetLink();
}
