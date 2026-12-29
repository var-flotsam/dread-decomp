// CRodomithonXSuckAttack's unit (tools/tu_map.py unit 986): the attack's end. After the shared attack reset
// (fn_71003609b8) and the AI component's own (fn_71010fa790), unless the owner's frozen component (+0x2c8,
// fn_71007f9f20) holds, the owner's +0x220 is sent a zero under a fixed hash (refl_SendActionToTrack).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/CFrozenComponent.h"
#include "game/UnkAttack.h"
#include "game/UnkRodomithonXSuckAttack.h"
#include "game/UnkTU2702.h"
#include "types.h"

struct UnkSuckAttack_ovb0124;

void fn_7100664aa8(UnkSuckAttack_ovb0124* attack) {
    auto* self = reinterpret_cast<UnkRodomithonXSuckAttack*>(attack);
    void* target = OwnerActor(self)->field_0x220;
    fn_71003609b8(reinterpret_cast<UnkAttackBase*>(self));
    fn_71010fa790(OwnerActor(self)->field_0x240);
    void* frozen = OwnerActor(self)->field_0x2c8;
    if (frozen && fn_71007f9f20(frozen))
        return;
    base::reflection::refl_SendActionToTrack(target, 0x4f36c2305fee37d4, 0xf4061ff25a2163d6, 0, &g_action_blend_time_default,
                                   &g_anim_time_ref_start);
}
