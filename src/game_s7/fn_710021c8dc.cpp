// Copies of fn_7100d86acc (src/game_aca57c/fn_7100e4afd8.cpp), which the binary
// repeats at other addresses: fn_710021c8dc, fn_7100231fd4, fn_71002d5538, fn_7100fcbce8, fn_71000df388, fn_71009013ac, fn_71009168e0, fn_7101046d58, fn_71010c6914, fn_71010e1d70, fn_7100711978, fn_710079b944, fn_710114e4d8.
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

void fn_710021c8dc(UnkKeyedStrIds* self) { Free(self); }

void fn_7100231fd4(UnkKeyedStrIds* self) { Free(self); }

void fn_71002d5538(UnkKeyedStrIds* self) { Free(self); }

void fn_7100fcbce8(UnkKeyedStrIds* self) { Free(self); }

void fn_71000df388(UnkKeyedStrIds* self) { Free(self); }

void fn_71009013ac(UnkKeyedStrIds* self) { Free(self); }

void fn_71009168e0(UnkKeyedStrIds* self) { Free(self); }

void fn_7101046d58(UnkKeyedStrIds* self) { Free(self); }

void fn_71010c6914(UnkKeyedStrIds* self) { Free(self); }

void fn_71010e1d70(UnkKeyedStrIds* self) { Free(self); }

void fn_7100711978(UnkKeyedStrIds* self) { Free(self); }

void fn_710079b944(UnkKeyedStrIds* self) { Free(self); }

void fn_710114e4d8(UnkKeyedStrIds* self) { Free(self); }

