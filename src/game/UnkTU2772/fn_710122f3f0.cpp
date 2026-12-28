// UnkTU2772 (nn::atk): updates every idle emitter of the list, then runs the second step on every idle one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAtkEmitter.h"
#include "game/UnkAtkListLink_b0148.h"
#include "game/UnkTU2772.h"
#include "types.h"

struct UnkAtkChannelOwner_b0148 {
    u8 pad_0x0[0x8];
    UnkAtkListLink_b0148 list;  // 0x8
};

// The link as it sits in an emitter, at +0x288.
struct UnkAtkEmitterLink_l22f3f0 : UnkAtkListLink_b0148 {};

static inline UnkAtkEmitter_b0147* ItemOf(UnkAtkListLink_b0148* link) {
    return reinterpret_cast<UnkAtkEmitter_b0147*>(reinterpret_cast<u8*>(link) - __builtin_offsetof(UnkAtkEmitter_b0147, link));
}

void fn_710122f3f0(UnkAtkChannelOwner_b0148* self) {
    for (UnkAtkListLink_b0148* it = self->list.next; &self->list != it;) {
        UnkAtkListLink_b0148* next = it->next;
        if (ItemOf(it)->state == 0)
            fn_710122d048(ItemOf(it));
        it = next;
    }
    for (UnkAtkEmitterLink_l22f3f0* it = static_cast<UnkAtkEmitterLink_l22f3f0*>(self->list.next); &self->list != it;) {
        UnkAtkEmitterLink_l22f3f0* next = static_cast<UnkAtkEmitterLink_l22f3f0*>(it->next);
        if (ItemOf(it)->state == 0)
            fn_710122d3bc(ItemOf(it));
        it = next;
    }
}
