// CBlackboard: copies `other`'s sections into this blackboard, replacing those of the same key. `onlyFlagged` leaves
// out the ones whose flag at +0x38 of the data is clear, except those missing here; with `alsoMissing` those too.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkTU1648.h"
#include "types.h"

using base::global::CStrId;

struct UnkSectionLink_l046e78 {
    u8 pad_0x0[0x60];
    bool field_0x60;
};

static inline UnkSectionArray_b0026* Sections(CBlackboard* self) {
    return reinterpret_cast<UnkSectionArray_b0026*>(&self->sections);
}

static inline void EraseSection(CBlackboard* self, CBlackboard::CSection** slot) {
    typedef void (*EraseFn)(CBlackboard*, CBlackboard::CSection**);
    (*reinterpret_cast<EraseFn**>(self))[0x30 / 8](self, slot);
}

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

static inline void SetFlags(CBlackboard::CSection* section) {
    section->data.field_0x38 = true;
    if (section->field_0x10)
        static_cast<UnkSectionLink_l046e78*>(section->field_0x10)->field_0x60 = true;
}

bool fn_7101046e78(CBlackboard* self, CBlackboard* other, bool onlyFlagged, bool alsoMissing) {
    if (!other || !other->count)
        return false;
    CBlackboard::CSection** end = &other->sections[other->count];
    for (CBlackboard::CSection** it = other->sections; end != it; ++it) {
        CBlackboard::CSection* section = *it;
        CStrId key = other->ids[static_cast<u32>(it - other->sections)];
        CBlackboard::CSection** slot = Sections(self)->Find(key);
        const bool found = slot != Sections(self)->End();
        if ((!found && !alsoMissing) || !onlyFlagged || section->data.field_0x38) {
            if (found)
                EraseSection(self, slot);
            CBlackboard::CSection* copy = CloneSection(self, section);
            self->vf_0x28(key, copy);
            SetFlags(copy);
        }
    }
    return false;
}
