// Unit 2647 (sound::CAudioPreset): Begin of a reflected array of 0x50-byte values, as an iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkIndexedPointer_710103c9e8.h"
#include "types.h"

// The value and the iterator as the signature names them.
struct UnkPresetValue_l03c9e8;
struct UnkPresetIter_l03c9e8;

void fn_710103c9e8(UnkPresetValue_l03c9e8* values, UnkPresetIter_l03c9e8* out) {
    *reinterpret_cast<UnkIndexedPointer_710103c9e8*>(out) =
        UnkIndexedPointer_710103c9e8(0, reinterpret_cast<UnkBlock_71010396a8*>(values));
}
