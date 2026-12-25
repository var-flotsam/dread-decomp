// CCooldownXBossStrongWhipAttack's unit (tools/tu_map.py): after the base update, while the timer at
// +0x70 is not negative it counts down (only when fn_7101161088 holds for the actor's +0x1c0 object);
// once it runs out (or straight away otherwise) the owner's (+0x8) sub-object at +0x220 is sent a zero
// (refl_SendActionToTrack) and the timer is set to -1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "game/CCooldownXBossAttack.h"
#include "game/CLifeComponent.h"
#include "game/UnkActor.h"
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"


struct UnkWhipSend_b58;

struct UnkWhipSendOwner_b58 {
    u8 pad_0x0[0x220];
    void* field_0x220;
};

struct UnkWhipSend_b58 {
    u8 pad_0x0[0x8];
    UnkWhipSendOwner_b58* owner;
    u8 pad_0x10[0x60];
    f32 timer;
};

void CCooldownXBossStrongWhipAttack_UpdateCountdownAndEmitOnExpiry(UnkWhipSend_b58* self, f32 dt) {
    fn_71004c1968(self, dt);
    if (!(self->timer >= 0.0f))
        return;
    UnkActor* actor = fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner));
    if (fn_7101161088(actor->field_0x1c0)) {
        f32 t = self->timer - dt;
        self->timer = t;
        if (!(t <= 0.0f))
            return;
    }
    void* target = self->owner->field_0x220;
    if (!target)
        return;
    base::reflection::refl_SendActionToTrack(target, 0xf589ba7b0e4e0272, 0xf4061ff25a2163d6, 0, &g_action_blend_time_default,
                                   &g_anim_time_ref_start);
    self->timer = -1.0f;
}
