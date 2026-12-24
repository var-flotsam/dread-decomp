// Unit 1442: the edge of a 2D polygon next to edge `i`, the following one when `forward` and the previous
// one otherwise; past the end of an open polygon it is the degenerate segment at that end.
// Names and layouts are placeholders.
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkPolygon2D_l96e728.h"
#include "types.h"

using base::math::CVector2D;

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkSegment2D fn_710096e728(const UnkPolygon2D_l96e728* polygon, u32 i, bool forward) {
    bool open = !polygon->closed;
    if (!forward) {
        if (i == 0 && open) {
            UnkSegment2D first = polygon->Edge(0);
            return UnkSegment2D(first.start, first.start);
        }
        return polygon->Edge((i != 0 ? i : polygon->EdgeCount()) - 1);
    }
    if (open && i >= polygon->EdgeCount() - 1) {
        UnkSegment2D last = polygon->Edge(i);
        return UnkSegment2D(last.end, last.end);
    }
    u32 next = i == polygon->EdgeCount() - 1 ? 0 : i + 1;
    return polygon->Edge(next);
}
