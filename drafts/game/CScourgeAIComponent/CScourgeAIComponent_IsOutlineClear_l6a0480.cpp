// CScourgeAIComponent's unit (tools/tu_map.py unit 1035): builds a polygon-collection shape from `outline` and
// reports whether the collision tree finds nothing overlapping it under the owner's collision mask.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

// Whether nothing in `tree` that the owner collides with overlaps the shape; `untested` without a tree or a collider.
static inline bool IsShapeClear_l6a0480(UnkScourgeAI_l6a0480* self, UnkTree* tree, UnkPolyShape_l6a0480* shape,
                                        bool untested) {
    if (!tree)
        return untested;
    UnkScourgeCollider_l6a0480* collider = self->owner->collider;
    if (!collider)
        return untested;
    return !QueryCollisionTreeForTransformedShapeOverlaps(tree, collider->mask, reinterpret_cast<UnkShape*>(shape->data),
                                                          reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), nullptr, 0);
}

// CLEANUP(steering): barrier: keeps the tree's null test on the path without a collision system
bool fn_71006a0480(UnkScourgeAI_l6a0480* self, UnkTileOutline* outline, s32) {
    UnkPolyShape_l6a0480 shape;
    fn_7100d62d40(reinterpret_cast<UnkTileOutlines*>(shape.data), outline);
    UnkGameManagerSub_0x608* scene = g_unk_7101d47310->field_0x608;
    UnkTree* tree = scene ? static_cast<UnkTree*>(scene->field_0x820) : nullptr;
    bool untested = false;
    // Barrier: keeps the null test of the tree after the two paths join, with the default answer already set.
    asm("" : "+r"(tree) : "r"(untested));
    return IsShapeClear_l6a0480(self, tree, &shape, untested);
}
