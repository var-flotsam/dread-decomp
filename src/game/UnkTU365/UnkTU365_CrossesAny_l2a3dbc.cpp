// Unit 365: whether an edge crosses any edge of a list somewhere other than at their ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

struct UnkEdgeCursor_b0228;
struct UnkOwner_2a3dbc;

UnkSegment2D fn_7100289128(UnkEdgeCursor_b0228* self);

// A list node: the edge cursor it holds, then the next node.
struct UnkEdgeNode_2a3dbc {
    u8 cursor[0x30];
    UnkEdgeNode_2a3dbc* next;  // 0x30

    UnkEdgeCursor_b0228* Cursor() { return reinterpret_cast<UnkEdgeCursor_b0228*>(cursor); }
};

struct UnkEdgeList_2a3dbc {
    u8 pad_0x0[0x10];
    UnkEdgeNode_2a3dbc* head;  // 0x10
};

// Whether `a` lies within one unit of `b` on both axes.
inline bool IsNear_l2a3dbc(const CVector2D& a, const CVector2D& b) {
    return a.x + 1.0f >= b.x && a.x - 1.0f <= b.x && a.y + 1.0f >= b.y && a.y - 1.0f <= b.y;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71002a3dbc(UnkOwner_2a3dbc* self, UnkEdgeCursor_b0228* edge, UnkEdgeList_2a3dbc* list) {
    for (UnkEdgeNode_2a3dbc* node = list->head; node != nullptr; node = node->next) {
        UnkSegment2D other = fn_7100289128(node->Cursor());
        UnkSegment2D seg = fn_7100289128(edge);
        if (IsNear_l2a3dbc(seg.start, other.start) || IsNear_l2a3dbc(seg.start, other.end) ||
            IsNear_l2a3dbc(seg.end, other.start) || IsNear_l2a3dbc(seg.end, other.end))
            continue;
        UnkContact2D contact = {};
        if (!fn_710012be70(&seg, &other, reinterpret_cast<UnkContact_710012be70*>(&contact), false, 0.0f))
            continue;
        CVector2D point;
        fn_710007b430(&point, &contact.point);
        if (!IsNear_l2a3dbc(point, seg.start) && !IsNear_l2a3dbc(point, seg.end))
            return true;
    }
    return false;
}
