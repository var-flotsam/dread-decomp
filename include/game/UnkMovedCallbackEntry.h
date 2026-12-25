#pragma once

// An array entry of a callback set with its owner and a word, and the move of the (index, entry) pair an
// iterator value holds or refers to into another (fn_710090c4f8, fn_7100a94bb8 and fn_7100a3ade0 are three
// copies of it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/UnkCollectionIter.h"
#include "game/UnkCallbackBase.h"
#include "types.h"

// A callback set with the refcounted owner it belongs to.
struct UnkMovedCallbackSet : UnkCallbackBase {
    virtual void vf8();
    base::CountedRef owner;

    // Leaves the other set without callbacks or an owner.
    UnkMovedCallbackSet& operator=(UnkMovedCallbackSet&& other) {
        fn_710031d208(&owner, &other.owner);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
        other.field_0x30 = 0;
        fn_7100ad3588(&other.callbacks);
        if (base::RefCounted* p = other.owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            other.owner.ptr = nullptr;
        }
        return *this;
    }
};

struct UnkMovedCallbackEntry {
    UnkMovedCallbackSet set;
    u32 field_0x40;
};
static_assert(sizeof(UnkMovedCallbackEntry) == 0x48, "UnkMovedCallbackEntry layout");

using UnkMovedCallbackValue = base::UnkIterValue<UnkMovedCallbackEntry, u32>;

// Without the self check of UnkIterValue's own move assignment.
static inline UnkMovedCallbackValue* MoveCallbackValue(UnkMovedCallbackValue* self, UnkMovedCallbackValue* other) {
    if (other->state == 1) {
        self->Index() = other->value.index;
        self->Element() = static_cast<UnkMovedCallbackEntry&&>(other->value.element);
    } else if (other->state == 2) {
        self->Index() = *other->ref.index;
        self->Element() = static_cast<UnkMovedCallbackEntry&&>(*other->ref.element);
    }
    return self;
}
