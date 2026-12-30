// Unit 2177: finds, after a given index, the first free target of a list whose world is a path (kind 4)
// and whose position lies on an edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkHitArray_7100c71894.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "types.h"

using base::math::CVector2D;

struct UnkTargetList_lc71894;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100c71894(UnkNoArg, const UnkSegment2D* edge, UnkNoArg, u32 start, UnkTargetList_lc71894* targets,
                   u32* out) {
    auto* list = reinterpret_cast<UnkHitArray_7100c71894*>(targets);
    u32 count = list->count;
    for (u32 i = start + 1; i < count; ++i) {
        if (!list->At(i).field_0x48) {
            UnkShape_ee29a0* world = list->At(i).object->collider->shape;
            if ((world != nullptr) & (world->Kind() == 4)) {
                CVector2D point;
                fn_710007b430(&point, &list->At(i).words.point);
                if (fn_7100125c64(edge, &point, true, 0.01f)) {
                    *out = i;
                    return true;
                }
            }
        }
    }
    return false;
}
