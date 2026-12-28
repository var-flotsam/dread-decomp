// CEnemyMovement unit (2686): asks the state machine at +0x700 for state `mode` unless it is current, then
// tells the owner's component at +0x240 (virtual 0x510).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../UnkSmRequest_A5_b73.h"
#include "game/CEnemyMovement.h"
#include "types.h"

struct UnkEnemyMovementPeer_l0cc214 {
    void** vtable;
    void vf_0x510(u32 id) { reinterpret_cast<void (*)(UnkEnemyMovementPeer_l0cc214*, u32)>(vtable[0x510 / 8])(this, id); }
};

struct UnkEnemyMovementOwner_l0cc214 {
    u8 pad_0x0[0x240];
    UnkEnemyMovementPeer_l0cc214* peer;
};

struct UnkEnemyMovement_l0cc214 {
    u8 pad_0x0[0x30];
    UnkEnemyMovementOwner_l0cc214* owner;
    u8 pad_0x38[0x700 - 0x38];
    UnkSmMachine_A5_b73 machine;  // 0x700
};
static_assert(__builtin_offsetof(UnkEnemyMovement_l0cc214, machine) == 0x700, "layout");

// Records the request and switches now if the id is a known state and the machine is not busy.
// CLEANUP(steering): barrier, goto: SwitchState_A5_b73's (UnkSmRequest_A5_b73.h), which this inlines
static inline void RequestState_l0cc214(UnkSmMachine_A5_b73* self, u32 id) {
    self->pending = id;
    if (id > 6)
        return;
    if (__builtin_expect(self->busy, false))
        return;
    SwitchState_A5_b73<0x7fffffff>(self, id, self->current);
}

// CLEANUP(steering): barrier, __builtin_expect: the two barriers in UnkSmRequest_A5_b73.h keep the states walk and
// the entered flag; __builtin_expect on `busy` in RequestState_l0cc214 keeps the switch on the fall-through path
void fn_71010cc214(UnkEffectSink* sink, u32 mode) {
    auto* self = reinterpret_cast<UnkEnemyMovement_l0cc214*>(sink);
    UnkSmState_A5_b73* current = self->machine.current;
    if ((current ? current->id : 0x7fffffffu) == mode)
        return;
    RequestState_l0cc214(&self->machine, mode);
    if (UnkEnemyMovementPeer_l0cc214* peer = self->owner->peer)
        peer->vf_0x510(mode);
}
