// Unit 2177: finds, after a given index, the first free target of a list whose world is a path pool (kind
// 0x10), whose handle gives a wanted path and whose position lies on an edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkHitArray_7100c71894.h"
#include "game/UnkTU109.h"
#include "game/logic/collision/UnkPolygonShape_ee29a0.h"
#include "types.h"

using base::math::CVector2D;

struct UnkTargetList_lc7221c;

static inline UnkPool_0x48* PathsOf(UnkShape_ee29a0* world) {
    return reinterpret_cast<UnkPool_0x48*>(&static_cast<UnkPolygonShape_ee29a0*>(world)->field_0xa8);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100c7221c(void* self, const UnkSegment2D* edge, UnkStruct_0x48* path, u32 start,
                   UnkTargetList_lc7221c* targets, u32* out) {
    auto* list = reinterpret_cast<UnkHitArray_7100c71894*>(targets);
    u32 count = list->count;
    for (u32 i = start + 1; i < count; ++i) {
        if (!list->At(i).field_0x48) {
            UnkShape_ee29a0* world = list->At(i).object->collider->shape;
            if ((world != nullptr) & (world->Kind() == 0x10)) {
                if (list->At(i).words.flags & 1) {
                    UnkStruct_0x48* target_path = ResolveHandleToPoolSlot(PathsOf(world), list->At(i).id);
                    CVector2D point;
                    fn_710007b430(&point, &list->At(i).words.point);
                    bool on_edge = fn_7100125c64(edge, &point, true, 0.01f);
                    if (target_path == path && on_edge) {
                        *out = i;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
