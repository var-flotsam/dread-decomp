// Copies of fn_7100d89148 (src/game/CBTObserverComponent/fn_7100ca9a30.cpp), which the binary repeats at
// other addresses: fn_71002444f4, fn_71002478e4, fn_710075f714.
// Move constructors of a variant of a string id and a byte vector (state 1) or a pair of
// pointers to them (state 2): either way the result holds the id and the vector (state 1),
// moved from the other variant's own or from the referenced ones (fn_7100ca9a30 and its
// copies). The vector is moved field by field, leaving the source's data and sizes empty. The
// referenced vector is the engine's (another type with the same layout: the original keeps the
// two moves' loads apart).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkMovedVec.h"
#include "game/UnkStrIdVecMoveVariant.h"
#include "types.h"

using base::IAllocator;
using base::UnkStrIdMember;

#define MOVE_CTOR(addr)                                                                   \
    void fn_##addr(UnkStrIdVecMoveVariant* self, UnkStrIdVecMoveVariant* other) {         \
        new (self) UnkStrIdVecMoveVariant(static_cast<UnkStrIdVecMoveVariant&&>(*other)); \
    }

MOVE_CTOR(71002444f4)
MOVE_CTOR(71002478e4)
MOVE_CTOR(710075f714)
