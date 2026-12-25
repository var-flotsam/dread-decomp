// CBreakableTileGroupComponent's unit (unit 1167): erases the 16-byte minimap tile state an index iterator names
// from its reflected vector, moving the later ones down one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflVectorErase.h"
#include "types.h"

struct UnkTileState_l75ed10 {
    u64 field_0x0;
    u64 field_0x8;
};

void fn_710075ed10(base::reflection::UnkReflVector<UnkTileState_l75ed10>* self, const u32* it) {
    base::reflection::UnkReflVectorErase(self, it);
}
