// The same function in the CInfesterShootAttack unit (fn_71005c70e0) and the CNailongThornsAttack
// unit (fn_710060cd30): sends the hash of the string id `id` to the attack's target (+0x58) with
// mode 2 (descriptors as UnkSpitSend, src/game_s2/UnkSpitSend.h; the shape of
// src/game/CAttack/CAttack_Send_b55.cpp's send). Names are placeholders.
// fn_71005c6ffc, CInfesterShootAttack's state change, matches only beside fn_71005c70e0: it stores a new state
// (+0x30) and, on entering state 2 when the owner's AI component (+0x240) is a CInfesterAIComponent, sends the
// attack a copy of the string id g_unk_71726ebbf0.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"
#include "base/reflection/CClass.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkShootAttack_b56a3 {
    u8 pad_0x0[0x58];
    void* target;
};

struct UnkInfesterComponents_l5c6ffc {
    u8 pad_0x0[0x240];
    ReflectedObject* field_0x240;
};

struct UnkInfesterAttack_l5c6ffc {
    u8 pad_0x0[8];
    UnkInfesterComponents_l5c6ffc* owner;
    u8 pad_0x10[0x30 - 0x10];
    s32 state;
};

extern CStrId g_unk_71726ebbf0 __attribute__((visibility("hidden")));

static inline void Send_b56a3(UnkShootAttack_b56a3* self, const CStrId* id) {
    u64 hash = id->data->Key();
    void* target = self->target;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 2;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

void fn_71005c70e0(UnkShootAttack_b56a3* self, const CStrId* id) { Send_b56a3(self, id); }
void fn_710060cd30(UnkShootAttack_b56a3* self, const CStrId* id) { Send_b56a3(self, id); }

void fn_71005c6ffc(UnkInfesterAttack_l5c6ffc* self, s32 state) {
    if (self->state == state)
        return;
    self->state = state;
    if (state != 2)
        return;
    ReflectedObject* ai = self->owner->field_0x240;
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005ca678())) {
        const CStrId id(g_unk_71726ebbf0);
        fn_71005c70e0(reinterpret_cast<UnkShootAttack_b56a3*>(self), &id);
    }
}

// CNailongThornsAttack's update (here because it calls fn_710060cd30 above).
struct UnkNailongAI_b59a4;

void fn_7100621020(UnkNailongAI_b59a4* self);

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f4d50;

struct UnkNailongAI_l60d518 {
    u8 pad_0x0[0x148c8];
    u32 field_0x148c8;
};

struct UnkThornsActor_l60d518 {
    u8 pad_0x0[0x240];
    ReflectedObject* field_0x240;
};

struct UnkThornsOwner_l60d518 {
    u8 pad_0x0[0x110];
    u32 field_0x110;
};

struct UnkThornsAttack_l60d518 {
    u8 pad_0x0[0x8];
    UnkThornsActor_l60d518* actor;  // 0x8
    u8 pad_0x10[0x18];
    UnkThornsOwner_l60d518* owner;  // 0x28
    u8 pad_0x30[0x20];
    u32 state;  // 0x50
    u8 pad_0x54[0x1c];
    bool field_0x70;
};

void fn_710060c1bc(UnkThornsAttack_l60d518* self, u32 state);

static inline UnkNailongAI_l60d518* GetAI_l60d518(UnkThornsAttack_l60d518* self) {
    ReflectedObject* component = self->actor->field_0x240;
    if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710061f464()))
        return reinterpret_cast<UnkNailongAI_l60d518*>(component);
    return nullptr;
}

// Moves on to state 5 (resetting the AI's flags) when the flag at +0x70 is set, else to state 2.
static inline void Finish_l60d518(UnkThornsAttack_l60d518* self) {
    if (!self->field_0x70) {
        fn_710060c1bc(self, 2);
        return;
    }
    fn_7100621020(reinterpret_cast<UnkNailongAI_b59a4*>(GetAI_l60d518(self)));
    fn_710060c1bc(self, 5);
}

void fn_710060d518(UnkThornsAttack_l60d518* self) {
    UnkNailongAI_l60d518* ai = GetAI_l60d518(self);
    switch (self->state) {
    case 0:
    case 3:
        fn_710060c1bc(self, 1);
        break;
    case 2:
        fn_710060c1bc(self, 3);
        break;
    case 4: {
        if (ai->field_0x148c8 == 0) {
            Finish_l60d518(self);
            break;
        }
        u32 ownerState = self->owner->field_0x110;
        if (ownerState == 0 || ownerState == 0x7fffffff || ownerState == 2)
            Finish_l60d518(self);
        break;
    }
    case 5: {
        CStrId id = g_unk_71726f4d50;
        fn_710060cd30(reinterpret_cast<UnkShootAttack_b56a3*>(self), &id);
        break;
    }
    }
}
