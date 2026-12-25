// UnkTU1376 (CDoorLifeComponent's unit): unless the door is already in state 2, sends the owner's animation
// component the open or close action, requests state 2 and registers the door.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAutsharpAIComponent.h"
#include "game/GetHighestCentralUnitValueAndId.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStateMachineFind.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2547.h"
#include "types.h"

struct UnkDoorLifeA5_b61;

struct UnkDoorState_l8d498c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

// The states are only 4-aligned after the count.
typedef UnkDoorState_l8d498c* __attribute__((aligned(4))) UnkDoorStatePtr_l8d498c;

struct UnkDoorStateMachine_l8d498c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkDoorState_l8d498c* previous, UnkDoorState_l8d498c* next);  // after entering
    virtual void vf_0x28(UnkDoorState_l8d498c* current, UnkDoorState_l8d498c* next);   // after leaving

    u64 field_0x8;
    UnkDoorState_l8d498c* current;
    UnkDoorState_l8d498c* previous;
    u32 count;
    UnkDoorStatePtr_l8d498c states[16];
    s32 pending;
    bool busy;
};

struct UnkDoorOwner_l8d498c {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
    u8 pad_0x1b0[0x220 - 0x1b0];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkDoorDef_l8d498c {
    u8 pad_0x0[0x128];
    bool use_registry;  // 0x128
};

struct UnkDoor_l8d498c {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l8d498c* owner;  // 0x30
    u8 pad_0x38[0x420 - 0x38];
    UnkDoorStateMachine_l8d498c machine;  // 0x420
    u8 pad_0x4d0[0x9f8 - 0x4d0];
    UnkDoorDef_l8d498c* def;  // 0x9f8
};
static_assert(__builtin_offsetof(UnkDoor_l8d498c, machine) == 0x420, "layout");
static_assert(__builtin_offsetof(UnkDoorStateMachine_l8d498c, pending) == 0xa4, "layout");
static_assert(__builtin_offsetof(UnkDoor_l8d498c, def) == 0x9f8, "layout");

static inline void RequestState(UnkDoorStateMachine_l8d498c* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkDoorState_l8d498c* current = self->current;
    if (!current || current->id != id) {
        if (UnkDoorState_l8d498c* next = FindStateById(self->states, self->count, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 0x7fffffff);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 0x7fffffff;
}

static inline u64 OpenActionId() {
    return GameManagerIdTable().field_0xb10.data->Key();
}

static inline u64 CloseActionId() {
    return GameManagerIdTable().field_0xb08.data->Key();
}

bool fn_71008d498c(UnkDoorLife_b44a2* door, bool open, bool forced, bool always_send) {
    UnkDoor_l8d498c* self = reinterpret_cast<UnkDoor_l8d498c*>(door);
    UnkDoorState_l8d498c* current = self->machine.current;
    if (current && current->id == 2)
        return false;
    if (!forced && !fn_71008d4e14(door))
        return false;

    UnkDoorOwner_l8d498c* owner = self->owner;
    UnkAnimationComponent* animation = owner->animation;
    if (animation && (always_send || !owner->field_0x1a8)) {
        if (open) {
            UnkSendAction(animation, OpenActionId(), 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits);
        } else {
            UnkSendAction(animation, CloseActionId(), 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits);
        }
    }

    RequestState(&self->machine, 2);
    if (self->def->use_registry) {
        UnkDoorRegistry_b61* registry = g_unk_71726bee10;
        if (!registry) {
            registry = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 0x3f));
            fn_7100ddb6dc(registry);
            g_unk_71726bee10 = registry;
        }
        fn_7100ddb6f8(registry, reinterpret_cast<UnkDoorLifeA5_b61*>(door));
    }
    return true;
}
