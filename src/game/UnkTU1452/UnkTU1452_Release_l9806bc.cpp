// Unit 1452 (tools/tu_map.py): tells the pullable grapple point, when there is one, about the owner and the flag at
// +0xe0, then asks the state machine at +0x30 for state 1 (none is 4) and switches to it even if the machine is
// busy.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU1450.h"
#include "types.h"

struct UnkGrapplePoint_l9806bc;

struct UnkGrapplePointVtbl_l9806bc {
    const base::reflection::CType* (*getType)(UnkGrapplePoint_l9806bc* self);
    void* pad_0x8[0x1c8 / 8 - 1];
    void (*release)(UnkGrapplePoint_l9806bc* self, UnkUnit1452Owner_b56* owner, bool flag);  // 0x1c8
};

struct UnkGrapplePoint_l9806bc {
    const UnkGrapplePointVtbl_l9806bc* vtbl;
};

struct UnkGrappleStates_l9806bc : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 3, 4> {
    // Asks for state `id`; switches now unless the machine is busy.
    void Request(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};

struct UnkGrappleStep_l9806bc {
    u8 pad_0x0[0x30];
    UnkGrappleStates_l9806bc states;  // 0x30
    bool flag;                        // 0xe0
};
static_assert(__builtin_offsetof(UnkGrappleStep_l9806bc, states) == 0x30, "layout");
static_assert(__builtin_offsetof(UnkGrappleStep_l9806bc, flag) == 0xe0, "layout");

void fn_71009806bc(UnkUnit1452_b56* unit) {
    UnkGrappleStep_l9806bc* self = reinterpret_cast<UnkGrappleStep_l9806bc*>(unit);
    if (auto* object = reinterpret_cast<UnkGrapplePoint_l9806bc*>(fn_710097f1e0(unit))) {
        UnkGrapplePoint_l9806bc* point =
            fn_710009d50c(object->vtbl->getType(object), fn_710082c6ac()) ? object : nullptr;
        UnkUnit1452Owner_b56* owner = fn_710097f1b8(unit);
        point->vtbl->release(point, owner, self->flag);
    }
    self->states.Request(1);
    self->states.ApplyPending();
}
