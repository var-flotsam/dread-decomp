// CSubAreaManager::CTunableSubAreaManager unit (tools/tu_map.py unit 2577): fn_7100ee29a0 finds the last
// object of the manager's list at +0x930, other than `skipped`, whose flags have a bit of `mask`, whose
// polygons contain `point` and whose id names a sub-area that is not loaded.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObjBRefArray_7100ee29a0.h"
#include "game/UnkObjB_7100ee29a0.h"
#include "game/UnkObjB_b189.h"
#include "game/UnkTU2577.h"
#include "types.h"

static inline UnkObjB_b189* ObjectOf(const UnkObjBRef_7100ee29a0* node) {
    return node ? node->object : nullptr;
}

struct UnkSubAreaMgr_lee29a0 {
    u8 pad_0x0[0x930];
    UnkObjBRefArray_7100ee29a0* areas;  // 0x930
};

struct UnkSubArea_lee29a0 {
    u8 pad_0x0[0x105];
    bool loaded;  // 0x105
};

struct UnkAreaObject_lee29a0;
struct UnkNamedObject_lee29a0;

UnkAreaObject_lee29a0* fn_7100ee29a0(UnkSubAreaMgr_lee29a0* self, const base::math::CVector2D* point, u32 mask,
                                     const UnkNamedObject_lee29a0* skipped) {
    UnkObjB_7100ee29a0* best = nullptr;
    for (UnkObjBRef_7100ee29a0* node : *self->areas) {
        UnkObjB_b189* named = ObjectOf(node);
        auto* object = static_cast<UnkObjB_7100ee29a0*>(named);
        u32 flags = object->vf_0x58();
        if (named != reinterpret_cast<const UnkObjB_b189*>(skipped) && (flags & mask) && object->Contains(point)) {
            auto* area = reinterpret_cast<UnkSubArea_lee29a0*>(
                fn_7100ee2aa0(reinterpret_cast<UnkSubAreaMgr_lee2aa0*>(self), &object->field_0x20));
            if (area && !area->loaded)
                best = object;
        }
    }
    return reinterpret_cast<UnkAreaObject_lee29a0*>(best);
}
