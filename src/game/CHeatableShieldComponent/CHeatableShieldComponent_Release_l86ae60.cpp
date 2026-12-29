// CHeatableShieldComponent unit (unit 1322): releases the shield's four sets of lists, last first; each set
// clears the slots its first list points at, empties its lists and frees their arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListSet.h"
#include "types.h"

// The block src/game/CHeatableShieldComponent/CHeatableShieldComponent_Entries_ovb0080.cpp passes.
struct UnkHeatableExtra_b0080 {
    UnkListSet sets[4];
};

void fn_710086ae60(UnkHeatableExtra_b0080* self) {
    self->sets[3].Release();
    self->sets[2].Release();
    self->sets[1].Release();
    self->sets[0].Release();
}
