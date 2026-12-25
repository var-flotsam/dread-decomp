// Variants of two string ids (state 1; the second at `Second`) or a pair of words (state 2),
// with the state at `State`: assignment from another variant (taking its state and first 16
// bytes) and from a pair. Reset releases the second id, then the first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntVector.h"
#include "game/UnkStrIdPairVariant.h"
#include "game/UnkWordPair.h"
#include "types.h"

using base::UnkStrIdMember;

using UnkVariantA = UnkStrIdPairVariant<0x20, 0x30>;
using UnkVariantB = UnkStrIdPairVariant<0x8, 0x20>;

UnkVariantA* fn_7100e4afd8(UnkVariantA* self, UnkVariantA* other) { return &self->Assign(*other); }
UnkVariantA* fn_7100e4b4a8(UnkVariantA* self, UnkVariantA* other) { return &self->Assign(*other); }
UnkVariantB* fn_7100e6d724(UnkVariantB* self, UnkVariantB* other) { return &self->Assign(*other); }
UnkVariantB* fn_7100e6dbf4(UnkVariantB* self, UnkVariantB* other) { return &self->Assign(*other); }

UnkVariantA* fn_7100e4aeec(UnkVariantA* self, const UnkWordPair& pair) { return &self->Assign(pair); }
UnkVariantA* fn_7100e4b3bc(UnkVariantA* self, const UnkWordPair& pair) { return &self->Assign(pair); }
UnkVariantB* fn_7100e6d638(UnkVariantB* self, const UnkWordPair& pair) { return &self->Assign(pair); }
UnkVariantB* fn_7100e6db08(UnkVariantB* self, const UnkWordPair& pair) { return &self->Assign(pair); }

// Frees parallel arrays of keys (at 0) and string ids (at 8) sharing a count and an allocator;
// the ids are released first (fn_7100ae2df8 and its copies).
static inline void Free(UnkKeyedStrIds* self) {
    if (self->ids && self->count)
        for (u64 i = 0; i < self->count; ++i)
            self->ids[i].~UnkStrIdMember();
    self->count = 0;
    if (self->ids)
        self->allocator->Free(self->ids);
    if (self->keys)
        self->allocator->Free(self->keys);
}

void fn_7100ae2df8(UnkKeyedStrIds* self) { Free(self); }
void fn_7100b39830(UnkKeyedStrIds* self) { Free(self); }
void fn_7100d86acc(UnkKeyedStrIds* self) { Free(self); }
void fn_7100e7241c(UnkKeyedStrIds* self) { Free(self); }
