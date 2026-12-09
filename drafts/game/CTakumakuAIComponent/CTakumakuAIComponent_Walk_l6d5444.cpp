// CTakumakuAIComponent unit: the per-frame update that, while the animation plays a push track and
// allows flee walking, sends the "walk" action (unless the root motion moves too far). Names and
// layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CName.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU2702.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkTimerSelf2_r;
void fn_7101110e18(UnkTimerSelf2_r* self, f32 dt);
struct UnkBlackboardOwner_b49;
void fn_7101110d98(f32 value, UnkBlackboardOwner_b49* owner);
bool fn_71006d44c8(char* p0);
f32 fn_7101110d3c(char* p0);
base::math::Vector3 fn_7100714d78(const Transform* self, const base::math::Matrix44* m);
const base::reflection::CClass* fn_7100bf2818();  // CCharClassAllowFleeWalkTrack::refl_GetClass

struct UnkTakumakuOwner_l6d5444 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkTakumakuOwner_l6d5444, animation) == 0x220, "layout");

struct UnkTakumakuAI_l6d5444 {
    u8 pad_0x0[0x30];
    UnkTakumakuOwner_l6d5444* owner;
    u8 pad_0x38[0x1128 - 0x38];
    f32 field_0x1128;
};

void fn_71006d5444(UnkTakumakuAI_l6d5444* self, f32 dt) {
    base::reflection::UnkReflTypeIdArg mode;
    fn_7101110e18(reinterpret_cast<UnkTimerSelf2_r*>(self), dt);
    if (!self->owner)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;

    char* raw = reinterpret_cast<char*>(self);
    f32 t = self->field_0x1128;
    bool active = fn_71006d44c8(raw);
    if (t < 0.5f && active && t > 0.001f) {
        f32 v = fn_7101110d3c(raw);
        fn_7101110d98(v > 1.0f ? v : 1.0f, reinterpret_cast<UnkBlackboardOwner_b49*>(self));
    }

    if (!fn_710117b348(animation, fn_7100d253f8()))
        return;
    if (!(fn_7101110d3c(raw) > 0.001f))
        return;
    if (!fn_710117b348(animation, fn_7100bf2818()))
        return;

    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    fn_7101179d08(animation, &motion, &g_unk_717270ec54);
    if (motion.field_0x6c > 0.0f && motion.mode != 0) {
        base::math::Vector3 angle = self->owner->transform.GetAngle();
        f32 dx = fn_7100714d78(&motion.xform, reinterpret_cast<const base::math::Matrix44*>(&angle)).x;
        f32 limit = 0.0f;
        if (!fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(self), &limit))
            return;
        if (limit < __builtin_fabsf(dx))
            return;
    }

    u64 hash = base::global::CName("walk").hash;
    mode.id = 1;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    if (CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask))
        fn_710117662c(reinterpret_cast<UnkActorTarget*>(animation), 0xc, 0, true, false, -1.0f);
}
