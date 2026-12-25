// UnkTU2772 (nn::atk): updates every emitter of the set's list, then runs the second step on every one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkEmitter.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkLink_b0147 {
    UnkAtkLink_b0147* prev;
    UnkAtkLink_b0147* next;
};

// The link as it sits in an emitter, at +0x288.
struct UnkAtkEmitterLink_b0147 : UnkAtkLink_b0147 {};

struct UnkAtkEmitterSet_b0147 {
    u8 pad_0x0[8];
    UnkAtkLink_b0147 list;  // 0x8
};

static inline UnkAtkEmitter_b0147* EmitterOf(UnkAtkLink_b0147* link) {
    return reinterpret_cast<UnkAtkEmitter_b0147*>(reinterpret_cast<u8*>(link) - __builtin_offsetof(UnkAtkEmitter_b0147, link));
}

void fn_710122f380(UnkAtkEmitterSet_b0147* self) {
    for (UnkAtkLink_b0147* n = self->list.next; &self->list != n;) {
        UnkAtkLink_b0147* next = n->next;
        fn_710122d048(EmitterOf(n));
        n = next;
    }
    for (UnkAtkEmitterLink_b0147* n = static_cast<UnkAtkEmitterLink_b0147*>(self->list.next); &self->list != n;) {
        UnkAtkEmitterLink_b0147* next = static_cast<UnkAtkEmitterLink_b0147*>(n->next);
        fn_710122d3bc(EmitterOf(n));
        n = next;
    }
}
