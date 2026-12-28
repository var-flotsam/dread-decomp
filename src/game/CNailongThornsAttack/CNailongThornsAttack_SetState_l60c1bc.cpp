// CNailongThornsAttack's unit. fn_710060c1bc switches the attack to a new state (+0x50) and starts it: each
// state sends one of the unit's string ids to the target (fn_710060cd30, with mode 2), and state 4 picks how the
// thorns come out from the description's mode (+0x110).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNailongAIComponent.h"
#include "game/CNailongThornsAttack.h"
#include "game/UnkActor.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkNailongAI_b59a4;
struct UnkThornsAttack_l60ce44;

void fn_710060ce44(UnkThornsAttack_l60ce44* self, bool flag);
void fn_7100621d38(UnkNailongAI_b59a4* self);

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f4d28;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f4d30;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f4d38;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f4d40;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f4d48;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f4d50;

struct UnkShootAttack_b56a3 {
    u8 pad_0x0[0x58];
    void* target;
};

static inline void Send_b56a3(UnkShootAttack_b56a3* self, const CStrId* id) {
    u64 hash = id->data->Key();
    void* target = self->target;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 2;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
}

void fn_710060cd30(UnkShootAttack_b56a3* self, const CStrId* id) { Send_b56a3(self, id); }

static inline UnkNailongAI_l60d518* CastToNailongAI(ReflectedObject* ai) {
    return fn_710009d50c(ai->refl_GetDynamicClass(), fn_710061f464()) ? static_cast<UnkNailongAI_l60d518*>(ai) : nullptr;
}

// The owner's AI when it is a CNailongAIComponent.
static inline UnkNailongAI_l60d518* NailongAI(UnkThornsAttack_l60d518* self) {
    auto* ai = static_cast<ReflectedObject*>(self->actor->field_0x240);
    return ai ? CastToNailongAI(ai) : nullptr;
}

// The place of `id` among the AI's nodes, 0 when it is not there.
static inline s32 NodeIndex(UnkThornNodes_l60d518& nodes, const CStrId& id) {
    s32 index = 0;
    for (const CStrId& node : nodes) {
        if (node == id)
            return index;
        ++index;
    }
    return 0;
}

static inline void Send(UnkThornsAttack_l60d518* self, CStrId id) {
    fn_710060cd30(reinterpret_cast<UnkShootAttack_b56a3*>(self), &id);
}

// Lets the thorns out of every node at once.
static inline void ShootAll(UnkThornsAttack_l60d518* self, bool at_target) {
    fn_710060ce44(reinterpret_cast<UnkThornsAttack_l60ce44*>(self), at_target);
    fn_7100621d38(reinterpret_cast<UnkNailongAI_b59a4*>(NailongAI(self)));
}

void fn_710060c1bc(UnkThornsAttack_l60d518* self, u32 state) {
    if (self->state == state)
        return;
    self->state = state;
    UnkNailongAI_l60d518* ai = NailongAI(self);
    switch (self->state) {
    case 1:
        self->windup = 0.0f;
        Send(self, g_unk_71726f4d28);
        break;
    case 4:
        if (ai->field_0x148c8 == 0) {
            Send(self, g_unk_71726f4d30);
            ShootAll(self, false);
            break;
        }
        switch (self->owner->field_0x110) {
        case 0:
        case 0x7fffffff:
            Send(self, g_unk_71726f4d30);
            ShootAll(self, false);
            break;
        case 1: {
            UnkActor* target = fn_7100d7c990(self->actor);
            self->forward = !(target->field_0x44 > self->actor->field_0x44);
            self->last_node = self->node =
                NodeIndex(CastToNailongAI(static_cast<ReflectedObject*>(self->actor->field_0x240))->nodes, self->id);
            break;
        }
        case 2:
            Send(self, g_unk_71726f4d30);
            ShootAll(self, true);
            break;
        }
        break;
    case 2:
        Send(self, g_unk_71726f4d40);
        self->wait = 0.0f;
        break;
    case 3:
        Send(self, g_unk_71726f4d48);
        break;
    case 5:
        Send(self, g_unk_71726f4d38);
        break;
    }
}

// Moves on to state 5 (resetting the AI's flags) when the flag at +0x70 is set, else to state 2.
static inline void Finish(UnkThornsAttack_l60d518* self) {
    if (!self->field_0x70) {
        fn_710060c1bc(self, 2);
        return;
    }
    fn_7100621020(reinterpret_cast<UnkNailongAI_b59a4*>(NailongAI(self)));
    fn_710060c1bc(self, 5);
}

// The attack's step to the next state.
void fn_710060d518(UnkThornsAttack_l60d518* self) {
    UnkNailongAI_l60d518* ai = NailongAI(self);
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
            Finish(self);
            break;
        }
        u32 mode = self->owner->field_0x110;
        if (mode == 0 || mode == 0x7fffffff || mode == 2)
            Finish(self);
        break;
    }
    case 5: {
        CStrId id = g_unk_71726f4d50;
        fn_710060cd30(reinterpret_cast<UnkShootAttack_b56a3*>(self), &id);
        break;
    }
    }
}
