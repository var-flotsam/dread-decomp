// sound::CMusicManager::CTunableMusicManager's unit: resets the manager's tuning fields, registers its states with
// its two state machines, then asks both machines for state 1 and stores the flag it is given.
// Names and layouts are placeholders.
#include "game/UnkStateMachineFind.h"
#include "types.h"

void fn_7100fd51a0();
struct UnkMusicMachine_lfd4db8;
struct UnkMusicState_lfd4db8;

void fn_7100fcfe14(UnkMusicState_lfd4db8* state);

struct UnkMusicState_lfd4db8 {
    void** vtable;
    UnkMusicMachine_lfd4db8* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];

    void Enter(u32 previous_id) {
        reinterpret_cast<void (*)(UnkMusicState_lfd4db8*, u32)>(vtable[0x10 / 8])(this, previous_id);
    }
    void Leave(bool changing) {
        reinterpret_cast<void (*)(UnkMusicState_lfd4db8*, bool)>(vtable[0x18 / 8])(this, changing);
    }
};
static_assert(sizeof(UnkMusicState_lfd4db8) == 0x30, "layout");

static const u32 kNoState_lfd4db8 = 0x7fffffff;

struct UnkMusicMachine_lfd4db8 {
    void** vtable;
    void* owner;
    UnkMusicState_lfd4db8* current;
    UnkMusicState_lfd4db8* previous;
    u32 count;
    u32 states[0x20];  // UnkMusicState_lfd4db8* entries, 4-byte aligned
    u32 requested;     // 0xa4
    bool locked;       // 0xa8

    UnkMusicMachine_lfd4db8();

    UnkMusicState_lfd4db8** States() { return reinterpret_cast<UnkMusicState_lfd4db8**>(states); }

    void OnEntered(UnkMusicState_lfd4db8* from, UnkMusicState_lfd4db8* to) {
        reinterpret_cast<void (*)(UnkMusicMachine_lfd4db8*, UnkMusicState_lfd4db8*, UnkMusicState_lfd4db8*)>(
            vtable[0x20 / 8])(this, from, to);
    }
    void OnLeaving(UnkMusicState_lfd4db8* from, UnkMusicState_lfd4db8* to) {
        reinterpret_cast<void (*)(UnkMusicMachine_lfd4db8*, UnkMusicState_lfd4db8*, UnkMusicState_lfd4db8*)>(
            vtable[0x28 / 8])(this, from, to);
    }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkMusicState_lfd4db8* state) {
        UnkMusicState_lfd4db8** begin = States();
        UnkMusicState_lfd4db8** end = begin + count;
        for (UnkMusicState_lfd4db8** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }

    UnkMusicState_lfd4db8* Find(u32 id) { return FindStateById(States(), count, id); }

    // Leaves the current state for the one with `id`, unless it is current already.
    void ChangeTo(u32 id) {
        if (current && current->id == id)
            return;
        UnkMusicState_lfd4db8* next = Find(id);
        if (!next)
            return;
        if (current) {
            current->Leave(true);
            OnLeaving(current, next);
        }
        previous = current;
        current = next;
        next->Enter(previous ? previous->id : kNoState_lfd4db8);
        OnEntered(previous, next);
    }

    // Asks for the state with `id` and, unless the machine is locked, enters it now.
    void Request(u32 id) {
        requested = id;
        if (locked)
            return;
        ChangeTo(id);
        requested = kNoState_lfd4db8;
    }
};

struct UnkTunableMusicManager_lfd4db8 : UnkMusicMachine_lfd4db8 {
    u8 pad_0xa9;
    bool field_0xaa;
    f32 field_0xac;
    f32 field_0xb0;
    bool field_0xb4;
    u8 pad_0xb5[0x258 - 0xb5];
    UnkMusicState_lfd4db8 states[3];  // 0x258
    UnkMusicMachine_lfd4db8 tuning;   // 0x2e8
    u8 pad_0x398[0xe30 - 0x398];
    UnkMusicState_lfd4db8 state_0xe30;
    u64 field_0xe60;
    UnkMusicState_lfd4db8 state_0xe68;
    u64 field_0xe98;
    UnkMusicState_lfd4db8 state_0xea0;
    u64 field_0xed0;
    UnkMusicState_lfd4db8 state_0xed8;
    u16 field_0xf08;
    bool field_0xf0a;
};
static_assert(__builtin_offsetof(UnkTunableMusicManager_lfd4db8, field_0xaa) == 0xaa, "layout");
static_assert(__builtin_offsetof(UnkTunableMusicManager_lfd4db8, tuning) == 0x2e8, "layout");
static_assert(__builtin_offsetof(UnkTunableMusicManager_lfd4db8, state_0xed8) == 0xed8, "layout");
static_assert(__builtin_offsetof(UnkTunableMusicManager_lfd4db8, field_0xf0a) == 0xf0a, "layout");

void fn_7100fd4db8(void* self_, bool flag) {
    UnkTunableMusicManager_lfd4db8* self = static_cast<UnkTunableMusicManager_lfd4db8*>(self_);
    self->field_0xac = 0.0f;
    self->field_0xb0 = 1.0f;
    self->field_0xf08 = 0;
    self->field_0xaa = true;
    self->field_0xb4 = false;
    fn_7100fd51a0();

    self->owner = self;
    self->Add(&self->states[0]);
    self->Add(&self->states[1]);
    self->Add(&self->states[2]);
    self->Add(&self->state_0xe30);
    self->Add(&self->state_0xe68);
    self->Add(&self->state_0xea0);
    self->Add(&self->state_0xed8);
    fn_7100fcfe14(&self->states[2]);

    self->tuning.Request(1);
    self->Request(1);
    self->field_0xf0a = flag;
}
