// UnkTU2772 (nn::atk): updates every emitter of the set's list, then runs the second step on every one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkEmitter.h"
#include "game/UnkAtkListNode.h"
#include "game/UnkTU2772.h"
#include "types.h"

// The link as it sits in an emitter, at +0x288.
struct UnkAtkEmitterLink_b0147 : UnkAtkListNode {};

struct UnkAtkEmitterSet_b0147 {
    u8 pad_0x0[8];
    UnkAtkListNode list;  // 0x8
};

static inline UnkAtkEmitter_b0147* EmitterOf(UnkAtkListNode* link) {
    return reinterpret_cast<UnkAtkEmitter_b0147*>(reinterpret_cast<u8*>(link) - __builtin_offsetof(UnkAtkEmitter_b0147, link));
}

void fn_710122f380(UnkAtkEmitterSet_b0147* self) {
    for (UnkAtkListNode* n = self->list.next; &self->list != n;) {
        UnkAtkListNode* next = n->next;
        fn_710122d048(EmitterOf(n));
        n = next;
    }
    for (UnkAtkEmitterLink_b0147* n = static_cast<UnkAtkEmitterLink_b0147*>(self->list.next); &self->list != n;) {
        UnkAtkEmitterLink_b0147* next = static_cast<UnkAtkEmitterLink_b0147*>(n->next);
        fn_710122d3bc(EmitterOf(n));
        n = next;
    }
}
