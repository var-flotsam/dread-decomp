// Unit 1461 (CSamusGrappleMovementState's tunables): builds the grapple movement state: the movement state
// base, the vtable, a four-state machine with each state registered once by id, a cleared handle, an
// identity matrix and cleared trailing members.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CSamusMovementState/CParams.h"
#include "types.h"

struct UnkEventSource_l97bcb8;
struct Unk_l982c7c;
struct UnkEventSource_l98008c;

void fn_710097ff8c(char* p0, u32 p1);
void fn_7100982c7c(Unk_l982c7c* self, u32 id);
void fn_710097bcb8(UnkEventSource_l97bcb8* self, u32 id);
void fn_710098008c(UnkEventSource_l98008c* self, u32 id);

extern void* g_unk_7101a86c60[];
extern void* g_unk_7101a86e28[];

struct UnkGrappleMachine_l999e5c;

struct UnkGrappleState_l999e5c {
    void** vtable;
    UnkGrappleMachine_l999e5c* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];
};

struct UnkGrappleMachine_l999e5c {
    void** vtable;
    void* owner;
    UnkGrappleState_l999e5c* current;
    UnkGrappleState_l999e5c* previous;
    u32 count;
    u32 states[0x20];  // UnkGrappleState_l999e5c* entries, 4-byte aligned
    u32 pending;       // 0xa4
    bool busy;
    bool field_0xa9;

    UnkGrappleState_l999e5c** States() { return reinterpret_cast<UnkGrappleState_l999e5c**>(states); }

    void Init() {
        vtable = g_unk_7101a86e28 + 2;
        owner = nullptr;
        current = nullptr;
        previous = nullptr;
        count = 0;
        pending = 5;
        busy = false;
        field_0xa9 = false;
    }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkGrappleState_l999e5c* state) {
        UnkGrappleState_l999e5c** begin = States();
        UnkGrappleState_l999e5c** end = begin + count;
        for (UnkGrappleState_l999e5c** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }
};
static_assert(sizeof(UnkGrappleMachine_l999e5c) == 0xb0, "layout");

// The three larger states: the common state header, then each one's own members.
struct UnkGrappleStateB_l999e5c : UnkGrappleState_l999e5c {
    u8 pad_0x30[0x3f8 - 0x30];
};

struct UnkGrappleStateC_l999e5c : UnkGrappleState_l999e5c {
    u8 pad_0x30[0x280 - 0x30];
};

struct UnkGrappleStateD_l999e5c : UnkGrappleState_l999e5c {
    u8 pad_0x30[0x238 - 0x30];
};

// Zeroed, then the diagonal set in reverse.
static inline void SetIdentity(base::math::Matrix44* m) {
    for (u32 i = 0; i < 16; ++i)
        m->m[i] = 0.0f;
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

struct UnkGrappleMovement_l999e5c {
    void** vtable;
    u8 pad_0x8[0x8];
    u32 field_0x10;
    u8 pad_0x14[0x188 - 0x14];
    UnkGrappleMachine_l999e5c machine;  // 0x188
    UnkGrappleState_l999e5c state0;     // 0x238
    UnkGrappleStateB_l999e5c state1;    // 0x268
    UnkGrappleStateC_l999e5c state2;    // 0x660
    UnkGrappleStateD_l999e5c state3;    // 0x8e0
    void* field_0xb18;
    base::math::Matrix44 matrix;  // 0xb20
    u32 field_0xb60[21];

    // Registers the four states.
    void InitStates() {
        machine.owner = this;
        machine.Add(&state0);
        machine.Add(&state1);
        machine.Add(&state2);
        machine.Add(&state3);
    }
};
static_assert(__builtin_offsetof(UnkGrappleMovement_l999e5c, field_0xb18) == 0xb18, "layout");
static_assert(__builtin_offsetof(UnkGrappleMovement_l999e5c, field_0xb60) == 0xb60, "layout");

void fn_7100999e5c(UnkGrappleMovement_l999e5c* self) {
    fn_71009b06dc(reinterpret_cast<UnkSamusParams_l9b06dc*>(self));
    self->vtable = g_unk_7101a86c60 + 2;
    self->machine.Init();
    fn_710097ff8c(reinterpret_cast<char*>(&self->state0), 1);
    fn_7100982c7c(reinterpret_cast<Unk_l982c7c*>(&self->state1), 2);
    fn_710097bcb8(reinterpret_cast<UnkEventSource_l97bcb8*>(&self->state2), 3);
    fn_710098008c(reinterpret_cast<UnkEventSource_l98008c*>(&self->state3), 4);
    self->field_0xb18 = nullptr;
    SetIdentity(&self->matrix);
    for (u32& word : self->field_0xb60)
        word = 0;
    self->field_0x10 = 5;
    self->InitStates();
}
