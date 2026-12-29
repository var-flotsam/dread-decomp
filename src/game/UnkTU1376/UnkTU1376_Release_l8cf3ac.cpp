// CDoorLifeComponent's unit (tools/tu_map.py unit 1376; the name is a hint): releases four sets of lists,
// last first; each set clears the slots its first list points at, empties its lists and frees their arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkListSet.h"
#include "types.h"

struct UnkListSets_l8cf3ac {
    UnkListSet sets[4];
};

void fn_71008cf3ac(UnkListSets_l8cf3ac* self) {
    self->sets[3].Release();
    self->sets[2].Release();
    self->sets[1].Release();
    self->sets[0].Release();
}
