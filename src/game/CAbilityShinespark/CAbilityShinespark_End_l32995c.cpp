// CAbilityShinespark's unit: the ability's end. After CAbility's, resets the movement's collider, sends the movement
// a request when the spark was in state 4 or 5, switches the state machine (+0x6a0) to state 1, resets the model
// colours and restores the fade and the name of a cool shinespark.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/AnimTime.h"
#include "game/CAbility.h"
#include "game/CAbilityGhostAura.h"
#include "game/CSamusModelUpdaterComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkAccessTarget_la70e48;
struct UnkCoolShinesparkMask_ovb0137;
void fn_710032a3b4(ReflectedObject* ability, const UnkCoolShinesparkMask_ovb0137* allowed_a, const UnkCoolShinesparkMask_ovb0137* allowed_b, bool flag);

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b09a8;
extern const u8 g_unk_7101648f08[] __attribute__((visibility("hidden")));
extern const u8 g_unk_7101648f18[] __attribute__((visibility("hidden")));

// A flag set as the ability takes it: the bits, 8-byte aligned.
struct alignas(8) UnkCoolShinesparkMask_ovb0137 {
    u32 bits;
    u8 pad_0x4[0x4];
};

// The request handed to the movement: which state it asks for is in its vtable.
struct UnkReqBase_l32995c {
    void* vtable;
    UnkReqBase_l32995c() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkReqSpeed_l32995c {
    f32 x;
    f32 y;
};

struct UnkRequest_l32995c : UnkReqBase_l32995c {
    ActionInsertRequest params;
    u32 mode;
    UnkReqSpeed_l32995c speed;
    u32 field_0x44;

    UnkRequest_l32995c(const ActionBlendTime& time, const AnimTimeRef& start, void* state_vtable)
        : params(time, start, base::global::timeline::AllLayers().bits) {
        mode = 3;
        speed = UnkReqSpeed_l32995c();
        field_0x44 = 0;
        vtable = state_vtable;
    }
};

struct UnkShinesparkMovement_l32995c;
struct UnkShinesparkMovementVtable_l32995c {
    void* pad_0x0[0x2a8 / 8];
    void* (*vf_0x2a8)(UnkShinesparkMovement_l32995c* self);
    void (*vf_0x2b0)(UnkShinesparkMovement_l32995c* self, void* value);
};

struct UnkShinesparkMovement_l32995c {
    UnkShinesparkMovementVtable_l32995c* vtable;
    u8 pad_0x8[0xf9 - 0x8];
    bool field_0xf9;
};

struct UnkShinesparkBody_l32995c;
struct UnkShinesparkBodyVtable_l32995c {
    void* pad_0x0[0x200 / 8];
    bool (*vf_0x200)(UnkShinesparkBody_l32995c* self, const f32* pos, void* a, u32 b, void* c, u32 d);
};

struct UnkShinesparkBody_l32995c {
    UnkShinesparkBodyVtable_l32995c* vtable;
    u8 pad_0x8[0x3cc - 0x8];
    u32 field_0x3cc;
};

struct UnkShinesparkActor_l32995c;
struct UnkShinesparkActorVtable_l32995c {
    void* pad_0x0[0xd0 / 8];
    void (*vf_0xd0)(UnkShinesparkActor_l32995c* self, const f32* pos, bool flag);
};

struct UnkShinesparkActor_l32995c {
    UnkShinesparkActorVtable_l32995c* vtable;
    u8 pad_0x8[0x44 - 0x8];
    f32 field_0x44;
    u8 pad_0x48[0x54 - 0x48];
    f32 field_0x54;
    u8 pad_0x58[0x64 - 0x58];
    f32 field_0x64;
    u8 pad_0x68[0x1f8 - 0x68];
    UnkShinesparkBody_l32995c* body;  // 0x1f8
    u8 pad_0x200[0x208 - 0x200];
    UnkShinesparkMovement_l32995c* movement;  // 0x208
    u8 pad_0x210[0x2a0 - 0x210];
    UnkCollisionContainer* collision;  // 0x2a0
};

struct UnkShinesparkLink_l32995c {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l32995c* actor;  // 0x30
    u8 pad_0x38[0xd2 - 0x38];
    bool field_0xd2;
};

struct UnkShinesparkState_l32995c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkShinesparkMachine_l32995c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkShinesparkState_l32995c* previous, UnkShinesparkState_l32995c* next);
    virtual void vf_0x28(UnkShinesparkState_l32995c* current, UnkShinesparkState_l32995c* next);

    u64 field_0x8;
    UnkShinesparkState_l32995c* current;
    UnkShinesparkState_l32995c* previous;
    u32 count;
    u8 storage[16 * sizeof(UnkShinesparkState_l32995c*)];
    s32 pending;
    bool busy;

    UnkShinesparkState_l32995c** begin() { return reinterpret_cast<UnkShinesparkState_l32995c**>(storage); }
    UnkShinesparkState_l32995c** end() { return begin() + count; }

    UnkShinesparkState_l32995c* Find(s32 id) {
        UnkShinesparkState_l32995c** it = begin();
        for (; it != end(); ++it) {
            if ((*it)->id == id)
                break;
        }
        return it != end() ? *it : nullptr;
    }

    bool IsInState(s32 id) const { return current && current->id == id; }

    void Request(s32 id) {
        pending = id;
        if (busy)
            return;
        if (!current || current->id != id) {
            if (UnkShinesparkState_l32995c* next = Find(id)) {
                if (current) {
                    current->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : 6);
                vf_0x20(previous, next);
            }
        }
        pending = 6;
    }
};

struct UnkShinesparkShot_l329f74;
struct UnkShinesparkSelf_l32995c;
struct UnkShinesparkVtable_l32995c {
    void* pad_0x0[0xa0 / 8];
    void (*vf_0xa0)(UnkShinesparkSelf_l32995c* self, bool flag);
};
void fn_7100329f74(UnkShinesparkShot_l329f74* self);

struct UnkShinesparkSelf_l32995c {
    UnkShinesparkVtable_l32995c* vtable;
    u8 pad_0x8[0xc0 - 0x8];
    UnkShinesparkLink_l32995c* link;  // 0xc0
    u8 pad_0xc8[0xdc - 0xc8];
    bool field_0xdc;
    bool field_0xdd;
    u8 pad_0xde[0x410 - 0xde];
    u32 field_0x410;
    u8 pad_0x414[0x441 - 0x414];
    bool field_0x441;
    u8 pad_0x442[0x448 - 0x442];
    CStrId field_0x448;
    u8 pad_0x450[0x6a0 - 0x450];
    UnkShinesparkMachine_l32995c machine;  // 0x6a0
};
static_assert(__builtin_offsetof(UnkShinesparkSelf_l32995c, machine) == 0x6a0, "layout");
static_assert(__builtin_offsetof(UnkShinesparkSelf_l32995c, field_0x448) == 0x448, "layout");

struct UnkModelHolder_l32995c {
    u8 pad_0x0[0x10];
    struct UnkModelActor_l32995c* actor;  // 0x10
};

struct UnkModelActor_l32995c {
    u8 pad_0x0[0x228];
    ReflectedObject* model_updater;  // 0x228
};

struct UnkModelManager_l32995c {
    u8 pad_0x0[0x29a0];
    UnkModelHolder_l32995c* holder;  // 0x29a0
};

static inline void ResetModelColour(ReflectedObject* comp) {
    if (comp && fn_710009d50c(comp->refl_GetDynamicClass(), fn_7100939af4()))
        fn_710093adc0(comp, g_unk_7101648f08, g_unk_7101648f18, 0.2f);
}

void fn_710032995c(UnkShinesparkSelf_l32995c* self, s32 reason) {
    fn_71002fa068(reinterpret_cast<UnkSmLockon_A1_b64*>(self), reason);  // CAbility's end
    UnkShinesparkMovement_l32995c* movement = self->link->actor->movement;
    if (movement) {
        void* value = movement->vtable->vf_0x2a8(movement);
        movement->vtable->vf_0x2b0(movement, value);
        if (!self->machine.IsInState(5)) {
            UnkShinesparkActor_l32995c* actor = self->link->actor;
            UnkShinesparkBody_l32995c* body = actor->body;
            f32 x = actor->field_0x44;
            f32 y = actor->field_0x54;
            f32 z = actor->field_0x64;
            f32 position[3] = {x, y, z};
            UnkShinesparkBodyVtable_l32995c* body_vtable = body->vtable;
            u32 body_id = body->field_0x3cc;
            if (body_vtable->vf_0x200(body, position, nullptr, body_id, nullptr, 3)) {
                UnkShinesparkActor_l32995c* target = self->link->actor;
                target->vtable->vf_0xd0(target, position, true);
            }
        }
    }
    if ((self->machine.IsInState(5) || self->machine.IsInState(4)) && movement) {
        if (movement->field_0xf9) {
            if (UnkCollisionObject* object = fn_71008640a4(self->link->actor->collision, &g_unk_71726b09a8))
                movement->vtable->vf_0x2b0(movement, object);
            UnkRequest_l32995c request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                       g_unk_7101a22ce8 + 0x10);
            fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &request);
        } else {
            UnkRequest_l32995c request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                       reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
            fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(movement), &request);
        }
    }
    if (self->field_0xdd && (!self->field_0xdc || !self->link->field_0xd2)) {
        fn_7100329f74(reinterpret_cast<UnkShinesparkShot_l329f74*>(self));
        self->vtable->vf_0xa0(self, true);
    }
    self->machine.Request(1);
    ResetModelColour(reinterpret_cast<UnkModelActor_l32995c*>(fn_7100defcd4(g_unk_7101d47310))->model_updater);
    ResetModelColour(reinterpret_cast<UnkModelManager_l32995c*>(g_unk_7101d47310)->holder->actor->model_updater);
    if (self->field_0x441) {
        UnkCoolShinesparkMask_ovb0137 mask_a;
        mask_a.bits = base::reflection::refl_GetZeroValue<0x71726b0940>();
        UnkCoolShinesparkMask_ovb0137 mask_b;
        mask_b.bits = base::reflection::refl_GetZeroValue<0x71726b0950>();
        fn_710032a3b4(reinterpret_cast<ReflectedObject*>(self), &mask_a, &mask_b, true);
        self->field_0x410 = 0;
        fn_7100df6c78(g_unk_7101d47310, 1.0f, 0.2f);
        self->field_0x441 = false;
        self->field_0x448 = CStrId::Empty();
    }
}
