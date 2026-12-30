// build-flags: debug-info
// sound::SGUISoundEventsSelector's unit: how well a selector's path of GUI objects fits a display object. The
// steps are taken from the last to the first, each matched by the object or the nearest of its parents, which
// the next step goes on from; a step gives one point, less a fifth for every parent it has to climb, and
// a step with no match makes the whole score zero.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <iterator>

#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;

// The display object, as far as this function uses it.
struct UnkScoredObject_lfc9210 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x118];
    UnkScoredObject_lfc9210* parent;  // 0x120
    u8 pad_0x128[8];
    CStrId name;  // 0x130
};
static_assert(__builtin_offsetof(UnkScoredObject_lfc9210, name) == 0x130, "layout");

struct UnkScoredTarget_lfc9210 {
    const CType* type;
    UnkScoredObject_lfc9210* object;
};

// A step of the path: the name of a class (kind 0) or of an object (kind 1).
struct UnkSelectorStep_lfc9210 {
    u32 kind;
    CStrId name;  // 0x8

    bool Matches(const UnkScoredObject_lfc9210* object) const {
        switch (kind) {
        case 0: {
            const u64 id = name.data->Key();
            const CType* type = reinterpret_cast<const CType*>(fn_71000a5118(g_unk_7101d4c8d0, &id));
            return type && fn_710009d50c(reinterpret_cast<const CType*>(object->refl_GetDynamicClass()), type);
        }
        case 1:
            return object->name == name;
        }
        return false;
    }
};

struct UnkSelectorPath_lfc9210 {
    u8 pad_0x0[0xd0];
    UnkSelectorStep_lfc9210* steps;
    u32 step_count;
};

using StepsFromLast = std::reverse_iterator<const UnkSelectorStep_lfc9210*>;

f32 fn_7100fc9210(UnkSelectorPath_lfc9210* self, UnkScoredTarget_lfc9210* target) {
    const CType* type = target->type;
    if (!type || !fn_710009d50c(type, reinterpret_cast<const CType*>(fn_71011c3868())))
        return 0.0f;
    const UnkScoredObject_lfc9210* object = target->object;
    f32 score = 1.0f;
    for (StepsFromLast it(self->steps + self->step_count); it != StepsFromLast(self->steps) && object; ++it) {
        const UnkSelectorStep_lfc9210& step = *it;
        for (f32 share = 1.0f; object; share *= 0.8f, object = object->parent) {
            if (step.Matches(object)) {
                score += share;
                break;
            }
        }
    }
    return object ? score : 0.0f;
}
