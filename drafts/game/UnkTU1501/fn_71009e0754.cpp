// UnkTU1501: sets up the object's state machine. Registers its fourteen states (each once, by id),
// binds each to the owner, then requests state 2 and enters it unless the machine is locked.
// Names and layouts are placeholders.
#include "types.h"

struct UnkSetupMachine_l9e0754;

struct UnkSetupBinding_l9e0754 {
    void* first;
    void* owner;
    void* last;
};

struct UnkSetupState_l9e0754 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(s32 previous_id);
    virtual void Exit(s32 next_id);

    UnkSetupMachine_l9e0754* machine;
    s32 id;
    u8 pad_0x14[0x1c];
    UnkSetupBinding_l9e0754 binding;
    u8 pad_0x48[0x28];
};
static_assert(sizeof(UnkSetupState_l9e0754) == 0x70, "layout");

struct UnkSetupMachine_l9e0754 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEnter(UnkSetupState_l9e0754* previous, UnkSetupState_l9e0754* next);
    virtual void OnExit(UnkSetupState_l9e0754* current, UnkSetupState_l9e0754* next);

    void* owner;
    UnkSetupState_l9e0754* current;
    UnkSetupState_l9e0754* previous;
    u32 count;
    u32 states[0x20];
    s32 pending;
    u8 locked;

    UnkSetupState_l9e0754** States() { return reinterpret_cast<UnkSetupState_l9e0754**>(states); }

    void Add(UnkSetupState_l9e0754* state) {
        UnkSetupState_l9e0754** begin = States();
        UnkSetupState_l9e0754** end = begin + count;
        for (UnkSetupState_l9e0754** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    void Request(s32 id) {
        pending = id;
        if (locked)
            return;
        UnkSetupState_l9e0754* cur = current;
        if (!(cur && cur->id == id)) {
            UnkSetupState_l9e0754* next = nullptr;
            UnkSetupState_l9e0754** p = States();
            for (u32 n = count; n != 0; --n, ++p) {
                if ((*p)->id == id) {
                    next = *p;
                    break;
                }
            }
            if (next) {
                if (cur) {
                    cur->Exit(id);
                    OnExit(current, next);
                }
                previous = current;
                current = next;
                next->Enter(previous ? previous->id : 0xf);
                OnEnter(previous, next);
            }
        }
        pending = 0xf;
    }
};

struct UnkSetupOwner_l9e0754 {
    u8 pad_0x0[0x30];
    void* field_0x30;
    u8 pad_0x38[0x2cf8 - 0x38];
    UnkSetupMachine_l9e0754 machine;  // 0x2cf8
    UnkSetupState_l9e0754 s0;
    u8 pad_a[0x1b0];
    UnkSetupState_l9e0754 s1;
    u8 pad_b[0x138];
    UnkSetupState_l9e0754 s2;
    u8 pad_c[0x240];
    UnkSetupState_l9e0754 s3;
    u8 pad_d[0x140];
    UnkSetupState_l9e0754 s4;
    u8 pad_e[0xb48];
    UnkSetupState_l9e0754 s5;
    u8 pad_f[0x178];
    UnkSetupState_l9e0754 s6;
    u8 pad_g[0x118];
    UnkSetupState_l9e0754 s7;
    u8 pad_h[0x120];
    UnkSetupState_l9e0754 s8;
    u8 pad_i[0x118];
    UnkSetupState_l9e0754 s9;
    u8 pad_j[0x118];
    UnkSetupState_l9e0754 s10;
    u8 pad_k[0x118];
    UnkSetupState_l9e0754 s11;
    u8 pad_l[0x118];
    UnkSetupState_l9e0754 s12;
    u8 pad_m[0x2d8];
    UnkSetupState_l9e0754 s13;
    u8 pad_n[0x5458 - 0x5060];
    void* field_0x5458;
};
static_assert(__builtin_offsetof(UnkSetupOwner_l9e0754, s13) == 0x4ff0, "layout");
static_assert(__builtin_offsetof(UnkSetupOwner_l9e0754, s5) == 0x4188, "layout");

inline void Register(UnkSetupOwner_l9e0754* self, UnkSetupState_l9e0754* state) {
    state->binding = {self->field_0x30, self, self->field_0x5458};
    UnkSetupMachine_l9e0754* m = &self->machine;
    m->Add(state);
}

void fn_71009e0754(UnkSetupOwner_l9e0754* self) {
    UnkSetupMachine_l9e0754* m = &self->machine;
    m->owner = self;
    Register(self, &self->s0);
    Register(self, &self->s1);
    Register(self, &self->s2);
    Register(self, &self->s3);
    Register(self, &self->s4);
    Register(self, &self->s5);
    Register(self, &self->s6);
    Register(self, &self->s7);
    Register(self, &self->s8);
    Register(self, &self->s9);
    Register(self, &self->s10);
    Register(self, &self->s11);
    Register(self, &self->s12);
    Register(self, &self->s13);
    m->Request(2);
}
