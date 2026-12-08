// CBlackboard: copies `other`'s sections into this blackboard, replacing a section of the same key
// (when only changed sections are copied, a section already here is replaced only when changed).
// Names and layouts are placeholders.
#include <new>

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

// Removes the section at `slot` (vtable slot 0x30, not declared in CBlackboard).
static inline void EraseSection(CBlackboard* self, CBlackboard::CSection** slot) {
    typedef void (*EraseFn)(CBlackboard*, CBlackboard::CSection**);
    (*reinterpret_cast<EraseFn**>(self))[0x30 / 8](self, slot);
}

bool fn_7101046e78(CBlackboard* self, CBlackboard* other, bool onlyChanged, bool keepExisting) {
    if (!other || !other->count)
        return false;
    CBlackboard::CSection** end = &other->sections[other->count];
    for (CBlackboard::CSection** it = other->sections; it != end; ++it) {
        CBlackboard::CSection* section = *it;
        CStrId key = other->ids[(u32)(it - other->sections)];
        CBlackboard::CSection** slot = UnkBlackboardFindSlot(self, key);
        bool missing = slot == &self->sections[self->count];
        bool added = missing & !keepExisting;
        // Only changed sections are copied, apart from those added here.
        bool skip = !added & onlyChanged & !section->data.field_0x38;
        if (!skip) {
            if (!missing)
                EraseSection(self, slot);
            CBlackboard::CSection* copy =
                static_cast<CBlackboard::CSection*>(AllocateObject(sizeof(CBlackboard::CSection), 0x15));
            new (&copy->key) CStrId(section->key);
            copy->blackboard = self;
            copy->field_0x10 = nullptr;
            fn_7100af0030(&copy->data, &section->data);
            copy->data.field_0x38 = section->data.field_0x38;
            self->vf_0x28(key, copy);
            copy->data.field_0x38 = true;
            if (copy->field_0x10)
                static_cast<UnkSectionOwner*>(copy->field_0x10)->changed = true;
        }
    }
    return false;
}
