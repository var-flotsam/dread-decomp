// CWeightActivablePropComponent's unit: initialisation. Runs the base method, keeps the object at +0x10 when
// it is a CCharClassWeightActivablePropComponent, binds two state callbacks and registers both states on the
// state machine (+0x130).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkComponent.h"
#include "reflected/CCharClassWeightActivablePropComponent.h"
#include "types.h"

char* fn_7100acb144(char* p0);
char* fn_7100acb148(char* p0);

struct UnkWeightMachine_lac9280;

struct UnkWeightDelegate_lac9280 {
    void* object;
    char* (*function)(char*);
};

struct UnkWeightState_lac9280 {
    void** vtable;
    UnkWeightMachine_lac9280* machine;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];
    UnkWeightDelegate_lac9280 field_0x30;
    u8 pad_0x40[0x70 - 0x40];
};
static_assert(sizeof(UnkWeightState_lac9280) == 0x70, "layout");

struct UnkWeightMachine_lac9280 {
    void** vtable;
    void* owner;
    UnkWeightState_lac9280* current;
    UnkWeightState_lac9280* previous;
    u32 count;
    u32 states[0x20];  // UnkWeightState_lac9280* entries, 4-byte aligned
    UnkWeightState_lac9280** States() { return reinterpret_cast<UnkWeightState_lac9280**>(states); }

    // Registers `state` unless one with its id is registered already.
    void Add(UnkWeightState_lac9280* state) {
        UnkWeightState_lac9280** begin = States();
        UnkWeightState_lac9280** end = begin + count;
        for (UnkWeightState_lac9280** p = begin; p != end; ++p)
            if ((*p)->id == state->id)
                return;
        state->machine = this;
        *end = state;
        ++count;
    }
};

struct UnkWeightActivable_lac9280 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;
    u8 pad_0x18[0x30];
    base::reflection::ReflectedObject* field_0x48;
    UnkWeightState_lac9280 states[2];  // 0x50
    UnkWeightMachine_lac9280 machine;  // 0x130
};
static_assert(__builtin_offsetof(UnkWeightActivable_lac9280, machine) == 0x130, "layout");

bool fn_7100ac9280(UnkWeightActivable_lac9280* self, void* arg) {
    fn_71010c41bc(reinterpret_cast<UnkBaseComponent*>(self), arg);
    base::reflection::ReflectedObject* object = self->object;
    base::reflection::ReflectedObject* typed = nullptr;
    if (object &&
        fn_710009d50c(object->refl_GetDynamicClass(), CCharClassWeightActivablePropComponent::refl_GetClass()))
        typed = object;
    self->field_0x48 = typed;
    self->machine.owner = self;
    self->states[0].field_0x30 = {self, fn_7100acb144};
    self->states[1].field_0x30 = {self, fn_7100acb148};
    for (int i = 0; i < 2; ++i)
        self->machine.Add(&self->states[i]);
    return true;
}
