// CBlackboard's unit (tools/tu_map.py unit 2653). fn_71010482d4: removes the section in `slot`: from
// its group's sections first, then destroys it and removes it from the blackboard's own arrays,
// returning the slot that follows.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "types.h"

using base::global::CStrId;

void fn_7101048420(CBlackboard::CSection* self);

// The group a section belongs to (its field_0x10): the sections it holds at +0x38.
struct UnkSectionGroup_l0482d4 {
    u8 pad_0x0[0x38];
    UnkSectionArray_b0026 sections;  // 0x38
};

// A section the blackboard owns: deleted when it is let go.
struct UnkOwnedSection_l0482d4 {
    CBlackboard::CSection* section;

    void Delete() {
        if (CBlackboard::CSection* owned = section) {
            fn_7101048420(owned);
            operator delete(owned);
            section = nullptr;
        }
    }
};

// The blackboard's own sections, which it owns.
using UnkOwnedSections_l0482d4 = base::global::CRntSmallDictionary<CStrId, UnkOwnedSection_l0482d4>;

CBlackboard::CSection** fn_71010482d4(CBlackboard* self, CBlackboard::CSection** slot) {
    auto* sections = reinterpret_cast<UnkOwnedSections_l0482d4*>(&self->sections);
    auto* owned = reinterpret_cast<UnkOwnedSection_l0482d4*>(slot);
    CBlackboard::CSection** next = &sections->End()->section;
    if (owned != sections->End()) {
        CStrId key(self->ids[static_cast<u32>(owned - sections->values)]);
        if (auto* group = static_cast<UnkSectionGroup_l0482d4*>(owned->section->field_0x10)) {
            CBlackboard::CSection** found = group->sections.Find(key);
            if (found != group->sections.End())
                fn_7101048588(&group->sections, found);
        }
        owned->Delete();
        next = fn_7101048588(reinterpret_cast<UnkSectionArray_b0026*>(sections), slot);
    }
    return next;
}
