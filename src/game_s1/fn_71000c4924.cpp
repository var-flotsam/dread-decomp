// Copies of fn_7100e6db08 and fn_7100e4b4a8 (src/game_aca57c/fn_7100e4afd8.cpp) for another variant layout, naming
// their own callees and data (the comments are adapted from the original's): fn_71000c4924, fn_71000c4df4;
// fn_71000c4a10, fn_71000c4ee0. Variants of two string ids (state 1; the second at `Second`) or a pair of words (state
// 2), with the state at `State`: assignment from another variant (taking its state and first 16 bytes) and from a pair.
// Reset releases the second id, then the first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkStrIdPairVariant.h"
#include "game/UnkWordPair.h"
#include "types.h"

using base::UnkStrIdMember;

using UnkVariant = UnkStrIdPairVariant<0x8, 0x10>;

UnkVariant* fn_71000c4924(UnkVariant* self, const UnkWordPair& pair) { return &self->Assign(pair); }
UnkVariant* fn_71000c4df4(UnkVariant* self, const UnkWordPair& pair) { return &self->Assign(pair); }

UnkVariant* fn_71000c4a10(UnkVariant* self, UnkVariant* other) { return &self->Assign(*other); }
UnkVariant* fn_71000c4ee0(UnkVariant* self, UnkVariant* other) { return &self->Assign(*other); }
