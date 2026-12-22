// CScourgeAIComponent's unit (1035): builds a polygon-collection shape from `outline` and reports whether
// the collision tree finds nothing overlapping it under the owner's collision mask.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

struct UnkScourgeCollider_l6a0480 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkScourgeOwner_l6a0480 {
    u8 pad_0x0[0x218];
    UnkScourgeCollider_l6a0480* collider;  // 0x218
};

struct UnkScourgeAI_l6a0480 {
    u8 pad_0x0[0x30];
    UnkScourgeOwner_l6a0480* owner;  // 0x30
};

// A POLYCOLLECTION2D shape on the stack.
struct UnkPolyShape_l6a0480 {
    alignas(8) u8 data[0x120];

    UnkPolyShape_l6a0480() { fn_7100d62b04(data); }
    ~UnkPolyShape_l6a0480() { fn_7100d62bd8(data); }
};

static inline UnkTree* CollisionTree() {
    UnkTree* tree = nullptr;
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    if (sub != nullptr)
        tree = static_cast<UnkTree*>(sub->field_0x820);
    return tree;
}

// CLEANUP(steering): barrier: keeps the tree's null test on the path without a collision system
bool fn_71006a0480(UnkScourgeAI_l6a0480* self, UnkTileOutline* outline) {
    UnkPolyShape_l6a0480 shape;
    fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(shape.data), outline);
    UnkTree* tree = CollisionTree();
    bool clear = false;
    // Barrier: keeps the null test of the tree after the two paths join, with the flag already set.
    asm("" : "+r"(tree), "+r"(clear));
    if (tree) {
        if (UnkScourgeCollider_l6a0480* collider = self->owner->collider) {
            bool hit = QueryCollisionTreeForTransformedShapeOverlaps(tree, collider->mask, reinterpret_cast<UnkShape*>(shape.data),
                                                                     reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), nullptr, 0);
            clear = !hit;
        }
    }
    return clear;
}
