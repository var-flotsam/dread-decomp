// CCharClassRodomithonXAIComponent's unit (unit 987): erases the 16-byte fire pillar config an index iterator
// names from its reflected vector, moving the later ones down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflVectorErase.h"
#include "types.h"

struct UnkEntry_l667c84 {
    u64 field_0x0;
    u64 field_0x8;
};

void fn_7100667c84(base::reflection::UnkReflVector<UnkEntry_l667c84>* self, const u32* it) {
    base::reflection::UnkReflVectorErase(self, it);
}
