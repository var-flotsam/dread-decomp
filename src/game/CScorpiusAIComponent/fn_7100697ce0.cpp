// CScorpiusAIComponent unit: an attack has started. The defensive spike ball prick (+0x14a60) sets the weak point's
// health again and the head to 2; the others but the tail smash (+0x14ab8), in stage 2, turn the camouflage on when the
// boss's remaining life allows it; the tail smash clears +0x14cd4 when the target is behind the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CBossAIComponent.h"
#include "game/CCharClassLifeComponent.h"
#include "game/CScorpiusAIComponent.h"
#include "game/CScorpiusAIComponentLayout.h"
#include "game/UnkActor.h"
#include "types.h"

// The tunables block as this function reads it.
struct UnkScorpiusTunables_l697ce0 {
    u8 pad_0x0[0x1d8];
    f32 duration;  // 0x1d8
};

// What the owner's component at +0x1b8 is read for.
struct UnkScorpiusMovement_l697ce0 {
    u8 pad_0x0[0x54];
    f32 distance;  // 0x54
};

struct UnkVec3_l697ce0 {
    f32 x, y, z;
    UnkVec3_l697ce0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

inline UnkVec3_l697ce0 operator-(const UnkVec3_l697ce0& a, const UnkVec3_l697ce0& b) {
    return UnkVec3_l697ce0(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline f32 Dot(const UnkVec3_l697ce0& a, const UnkVec3_l697ce0& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// The translation column of an actor's transform.
static inline UnkVec3_l697ce0 Position(const UnkActor* actor) {
    return UnkVec3_l697ce0(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

struct UnkScorpiusAI_l692a98;
void CScorpiusAIComponent_SetPartColorFromCubedAmount(UnkScorpiusAI_l692a98* self, f32 amount);
void fn_71006920f8(CScorpiusAIComponent* self, s32 id, s32* mode, u8* out, bool flag);

void fn_7100697ce0(CScorpiusAIComponent* self, UnkScorpiusState* state) {
    fn_71003ad414(self);
    if (state == &self->start_state) {
        f32 duration = reinterpret_cast<const UnkScorpiusTunables_l697ce0&>(g_tunable_char_class_life_component).duration;
        self->timer = duration;
        CScorpiusAIComponent_SetPartColorFromCubedAmount(reinterpret_cast<UnkScorpiusAI_l692a98*>(self), self->timer / duration);
        self->field_0x14cc0 = false;
        if (self->mode != 2)
            self->field_0x14cb8 = 0;
        fn_71006920f8(self, 2, &self->mode, self->field_0x14c48, false);
        f32 blend = self->mode == 3 ? 1.0f : self->mode == 2 ? 0.5f : 0.0f;
        self->blend = blend <= 0.0f ? 0.0f : blend;
        self->attack_count++;
    } else if (state != &self->turn_state && self->phase == 2) {
        f32 distance = reinterpret_cast<UnkScorpiusMovement_l697ce0*>(self->entity->field_0x1b8)->distance;
        bool attack = false;
        if (self->attack_count == 1) {
            if (self->field_0x14cc8 > 250.0f)
                attack = distance <= 750.0f;
            else
                attack = distance <= 1900.0f;
        } else if (self->attack_count == 2) {
            if (self->field_0x14cc4 >= 400.0f) {
                if (self->field_0x14cc8 > 250.0f)
                    attack = distance <= 650.0f && distance >= 300.0f;
                else
                    attack = distance <= 750.0f;
            }
        }
        if (attack)
            fn_71006935a4(self, true, true);
    }

    if (state == &self->turn_state) {
        UnkActor* target = fn_7100d7c990(self->entity);
        UnkVec3_l697ce0 to_target = Position(target) - Position(self->entity);
        const base::math::Matrix44& m = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->entity->field_0x38));
        UnkVec3_l697ce0 forward(m.m[2], m.m[6], m.m[10]);
        if (Dot(to_target, forward) < 0.0f)
            self->field_0x14cd4 = 0;
    } else if (state != &self->start_state && self->phase == 2) {
        self->field_0x14d84++;
    }
}
