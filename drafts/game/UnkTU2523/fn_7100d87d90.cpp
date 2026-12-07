// UnkTU2523 (CEntity): builds a slot (an id, a callback set and a kind) from a source that is either another
// slot (kind 1) or a pair of pointers to the id and the set (kind 2); any other kind leaves it empty.
// Names and layouts are placeholders.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/UnkRefHandle.h"
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CDemolitionBlockComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkOwnedSet_ld87d90 {
    virtual ~UnkOwnedSet_ld87d90();
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                       // 0x30
    base::UnkRefHandle owner;        // 0x38

    // Makes this (just constructed) a copy of `other`.
    void CopyFrom(const UnkOwnedSet_ld87d90& other) {
        state = 0;
        *reinterpret_cast<char**>(this) = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        owner.ptr = nullptr;
        if (base::UnkRefCounted* p = other.owner.ptr) {
            ++p->ref_count;
            if (base::UnkRefCounted* old = owner.ptr) {
                if (--old->ref_count == 0)
                    delete old;
            }
            owner.ptr = p;
        }
        state = other.state;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
};
static_assert(sizeof(UnkOwnedSet_ld87d90) == 0x40, "layout");

struct UnkSlot_ld87d90 {
    u32 id;
    UnkOwnedSet_ld87d90 set;  // 0x8
    u32 kind;                 // 0x48
};

struct UnkSlotRefs_ld87d90 {
    const u32* id;
    const UnkOwnedSet_ld87d90* set;
};

void fn_7100d87d90(UnkSlot_ld87d90* self, const UnkSlot_ld87d90* src) {
    self->kind = 0;
    switch (src->kind) {
    case 1:
        self->kind = 1;
        self->id = src->id;
        new (&self->set) UnkOwnedSet_ld87d90;
        self->set.CopyFrom(src->set);
        break;
    case 2: {
        auto* refs = reinterpret_cast<const UnkSlotRefs_ld87d90*>(src);
        self->kind = 1;
        self->id = *refs->id;
        new (&self->set) UnkOwnedSet_ld87d90;
        self->set.CopyFrom(*refs->set);
        break;
    }
    }
}
