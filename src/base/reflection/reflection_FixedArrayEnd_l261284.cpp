// Unit 346 (base::reflection): End of a reflected fixed array of three 0xc8-byte values, as an
// iterator.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkFixedIter_l2611bc.h"

struct UnkFixedIter_l261284;
struct UnkFixedValues_l261284;

void fn_7100261284(UnkFixedValues_l261284* array, UnkFixedIter_l261284* out) {
    auto* self = reinterpret_cast<UnkFixedValues_l2611bc*>(array);
    *reinterpret_cast<UnkFixedIter_l2611bc*>(out) = UnkFixedIter_l2611bc(3, self->values + 3);
}
