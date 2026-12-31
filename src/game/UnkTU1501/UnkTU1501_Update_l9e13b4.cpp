// Unit 1501 (CSamusMovement): the movement's per-frame update. It runs the base update, counts its
// timers, follows the ignore-jump track, eases a value towards its target, moves the body (slowed
// with the game's slow motion for the player) and copies its transform out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CActorComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSamusMovement_l9e13b4.h"
#include "game/UnkSlomoFlags.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassIgnoreJumpTrack.h"
#include "types.h"

struct UnkMorphBallMovement_01d8;
struct UnkGroundPlayer_b52;
struct UnkContact_ovb0048;
struct UnkMovement_l9e244c;

base::math::Vector3 fn_71010d252c(bool flag, const UnkContact_ovb0048* contact);
struct UnkMovement_l9e1714;
void fn_71009e1714(UnkMovement_l9e1714* self, f32 dt);
void fn_71009e244c(UnkMovement_l9e244c* self, f32 dt);
f32 fn_71010db628(UnkSamusMovement_l9e13b4* self, f32 dt);
void fn_71009e2778(UnkSamusMovement_l9e13b4* self, UnkBody_l9e13b4* body);

void fn_71009e13b4(UnkSamusMovement_l9e13b4* self, f32 dt) {
    fn_71010d7b28(reinterpret_cast<UnkMorphBallMovement_01d8*>(self), dt);
    if (!g_unk_7101d47310->field_0x608)
        return;

    if (self->field_0x5368 >= 0.0f)
        self->field_0x5368 += dt;
    if (self->jump.time < self->jump.limit) {
        self->jump.time += dt;
        if (self->jump.time >= self->jump.limit) {
            self->jump.time = self->jump.limit;
            self->jump.field_0x2e90 = 0.0f;
            self->jump.field_0x2e94 = 0.0f;
        }
    }
    if (self->field_0x51d0 > 0.0f)
        self->field_0x51d0 -= dt;

    fn_71009e1714(reinterpret_cast<UnkMovement_l9e1714*>(self), dt);
    if (!self->owner || !fn_710024fbc8(self))
        return;
    if (self->field_0x51cc)
        fn_71009e1fd4(reinterpret_cast<UnkGroundPlayer_b52*>(self));

    if (self->jump.ignore_jump) {
        UnkTrackQuery query;
        query.cls = fn_7100d0dbe8();
        query.result = nullptr;
        query.value = -1.0f;
        UnkAnimationComponent* animation;
        if (self->owner && (animation = self->owner->animation) &&
            (fn_710117b08c(animation, &query), query.result)) {
            self->jump.ignore_jump = static_cast<CCharClassIgnoreJumpTrack*>(query.result)->bBufferInput;
        } else {
            bool react = fn_71009e9bb8(self);
            self->jump.ignore_jump = false;
            if (react && self->jump.reaction)
                self->jump.reaction->vtable->vf_0x98(self->jump.reaction);
        }
    }

    fn_71009e244c(reinterpret_cast<UnkMovement_l9e244c*>(self), dt);

    if (self->value_time > 0.0f) {
        if (self->value_rate >= 0.0f) {
            f32 step = self->value_rate * dt;
            f32 target = self->next_value;
            f32 value = self->value;
            if (target > value) {
                value += step;
                self->value = target < value ? target : value;
            } else {
                value -= step;
                self->value = target > value ? target : value;
            }
        } else {
            self->value = self->next_value;
        }
        self->value_time -= dt;
    } else {
        f32 target = self->target_source->target;
        f32 value = self->value;
        if (!(value + 0.00001f >= target && value - 0.00001f <= target)) {
            if (self->target_rate >= 0.0f) {
                f32 step = self->target_rate * dt;
                if (target > value) {
                    value += step;
                    self->value = target < value ? target : value;
                } else {
                    value -= step;
                    self->value = target > value ? target : value;
                }
            } else {
                self->value = target;
                self->value_time = -1.0f;
            }
        }
    }

    f32 step = dt;
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0xc8 != 0 || manager->field_0x10c) {
        UnkSlomoFlags* slomo = reinterpret_cast<UnkSlomoFlags*>(&manager->field_0xc4);
        if (slomo->enabled && !slomo->paused &&
            reinterpret_cast<UnkPlayer*>(self->owner) == fn_7100dec788(manager))
            step = fn_71010d6858() * dt;
    }
    fn_7100978aa8(&self->body, self->owner, step);
    self->position = self->body.xform.GetTranslation();
    self->angle = self->body.xform.GetAngle();
    base::math::Vector3 side = fn_71010d252c(self->field_0xf9, reinterpret_cast<const UnkContact_ovb0048*>(self->contact));
    if (self->field_0x6f4)
        fn_71010db628(self, dt);
    fn_71009e2778(self, &self->body);
    fn_71009e29ec(self, &side);
}
