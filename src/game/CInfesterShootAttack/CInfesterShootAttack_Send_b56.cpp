// The same function in the CInfesterShootAttack unit (fn_71005c70e0) and the CNailongThornsAttack
// unit (fn_710060cd30): sends the hash of the string id `id` to the attack's target (+0x58) with
// mode 2 (descriptors as UnkSpitSend, src/game_s2/UnkSpitSend.h; the shape of
// src/game/CAttack/CAttack_Send_b55.cpp's send). Names are placeholders.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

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

void fn_71005c70e0(UnkShootAttack_b56a3* self, const CStrId* id) { Send_b56a3(self, id); }
void fn_710060cd30(UnkShootAttack_b56a3* self, const CStrId* id) { Send_b56a3(self, id); }
