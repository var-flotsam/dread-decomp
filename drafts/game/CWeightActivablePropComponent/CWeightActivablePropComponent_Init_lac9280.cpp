// CWeightActivablePropComponent's unit: initialisation. Runs the base method, keeps the object at +0x10 when
// it is a CCharClassWeightActivablePropComponent, wires two callbacks and registers its two listeners in the
// list at +0x150 unless one with the same id is there already. Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkComponent.h"
#include "reflected/CCharClassWeightActivablePropComponent.h"
#include "types.h"

using base::reflection::CClass;

char* fn_7100acb144(char* p0);
char* fn_7100acb148(char* p0);

struct UnkWeightObject_lac9280 {
    void** vtable;
    const CClass* vf_0x0() { return reinterpret_cast<const CClass* (*)(UnkWeightObject_lac9280*)>(vtable[0])(this); }
};

struct UnkWeightDelegate_lac9280 {
    void* object;
    char* (*function)(char*);
};

struct UnkWeightListener_lac9280 {
    u8 pad_0x0[8];
    void* owner_list;
    u32 id;
    u8 pad_0x14[0x30 - 0x14];
};

struct __attribute__((packed)) UnkWeightListenerList_lac9280 {
    u32 count;
    u32 items[32];  // UnkWeightListener_lac9280* entries, 4-byte aligned

    UnkWeightListener_lac9280** Items() { return reinterpret_cast<UnkWeightListener_lac9280**>(items); }

    // Registers `listener` unless one with its id is registered already.
    void Add(void* owner_list, UnkWeightListener_lac9280* listener) {
        UnkWeightListener_lac9280** begin = Items();
        UnkWeightListener_lac9280** end = begin + count;
        for (UnkWeightListener_lac9280** p = begin; p != end; ++p)
            if ((*p)->id == listener->id)
                return;
        listener->owner_list = owner_list;
        *end = listener;
        ++count;
    }
};

struct UnkWeightActivable_lac9280 {
    u8 pad_0x0[0x10];
    UnkWeightObject_lac9280* object;
    u8 pad_0x18[0x30];
    UnkWeightObject_lac9280* field_0x48;
    UnkWeightListener_lac9280 listener_a;  // 0x50
    u8 pad_0x80[0x80 - 0x80];
    UnkWeightDelegate_lac9280 field_0x80;
    u8 pad_0x90[0xc0 - 0x90];
    UnkWeightListener_lac9280 listener_b;  // 0xc0
    u8 pad_0xf0[0xf0 - 0xf0];
    UnkWeightDelegate_lac9280 field_0xf0;
    u8 pad_0x100[0x130 - 0x100];
    u8 list[8];  // 0x130
    void* field_0x138;
    u8 pad_0x140[0x150 - 0x140];
    UnkWeightListenerList_lac9280 listeners;  // 0x150
};
static_assert(__builtin_offsetof(UnkWeightActivable_lac9280, listener_a.id) == 0x60, "id a");
static_assert(__builtin_offsetof(UnkWeightActivable_lac9280, listener_b.id) == 0xd0, "id b");
static_assert(__builtin_offsetof(UnkWeightActivable_lac9280, field_0x80) == 0x80, "cb a");
static_assert(__builtin_offsetof(UnkWeightActivable_lac9280, field_0xf0) == 0xf0, "cb b");
static_assert(__builtin_offsetof(UnkWeightActivable_lac9280, listeners) == 0x150, "listeners");

bool fn_7100ac9280(UnkWeightActivable_lac9280* self, void* arg) {
    fn_71010c41bc(reinterpret_cast<UnkBaseComponent*>(self), arg);
    UnkWeightObject_lac9280* object = self->object;
    UnkWeightObject_lac9280* typed = nullptr;
    if (object && fn_710009d50c(object->vf_0x0(), CCharClassWeightActivablePropComponent::refl_GetClass()))
        typed = object;
    self->field_0x48 = typed;
    self->field_0xf0 = {self, fn_7100acb148};
    self->field_0x80 = {self, fn_7100acb144};
    self->field_0x138 = self;
    self->listeners.Add(self->list, &self->listener_a);
    self->listeners.Add(self->list, &self->listener_b);
    return true;
}
