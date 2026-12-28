// Unit 2647 (sound::CAudioPreset): replaces one preset of an array of presets with an empty one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU2647.h"
#include "types.h"

void* fn_710103a414(void*, const void*);

namespace {

struct UnkPresetSlot_l03c338 {
    base::global::CRntVector<base::global::CFilePathStrId> first{0xf};
    base::global::CRntVector<base::global::CFilePathStrId> second{0xf};

    ~UnkPresetSlot_l03c338() { fn_71010396a8(reinterpret_cast<char*>(this)); }
};

}  // namespace

struct UnkPresetSlots_l03c338;

void fn_710103c338(UnkPresetSlots_l03c338* self, const u32* index) {
    UnkPresetSlot_l03c338* slots = reinterpret_cast<UnkPresetSlot_l03c338*>(self);
    const u32 slot = static_cast<u32>(&slots[*index] - slots);
    UnkPresetSlot_l03c338 empty = UnkPresetSlot_l03c338();
    fn_710103a414(&slots[slot], &empty);
}
