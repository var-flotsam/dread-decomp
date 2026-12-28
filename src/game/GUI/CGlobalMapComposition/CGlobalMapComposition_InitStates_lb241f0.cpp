// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): registers the composition's six states on its
// state machine (+0x238) once by id, binds their callbacks to the composition, then requests state 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "types.h"

struct UnkGlobalMapComposition_b2b868;

void fn_7100b2b864();
void fn_7100b2b868(UnkGlobalMapComposition_b2b868* self);
void fn_7100b2b900();
void fn_7100b2b904();
void fn_7100b2b918();
void fn_7100b2b91c();
void fn_7100b2b920();
void fn_7100b2b924();
void fn_7100b2b928();
void fn_7100b2b92c();
void fn_7100b2b930();
void fn_7100b2b934();
void fn_7100b2b938();
void fn_7100b2b93c(UnkGlobalMapComposition_b2b868* self);
void fn_7100b2b9d4(char* self);
void fn_7100b2ba84();
void fn_7100b2ba94();
void fn_7100b2ba98();

typedef void (*UnkMapCallback_lb241f0)();

struct UnkMapDelegate_lb241f0 {
    void* object;
    UnkMapCallback_lb241f0 function;
};

struct UnkMapMachine_lb241f0;

struct UnkMapState_lb241f0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    UnkMapMachine_lb241f0* machine;
    u32 id;
    u8 pad_0x14[0x1c];
    UnkMapDelegate_lb241f0 field_0x30;
    UnkMapDelegate_lb241f0 field_0x40;
    UnkMapDelegate_lb241f0 field_0x50;
    u8 pad_0x60[0x10];
};
static_assert(sizeof(UnkMapState_lb241f0) == 0x70, "layout");

struct UnkMapMachine_lb241f0 : base::UnkUpdatedStateMachine<UnkMapState_lb241f0, 5, 0x7fffffff> {
    // Registers `state` unless one with its id is registered already.
    void Add(UnkMapState_lb241f0* state) {
        UnkMapState_lb241f0** end = states.end();
        for (UnkMapState_lb241f0** p = states.begin(); p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++states.count;
    }

    // Asks for state `id`; switches now unless the machine is busy.
    void Request(u32 id) {
        pending = id;
        if (!busy)
            ApplyPending();
    }
};
static_assert(__builtin_offsetof(UnkMapMachine_lb241f0, pending) == 0xa4, "layout");

struct UnkGlobalMap_lb241f0 {
    u8 pad_0x0[0x238];
    UnkMapMachine_lb241f0 machine;  // 0x238
    UnkMapState_lb241f0 states[6];  // 0x2e8

    void Bind(u32 index, UnkMapCallback_lb241f0 a, UnkMapCallback_lb241f0 b, UnkMapCallback_lb241f0 c) {
        UnkMapState_lb241f0* state = &states[index];
        machine.Add(state);
        state->field_0x30 = {this, a};
        state->field_0x50 = {this, b};
        state->field_0x40 = {this, c};
    }
};
static_assert(__builtin_offsetof(UnkGlobalMap_lb241f0, states) == 0x2e8, "layout");

void fn_7100b241f0(UnkGlobalMap_lb241f0* self) {
    self->machine.field_0x8 = reinterpret_cast<u64>(self);  // the owner
    self->Bind(0, fn_7100b2b864, reinterpret_cast<UnkMapCallback_lb241f0>(fn_7100b2b868), fn_7100b2b900);
    self->Bind(1, fn_7100b2b904, fn_7100b2b918, fn_7100b2b91c);
    self->Bind(2, fn_7100b2b920, fn_7100b2b924, fn_7100b2b928);
    self->Bind(3, fn_7100b2b92c, fn_7100b2b930, fn_7100b2b934);
    self->Bind(4, fn_7100b2b938, reinterpret_cast<UnkMapCallback_lb241f0>(fn_7100b2b93c),
               reinterpret_cast<UnkMapCallback_lb241f0>(fn_7100b2b9d4));
    self->Bind(5, fn_7100b2ba84, fn_7100b2ba94, fn_7100b2ba98);
    self->machine.Request(0);
}
