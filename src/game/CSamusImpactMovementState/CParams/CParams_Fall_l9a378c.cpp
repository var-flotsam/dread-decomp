// CSamusImpactMovementState (unit 1464): after the base update, unless the movement holds the state,
// hands the air state (id 1) its params and switches the state machine to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusMovementState/Update.h"
#include "game/UnkTU1730.h"
#include "reflected/CSamusAirMovementState/CParams.h"
#include "../../../game_s2/UnkSpitSend.h"
#include "types.h"

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest_l9a378c() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l9a378c __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkParams_l9a378c {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l9a378c field_0x3c;
    u32 field_0x44;

    explicit UnkParams_l9a378c(void* state_vtable)
        : vtable(reinterpret_cast<char*>(g_unk_7101a22cb8) + 0x10), request(DefaultRequest_l9a378c()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = state_vtable;
    }
};
static_assert(sizeof(UnkParams_l9a378c) == 0x48, "layout");

struct UnkMachine_l9a378c;

struct UnkState_l9a378c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void OnEnter(s32 previous);
    virtual void OnExit(s32 next);
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void SetParams(UnkParams_l9a378c* params);

    UnkMachine_l9a378c* machine;
    u32 id;
};

struct UnkMachine_l9a378c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkState_l9a378c* previous, UnkState_l9a378c* next);
    virtual void OnExited(UnkState_l9a378c* current, UnkState_l9a378c* next);

    void* owner;
    UnkState_l9a378c* current;
    UnkState_l9a378c* previous;
    u32 count;
    u32 states[0x20];  // UnkState_l9a378c* entries, 4-byte aligned
    u32 pending;
    bool busy;

    UnkState_l9a378c** States() { return reinterpret_cast<UnkState_l9a378c**>(states); }

    // Looks up the registered state with `id`.
    bool Find(u32 id, UnkState_l9a378c*& out) {
        UnkState_l9a378c** p = States();
        UnkState_l9a378c** end = p + count;
        while (p != end && (*p)->id != id)
            ++p;
        if (p == end)
            return false;
        out = *p;
        return out != nullptr;
    }

    void SwitchTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkState_l9a378c* next;
        if (!Find(id, next))
            return;
        if (current) {
            current->OnExit(id);
            OnExited(current, next);
        }
        previous = current;
        current = next;
        next->OnEnter(previous ? previous->id : 15);
        OnEntered(previous, next);
    }

    void Request(u32 id) {
        pending = id;
        if (busy)
            return;
        SwitchTo(id);
        pending = 15;
    }
};
static_assert(__builtin_offsetof(UnkMachine_l9a378c, busy) == 0xa8, "layout");

struct UnkMovement_l9a378c;
struct UnkMovementVtable_l9a378c {
    void* pad_0x0[0x3b0 / 8];
    bool (*vf_0x3b0)(UnkMovement_l9a378c* self);
};

struct UnkMovement_l9a378c {
    UnkMovementVtable_l9a378c* vtable;
};

struct UnkImpactState_l9a378c {
    void* vtable;
    UnkMachine_l9a378c* machine;  // 0x8
    u8 pad_0x10[0x28];
    UnkMovement_l9a378c* movement;  // 0x38
};

// Hands the air state (id 1) its params and requests it, if the air params are movement params.
static inline void RequestAir(UnkMachine_l9a378c* machine, UnkParams_l9a378c* params) {
    if (!fn_710009d50c(CSamusAirMovementState::CParams::refl_GetClass(), fn_71009b0304()))
        return;
    UnkState_l9a378c* state;
    if (machine->Find(1, state))
        state->SetParams(params);
    machine->Request(1);
}

void fn_71009a378c(void* object, void* arg) {
    UnkImpactState_l9a378c* self = static_cast<UnkImpactState_l9a378c*>(object);
    fn_71009b0d24(object, arg);
    if (self->movement->vtable->vf_0x3b0(self->movement))
        return;
    UnkParams_l9a378c params(g_unk_7101a22ce8 + 0x10);
    RequestAir(self->machine, &params);
}
