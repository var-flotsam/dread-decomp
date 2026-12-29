// Unit 2647 (sound::CAudioPreset): End of a reflected array of sixteen 0x50-byte values, as an iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIndexedPointer_710103c9e8.h"
#include "types.h"

struct UnkPresetValues_l03cab0 {
    UnkBlock_71010396a8 values[16];
};

// The iterator as the signature names it.
struct UnkPresetIter_l03cab0;

void fn_710103cab0(UnkPresetValues_l03cab0* self, UnkPresetIter_l03cab0* out) {
    *reinterpret_cast<UnkIndexedPointer_710103c9e8*>(out) = UnkIndexedPointer_710103c9e8(16, self->values + 16);
}
