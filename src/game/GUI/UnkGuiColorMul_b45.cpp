// From unit 2746 of tools/tu_map.py: the component-wise product of two GUI colours (returned in
// s0-s3), as src/game/UnkGuiItemState.cpp declares and uses it.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkGuiColor.h"
#include "types.h"

UnkGuiColor fn_71011c1740(const UnkGuiColor* a, const UnkGuiColor* b) {
    return {a->r * b->r, a->g * b->g, a->b * b->b, a->a * b->a};
}
