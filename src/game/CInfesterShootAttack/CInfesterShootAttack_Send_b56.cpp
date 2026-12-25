// The CInfesterShootAttack unit's send (fn_71005c70e0; fn_710060cd30 is the CNailongThornsAttack unit's copy):
// sends the hash of the string id `id` to the attack's target (+0x58) with mode 2 (descriptors as UnkSpitSend,
// src/game_s2/UnkSpitSend.h; the shape of src/game/CAttack/CAttack_Send_b55.cpp's send).
// fn_71005c6ffc, CInfesterShootAttack's state change, matches only beside fn_71005c70e0: it stores a new state
// (+0x30) and, on entering state 2 when the owner's AI component (+0x240) is a CInfesterAIComponent, sends the
// attack a copy of the string id g_unk_71726ebbf0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
