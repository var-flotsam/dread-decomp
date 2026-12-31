// CBlackboard's unit: copies another blackboard's sections into this one (after clearing it), each
// section a new copy added under the other's key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkPtrIter.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkTU1648.h"
#include "types.h"

using base::global::CStrId;

static inline CBlackboard::CSection* CloneSection(CBlackboard* self, const CBlackboard::CSection* source) {
    CBlackboard::CSection* copy =
        static_cast<CBlackboard::CSection*>(AllocateObject(sizeof(CBlackboard::CSection), 0x15));
    new (&copy->key) CStrId(source->key);
    copy->blackboard = self;
    copy->field_0x10 = nullptr;
    fn_7100af0030(&copy->data, &source->data);
    copy->data.field_0x38 = source->data.field_0x38;
    return copy;
}

bool fn_7101047068(CBlackboard* self, CBlackboard* other) {
    using SlotIter = base::UnkPtrIter<CBlackboard::CSection*>;
    self->vf_0x18();
    if (!other)
        return false;
    for (SlotIter it{other->sections}, end{other->sections + other->count}; it != end; ++it) {
        const CBlackboard::CSection* source = *it;
        if (!source)
            continue;
        CBlackboard::CSection* copy = CloneSection(self, source);
        const u32 index = it - SlotIter{other->sections};
        self->vf_0x28(other->ids[index], copy);
    }
    return false;
}
