// Unit 1461 (CSamusGrappleMovementState's tunables): builds the grapple movement-state params: the params
// base, the vtable, a four-state machine with each state registered once by id, a cleared handle, an
// identity matrix and cleared trailing members. Names and layouts are placeholders.
#include "game/CSamusMovementState/CParams.h"
#include "types.h"

struct UnkEventSource_l97bcb8;
struct Unk_l982c7c;
struct UnkGrappleState4_l999e5c;

void fn_710097ff8c(char* p0, u32 p1);
void fn_7100982c7c(Unk_l982c7c* self, u32 id);
void fn_710097bcb8(UnkEventSource_l97bcb8* self, u32 id);
void fn_710098008c(UnkGrappleState4_l999e5c* self, u32 id);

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
    u32 field_0xa4;
    u16 field_0xa8;
    u8 pad_0xaa[0xb0 - 0xaa];

    UnkGrappleState_l999e5c** States() { return reinterpret_cast<UnkGrappleState_l999e5c**>(states); }

    void Init() {
        vtable = g_unk_7101a86e28 + 2;
        owner = nullptr;
        current = nullptr;
        previous = nullptr;
        count = 0;
        field_0xa4 = 5;
        field_0xa8 = 0;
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

struct UnkGrappleParams_l999e5c {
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
    f32 matrix[16];  // 0xb20
    u64 field_0xb60[10];
    u32 field_0xbb0;
};
static_assert(__builtin_offsetof(UnkGrappleParams_l999e5c, field_0xb18) == 0xb18, "layout");
static_assert(__builtin_offsetof(UnkGrappleParams_l999e5c, field_0xbb0) == 0xbb0, "layout");

void fn_7100999e5c(UnkGrappleParams_l999e5c* self) {
    fn_71009b06dc(reinterpret_cast<UnkSamusParams_l9b06dc*>(self));
    self->vtable = g_unk_7101a86c60 + 2;
    self->machine.Init();
    fn_710097ff8c(reinterpret_cast<char*>(&self->state0), 1);
    fn_7100982c7c(reinterpret_cast<Unk_l982c7c*>(&self->state1), 2);
    fn_710097bcb8(reinterpret_cast<UnkEventSource_l97bcb8*>(&self->state2), 3);
    fn_710098008c(reinterpret_cast<UnkGrappleState4_l999e5c*>(&self->state3), 4);
    self->field_0xb18 = nullptr;
    for (int row = 0; row < 4; ++row)
        for (int col = 0; col < 4; ++col)
            self->matrix[row * 4 + col] = row == col ? 1.0f : 0.0f;
    for (int i = 0; i < 10; ++i)
        self->field_0xb60[i] = 0;
    self->field_0xbb0 = 0;
    self->field_0x10 = 5;
    self->machine.owner = self;
    self->machine.Add(&self->state0);
    self->machine.Add(&self->state1);
    self->machine.Add(&self->state2);
    self->machine.Add(&self->state3);
}
