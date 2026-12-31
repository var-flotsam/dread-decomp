// CWeightActivablePropComponent's unit: the component's constructor; the base part, the two states, the state
// machine, the animation listener and the blackboard ids, then its own vf_0x18.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCallbackStateFields.h"
#include "game/CComponent.h"
#include "game/CWeightActivablePropComponent.h"
#include "game/UnkListenerBuild_7101a22d48.h"
#include "types.h"

struct UnkWeightList;
void fn_7100acac2c(UnkWeightList* self);

extern void* g_unk_7101a973c8[];  // the states' vtable

struct UnkWeightActivable {
    void** vtable;
    u8 pad_0x8[0x38];
    void** field_0x40;
    u8 pad_0x48[8];
    UnkCallbackStateFields states[2];  // 0x50
    void** field_0x130;  // the state machine (0xb0 bytes)
    void* field_0x138;
    void* field_0x140;
    void* field_0x148;
    u32 field_0x150;
    u8 pad_0x154[0x1d4 - 0x154];
    u32 field_0x1d4;
    bool field_0x1d8;
    bool field_0x1d9;
    UnkListener_7101a22d48 listener;  // 0x1e0
    u8 list[8];                       // 0x200
};
static_assert(__builtin_offsetof(UnkWeightActivable, field_0x1d4) == 0x1d4, "layout");
static_assert(__builtin_offsetof(UnkWeightActivable, list) == 0x200, "layout");

static inline void InitState(UnkCallbackStateFields* state, u32 id) {
    state->owner = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a973c8 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

void fn_7100acae80(UnkWeightActivable* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = g_unk_7101a971b8 + 2;
    self->field_0x40 = g_unk_7101a971b8 + 0x34;

    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);

    self->field_0x138 = nullptr;
    self->field_0x130 = g_unk_7101a97478 + 2;
    self->field_0x140 = nullptr;
    self->field_0x148 = nullptr;
    self->field_0x150 = 0;
    self->field_0x1d4 = 3;
    self->field_0x1d8 = false;
    self->field_0x1d9 = false;

    BuildListener_7101a22d48(&self->listener);
    fn_7100acac2c(reinterpret_cast<UnkWeightList*>(self->list));
    reinterpret_cast<void (*)(UnkWeightActivable*)>(self->vtable[3])(self);
}
