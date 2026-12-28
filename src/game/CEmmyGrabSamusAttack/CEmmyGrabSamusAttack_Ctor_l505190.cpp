// CEmmyGrabSamusAttack's unit (tools/tu_map.py unit 800): the attack's constructor. After CAttack's part it
// sets up the grab's state machine and its thirteen states, the listener and the defaults, then creates the two
// effects, hidden and with their first two parts switched off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTU252.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;

extern void* g_unk_7101a477e0[];  // the attack's vtable
extern void* g_unk_7101a478d8[];  // the state machine's vtable
extern void* g_unk_7101a47918[];  // the states' vtable

struct UnkGrabMachine_l505190;

struct UnkGrabStateDelegate_l505190 {
    void* object;
    void (*function)();
};

struct UnkGrabState_l505190 {
    void** vtable;
    UnkGrabMachine_l505190* machine;
    u32 id;
    u64 field_0x18;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    UnkGrabStateDelegate_l505190 field_0x30;
    UnkGrabStateDelegate_l505190 field_0x40;
    UnkGrabStateDelegate_l505190 field_0x50;
    u64 field_0x60;
    u64 field_0x68;
};
static_assert(sizeof(UnkGrabState_l505190) == 0x70, "layout");

struct UnkGrabMachine_l505190 {
    void** vtable;
    void* owner;
    UnkGrabState_l505190* current;
    UnkGrabState_l505190* previous;
    u32 count;
    u32 states[0x20];  // UnkGrabState_l505190* entries, 4-byte aligned
    u32 pending;
    bool busy;
    bool field_0xa9;
};
static_assert(sizeof(UnkGrabMachine_l505190) == 0xb0, "layout");

struct UnkGrabListener_l505190 {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    void* owner;
};

struct UnkGrabBlend_l505190 {
    f32 scale;
    f32 values[7];
};

struct UnkGrabAttack_l505190 {
    void** vtable;
    u8 pad_0x8[0x20];
    UnkGrabMachine_l505190 machine;    // 0x28
    u64 field_0xd8;                    // 0xd8
    UnkGrabListener_l505190 listener;  // 0xe0
    UnkGrabState_l505190 states[13];   // 0x100
    bool field_0x6b0;
    bool field_0x6b1;
    bool interpolating;  // 0x6b2
    f32 timer;           // 0x6b4
    f32 field_0x6b8;
    f32 countdown;  // 0x6bc
    f32 field_0x6c0;
    f32 field_0x6c4;
    f32 field_0x6c8;
    f32 field_0x6cc;
    f32 field_0x6d0;
    f32 level;                 // 0x6d4
    CVector3D remaining;       // 0x6d8
    CVector3D velocity;        // 0x6e4
    UnkSceneObject* effect_a;  // 0x6f0
    UnkSceneObject* effect_b;  // 0x6f8
    bool field_0x700[4];
    f32 field_0x704[18];
    CVector3D target;  // 0x74c
    u64 field_0x758[2];
    UnkGrabBlend_l505190 blend;  // 0x768
    u8 pad_0x788[8];
    bool field_0x790;
    u64 field_0x798;
    CStrId name;   // 0x7a0
    void* effect;  // 0x7a8
    bool field_0x7b0;
    bool field_0x7b1;
    bool field_0x7b2;
    u32 field_0x7b4;
    u32 field_0x7b8;
};
static_assert(__builtin_offsetof(UnkGrabAttack_l505190, states) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkGrabAttack_l505190, effect_a) == 0x6f0, "layout");
static_assert(__builtin_offsetof(UnkGrabAttack_l505190, name) == 0x7a0, "layout");
static_assert(__builtin_offsetof(UnkGrabAttack_l505190, field_0x7b4) == 0x7b4, "layout");

static inline void InitState(UnkGrabState_l505190* state, u32 id) {
    state->machine = nullptr;
    state->id = id;
    state->field_0x18 = 0;
    state->field_0x20 = 0;
    state->field_0x28 = 2;
    state->field_0x2c = 1;
    state->vtable = g_unk_7101a47918 + 2;
    state->field_0x30 = {nullptr, nullptr};
    state->field_0x40 = {nullptr, nullptr};
    state->field_0x50 = {nullptr, nullptr};
    state->field_0x60 = 0;
    state->field_0x68 = 0;
}

// Creates an effect in the render manager's pool and registers it, hidden, with its first two parts off.
static inline void CreateEffect(UnkSceneObject*& effect) {
    UnkRenderManager* manager = g_unk_7101d47300;
    UnkSceneObject* object = nullptr;
    fn_7100149930(manager->field_0x218, nullptr, &object, &g_empty_str_id);
    fn_7100219ae0(manager, object ? &object->field_0x8 : nullptr, 0);
    effect = object;
    fn_7100149490(object, false);
    fn_71001beee4(effect->field_0x130, true);
    fn_71001be430(effect->field_0x130, 0, false);
    fn_71001be430(effect->field_0x130, 1, false);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100505190(UnkGrabAttack_l505190* self) {
    fn_710036069c(self);
    self->vtable = g_unk_7101a477e0 + 2;

    UnkGrabMachine_l505190& machine = self->machine;
    machine.owner = nullptr;
    machine.vtable = g_unk_7101a478d8 + 2;
    machine.current = nullptr;
    machine.previous = nullptr;
    machine.count = 0;
    machine.pending = 14;
    machine.busy = false;
    machine.field_0xa9 = false;

    self->field_0xd8 = 0;
    self->listener.field_0x8 = 0;
    self->listener.field_0x10 = 0;
    self->listener.owner = nullptr;
    self->listener.vtable = g_unk_7101a22d48 + 2;

    InitState(&self->states[0], 1);
    InitState(&self->states[1], 2);
    InitState(&self->states[2], 3);
    InitState(&self->states[3], 4);
    InitState(&self->states[4], 5);
    InitState(&self->states[5], 6);
    InitState(&self->states[6], 7);
    InitState(&self->states[7], 8);
    InitState(&self->states[8], 9);
    InitState(&self->states[9], 10);
    InitState(&self->states[10], 11);
    InitState(&self->states[11], 12);
    InitState(&self->states[12], 13);

    self->field_0x6b0 = false;
    self->field_0x6b1 = false;
    self->interpolating = false;
    self->timer = 0.0f;
    self->field_0x6b8 = -1.0f;
    self->countdown = -1.0f;
    self->field_0x6c0 = -1.0f;
    self->field_0x6c4 = -1.0f;
    self->field_0x6c8 = -1.0f;
    self->field_0x6cc = -1.0f;
    self->field_0x6d0 = -1.0f;
    self->level = 1.0f;
    self->remaining = CVector3D{0.0f, 0.0f, 0.0f};
    self->velocity = CVector3D{0.0f, 0.0f, 0.0f};
    self->effect_a = nullptr;
    self->effect_b = nullptr;
    for (bool& flag : self->field_0x700)
        flag = false;
    for (f32& value : self->field_0x704)
        value = 0.0f;
    self->target = CVector3D{0.0f, 0.0f, 0.0f};
    self->field_0x758[0] = 0;
    self->field_0x758[1] = 0;
    self->blend.scale = 1.0f;
    self->blend.values[0] = 0.0f;
    self->blend.values[1] = 0.0f;
    self->blend.values[2] = 0.0f;
    self->blend.values[3] = 0.0f;
    self->blend.values[4] = 0.0f;
    self->blend.values[5] = 0.0f;
    self->blend.values[6] = 0.0f;
    self->field_0x798 = 0;
    self->field_0x790 = false;

    self->name.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->name.data = &g_string_pool->empty;

    self->effect = nullptr;
    self->field_0x7b0 = false;
    self->field_0x7b1 = false;
    self->field_0x7b2 = false;

    CreateEffect(self->effect_b);
    CreateEffect(self->effect_a);
    self->field_0x7b4 = 0;
    self->field_0x7b8 = 0;
}
