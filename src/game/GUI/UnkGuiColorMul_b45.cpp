// From unit 2746 of tools/tu_map.py: the component-wise product of two GUI colours (returned in
// s0-s3), as src/game/UnkGuiItemState.cpp declares and uses it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiColor.h"
#include "types.h"

UnkGuiColor fn_71011c1740(const UnkGuiColor* a, const UnkGuiColor* b) {
    return {a->r * b->r, a->g * b->g, a->b * b->b, a->a * b->a};
}
