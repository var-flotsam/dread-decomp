// Near copy of fn_710023a094 (src/game/CActor/UnkListIterVariantNext_b42.cpp) in CActor's unit:
// starting an iterator (at the owner's list head, +0x40) over a linked list whose current element is kept in a two-state variant
// (state 1 an object destroyed by fn_7100239e0c, state 2 a pair of pointers).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkObjectOrPair_71002454ac.h"
#include "game/UnkTU341.h"
#include "types.h"

template <u32 N>
struct UnkListNode_b46a1 {
    u8 unk_0x0[0x8];
    u8 field_0x8[N - 0x8];  // the payload
    UnkListNode_b46a1* next;
};

template <void (*Destroy)(char*), u32 N>
struct UnkListIter_b46a1 {
    UnkListNode_b46a1<N>* node;
    UnkObjectOrPair_71002454ac<Destroy, N> variant;

    inline void Begin(UnkListNode_b46a1<N>* n) {
        node = n;
        if (n)
            variant.SetPair(n, n->field_0x8);
        else
            variant.Reset();
    }
};

struct UnkListOwner_b46a1 {
    u8 unk_0x0[0x40];
    UnkListNode_b46a1<0x30>* head;
};

void fn_71002454ac(UnkListOwner_b46a1* owner, UnkListIter_b46a1<fn_7100239e0c, 0x30>* it) { it->Begin(owner->head); }
