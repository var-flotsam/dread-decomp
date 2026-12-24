// CBlackboard: copies `other`'s sections into this blackboard, replacing a section of the same key
// (when only changed sections are copied, a section already here is replaced only when changed).
// Inferred names, layouts and comments are unchecked unless marked.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkTU1648.h"
#include "types.h"

using base::global::CStrId;

// What a section's field_0x10 points to: it is told when the section changes.
struct UnkSectionOwner {
    u8 pad_0x0[0x60];
    bool changed;
};

static inline UnkSectionArray_b0026* Sections(CBlackboard* self) {
    return reinterpret_cast<UnkSectionArray_b0026*>(&self->sections);
}

// Removes the section at `slot` (vtable slot 0x30, not declared in CBlackboard).
static inline void EraseSection(CBlackboard* self, CBlackboard::CSection** slot) {
    if (slot != Sections(self)->End()) {
        typedef void (*EraseFn)(CBlackboard*, CBlackboard::CSection**);
        (*reinterpret_cast<EraseFn**>(self))[0x30 / 8](self, slot);
    }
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

static inline void MarkChanged(CBlackboard::CSection* section) {
    section->data.field_0x38 = true;
    if (section->field_0x10)
        static_cast<UnkSectionOwner*>(section->field_0x10)->changed = true;
}

bool fn_7101046e78(CBlackboard* self, CBlackboard* other, bool onlyChanged, bool keepExisting) {
    if (!other || !other->count)
        return false;
    CBlackboard::CSection** end = &other->sections[other->count];
    for (CBlackboard::CSection** it = other->sections; end != it; ++it) {
        CBlackboard::CSection* section = *it;
        CStrId key = other->ids[static_cast<u32>(it - other->sections)];
        CBlackboard::CSection** slot = Sections(self)->Find(key);
        bool added = (slot == Sections(self)->End()) & !keepExisting;
        // Only changed sections are copied, apart from those added here.
        if (added || !onlyChanged || section->data.field_0x38) {
            EraseSection(self, slot);
            CBlackboard::CSection* copy = CloneSection(self, section);
            self->vf_0x28(key, copy);
            MarkChanged(copy);
        }
    }
    return false;
}
