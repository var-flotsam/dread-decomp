// CEmmyGrabSamusAttack: sets up the attack's state machine. Registers its thirteen states (each once,
// by id), binds their callbacks to the attack, then requests state 1. Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

struct UnkEmmyGrabMachine_l505b60;

struct UnkEmmyGrabDelegate_l505b60 {
    void* object;
    void (*function)();
};

struct UnkEmmyGrabState_l505b60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(s32 previous_id);
    virtual void Exit(s32 next_id);

    UnkEmmyGrabMachine_l505b60* machine;
    s32 id;
    u8 pad_0x14[0x1c];
    UnkEmmyGrabDelegate_l505b60 field_0x30;
    UnkEmmyGrabDelegate_l505b60 field_0x40;
    UnkEmmyGrabDelegate_l505b60 field_0x50;
    u8 pad_0x60[0x10];
};
static_assert(sizeof(UnkEmmyGrabState_l505b60) == 0x70, "layout");

struct UnkEmmyGrabMachine_l505b60 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEnter(UnkEmmyGrabState_l505b60* previous, UnkEmmyGrabState_l505b60* next);
    virtual void OnExit(UnkEmmyGrabState_l505b60* current, UnkEmmyGrabState_l505b60* next);

    void* owner;
    UnkEmmyGrabState_l505b60* current;
    UnkEmmyGrabState_l505b60* previous;
    u32 count;
    u32 states[0x20];  // UnkEmmyGrabState_l505b60* entries, 4-byte aligned
    s32 pending;
    u8 locked;

    UnkEmmyGrabState_l505b60** States() { return reinterpret_cast<UnkEmmyGrabState_l505b60**>(states); }

    void Add(UnkEmmyGrabState_l505b60* state) {
        UnkEmmyGrabState_l505b60** begin = States();
        UnkEmmyGrabState_l505b60** end = begin + count;
        for (UnkEmmyGrabState_l505b60** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    UnkEmmyGrabState_l505b60* Find(s32 id) {
        return FindStateById(States(), count, id);
    }

    void Change(s32 id) {
        UnkEmmyGrabState_l505b60* cur = current;
        if (cur && cur->id == id)
            return;
        UnkEmmyGrabState_l505b60* next = Find(id);
        if (!next)
            return;
        if (cur) {
            cur->Exit(id);
            OnExit(current, next);
        }
        previous = current;
        current = next;
        next->Enter(previous ? previous->id : 0xe);
        OnEnter(previous, next);
    }

    void Request(s32 id) {
        pending = id;
        if (locked)
            return;
        Change(id);
        pending = 0xe;
    }
};

struct UnkEmmyGrabStates_l505b60 {
    u8 pad_0x0[0x28];
    UnkEmmyGrabMachine_l505b60 machine;  // 0x28
    u8 pad_0xd8[0x28];
    UnkEmmyGrabState_l505b60 states[13];  // 0x100
};
static_assert(__builtin_offsetof(UnkEmmyGrabStates_l505b60, states) == 0x100, "layout");

void CEmmyGrabSamusAttack_ResetTimersAndSendKindAnim();
void fn_710051109c();
void fn_71005110a0();
void fn_71005110a4();
void fn_71005110a8();
void fn_71005110ac();
void fn_71005110b0();
void fn_71005110b4();
void fn_71005110b8();
void fn_71005110bc();
void fn_71005110c0();
void fn_71005110c4();
void fn_71005110c8();
void fn_71005110cc();
void fn_71005110d0();
struct UnkGrabTick_b54;
struct UnkGrabTick_A3_b64;
void fn_71005110d4(UnkGrabTick_b54*, f32);
void fn_7100511160();
void fn_7100511164();
void fn_7100511168();
void fn_710051116c();
void fn_7100511170();
void fn_7100511174();
void fn_7100511178();
void fn_710051117c();
void fn_7100511180();
void fn_7100511184();
void fn_7100511188(UnkGrabTick_A3_b64*, f32);
void fn_7100511250();
void fn_7100511254();
void fn_7100511258(UnkGrabTick_A3_b64*, f32);
void fn_7100511320();
void fn_7100511324(UnkGrabTick_b54*, f32);

void fn_7100505b60(UnkEmmyGrabStates_l505b60* self) {
    UnkEmmyGrabMachine_l505b60& m = self->machine;
    UnkEmmyGrabState_l505b60* s = self->states;
    m.owner = self;

    m.Add(&s[0]);
    s[0].field_0x30 = {self, CEmmyGrabSamusAttack_ResetTimersAndSendKindAnim};

    m.Add(&s[1]);
    s[1].field_0x30 = {self, fn_710051109c};
    s[1].field_0x50 = {self, reinterpret_cast<void (*)()>(fn_71005110a0)};

    m.Add(&s[2]);
    s[2].field_0x30 = {self, fn_71005110a4};
    s[2].field_0x50 = {self, fn_71005110a8};

    m.Add(&s[3]);
    s[3].field_0x30 = {self, fn_71005110ac};
    s[3].field_0x40 = {self, fn_71005110b0};
    s[3].field_0x50 = {self, fn_71005110b4};

    m.Add(&s[4]);
    s[4].field_0x30 = {self, fn_71005110b8};
    s[4].field_0x40 = {self, fn_71005110bc};
    s[4].field_0x50 = {self, fn_71005110c0};

    m.Add(&s[5]);
    s[5].field_0x30 = {self, fn_71005110c4};
    s[5].field_0x40 = {self, fn_71005110c8};
    s[5].field_0x50 = {self, fn_71005110cc};

    m.Add(&s[6]);
    s[6].field_0x30 = {self, fn_71005110d0};
    s[6].field_0x50 = {self, reinterpret_cast<void (*)()>(fn_71005110d4)};

    m.Add(&s[7]);
    s[7].field_0x30 = {self, fn_7100511160};
    s[7].field_0x50 = {self, fn_7100511164};

    m.Add(&s[8]);
    s[8].field_0x30 = {self, fn_7100511168};
    s[8].field_0x40 = {self, fn_710051116c};
    s[8].field_0x50 = {self, fn_7100511170};

    m.Add(&s[9]);
    s[9].field_0x30 = {self, fn_7100511174};
    s[9].field_0x50 = {self, fn_7100511178};
    s[9].field_0x40 = {self, fn_710051117c};

    m.Add(&s[10]);
    s[10].field_0x30 = {self, fn_7100511180};
    s[10].field_0x40 = {self, fn_7100511184};
    s[10].field_0x50 = {self, reinterpret_cast<void (*)()>(fn_7100511188)};

    m.Add(&s[11]);
    s[11].field_0x30 = {self, fn_7100511250};
    s[11].field_0x40 = {self, fn_7100511254};
    s[11].field_0x50 = {self, reinterpret_cast<void (*)()>(fn_7100511258)};

    m.Add(&s[12]);
    s[12].field_0x30 = {self, fn_7100511320};
    s[12].field_0x50 = {self, reinterpret_cast<void (*)()>(fn_7100511324)};

    m.Request(1);
}
