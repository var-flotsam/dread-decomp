// CChozoCommanderHypersparkAttack's unit (tools/tu_map.py): the attack's update. Steps the commander through the
// wind-up, the dash and the landing by playing each stage's action, reports the distance left to the owner's
// effect sink and runs the base update.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkEffectSink;
struct UnkKiCounter_l42f13c;

void fn_710042bb44(UnkKiCounter_l42f13c* self, f32 dt);  // The base's update.

// The directions to the right and to the left.
extern const CVector3D g_unk_7101649458 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_7101649464 __attribute__((visibility("hidden")));

struct UnkHypersparkTunables_l42d044 {
    u8 pad_0x0[0xfc];
    f32 windup_time;  // 0xfc
    u8 pad_0x100[0x104 - 0x100];
    f32 follow_chance;  // 0x104
};

enum UnkHypersparkStage_l42d044 : s32 {
    kWindUp = 0,
    kDash = 2,
    kStrike = 3,
    kFall = 4,
    kEnd = 5,
};

struct UnkHypersparkUpdate_l42d044 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x50 - 0x10];
    UnkHypersparkTunables_l42d044* tunables;  // 0x50
    s32 stage;                                // 0x58
    f32 timer;                                // 0x5c
    u8 pad_0x60[0x68 - 0x60];
    bool follows;         // 0x68: strikes when the dash passes the target
    f32 ground;           // 0x6c
    f32 dash_end_length;  // 0x70
};
static_assert(__builtin_offsetof(UnkHypersparkUpdate_l42d044, dash_end_length) == 0x70, "layout");

struct UnkHypersparkMover_l42d044 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
    u8 pad_0xfa[0x10c - 0xfa];
    f32 speed_x;  // 0x10c
};

// The turn query handed to the owner's navigation.
struct UnkHypersparkTurn_l42d044 {
    void** vtable;
    CVector3D dir;  // 0x8
    bool dir_set;   // 0x14
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkHypersparkTurn_l42d044() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = false;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
    }
    void SetDir(const CVector3D& d) {
        dir = d;
        dir_set = true;
    }
};

// A direction that may be unset: its value and flag.
struct UnkOptVec3Data_l42d044 {
    base::math::Vector3 value;
    bool set;
};

// The optional wrapper: constructing it clears the value and the flag.
struct UnkOptVec3_l42d044 : UnkOptVec3Data_l42d044 {
    UnkOptVec3_l42d044() : UnkOptVec3Data_l42d044() {}
};

// The block handed to the effect sink (fn_71010c7e6c); the vtable tells the kinds apart.
struct UnkHypersparkParams_l42d044 {
    void** vtable;
    u32 field_0x8;
    bool field_0xc;
    f32 distance;       // 0x10
    bool distance_set;  // 0x14
    UnkOptVec3_l42d044 field_0x18;
    UnkOptVec3_l42d044 field_0x28;
    u32 kind;  // 0x38
    bool field_0x3c;
    bool field_0x3d;

    UnkHypersparkParams_l42d044() : field_0xc(false), distance_set(false), field_0x18(), field_0x28() {
        vtable = g_unk_7101a2e208 + 2;
        field_0x3d = false;
        kind = 3;
    }
    void SetDistance(f32 d) {
        distance = d;
        distance_set = true;
    }
};
static_assert(__builtin_offsetof(UnkHypersparkParams_l42d044, kind) == 0x38, "layout");

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline const base::math::Matrix44& TransformOf(const UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(actor->field_0x38));
}

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// The third column of the actor's matrix.
static inline CVector3D Forward(const UnkActor* actor) {
    const base::math::Matrix44& m = TransformOf(actor);
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

void fn_710042d044(UnkHypersparkUpdate_l42d044* self, f32 dt) {
    f32 distance;
    ReflectedObject* component = static_cast<ReflectedObject*>(self->owner->field_0x240);
    ReflectedObject* ai =
        component && fn_710009d50c(component->refl_GetDynamicClass(), fn_710044e708()) ? component : nullptr;
    void* animation = self->owner->field_0x220;
    void* collision = self->owner->field_0x2a0;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (ai && animation && collision && target) {
        distance = 3.4028235e38f;
        switch (self->stage) {
        case kWindUp:
            self->timer += dt;
            if (self->timer >= self->tunables->windup_time) {
                UnkSendAction(animation, 0xf31f11c0a5e169be, 0xf4061ff25a2163d6, 1,
                              base::global::timeline::AllLayers().bits);
                self->stage = kDash;
                if (!self->follows) {
                    auto* place = reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38);
                    f32 side = Sign(target->field_0x44 - place->m[3]);
                    f32 facing = Sign(fn_710002614c(place).m[2]);
                    f32 gap = __builtin_fabsf(target->field_0x44 - self->owner->field_0x44);
                    if (side == facing && gap >= 800.0f) {
                        f32 roll = static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
                        self->follows = self->tunables->follow_chance >= roll;
                    } else {
                        self->follows = false;
                    }
                }
            }
            break;
        case kDash:
            if (self->follows) {
                if (UnkActor* other = fn_7100d7c990(self->owner)) {
                    auto* mover = reinterpret_cast<UnkHypersparkMover_l42d044*>(other->field_0x200);
                    if (mover && mover->field_0xf9) {
                        f32 edge = other->field_0x44 + (!(mover->speed_x >= 0.0f) ? -100.0f : 100.0f);
                        f32 facing = TransformOf(self->owner).m[2];
                        f32 x = self->owner->field_0x44;
                        if (facing >= 0.0f ? x > edge : x < edge) {
                            UnkSendAction(animation, 0xabe9306520d0ff6d, 0xf4061ff25a2163d6, 1,
                                          base::global::timeline::AllLayers().bits);
                            self->stage = kStrike;
                            self->timer = 0.0f;
                            self->ground = self->owner->field_0x54;
                            break;
                        }
                    }
                }
            }
            fn_71010fc68c(reinterpret_cast<UnkGoliathAI_b58a3*>(ai), &distance);
            distance -= self->dash_end_length;
            if (distance <= 10.0f) {
                distance = 3.4028235e38f;
                UnkSendAction(animation, 0xa6ff23059a36aeca, 0xf4061ff25a2163d6, 1,
                              base::global::timeline::AllLayers().bits);
                self->stage = kEnd;
            }
            break;
        case kFall:
            if (self->owner->field_0x54 <= self->ground + 0.1f) {
                self->stage = kEnd;
                CVector3D to_target = Position(target) - Position(self->owner);
                if (Dot(to_target, Forward(self->owner)) >= 0.0f) {
                    UnkSendAction(animation, 0x5c5eb59ac66e2b8d, 0xf4061ff25a2163d6, 1,
                                  base::global::timeline::AllLayers().bits);
                } else {
                    if (void* navigation = self->owner->field_0x298) {
                        UnkHypersparkTurn_l42d044 turn;
                        turn.SetDir(to_target.x > 0.0f ? g_unk_7101649458 : g_unk_7101649464);
                        fn_71006f4b0c(navigation, &turn, 1);
                    }
                    UnkSendAction(animation, 0xd27fd22c5ef48669, 0xf4061ff25a2163d6, 1,
                                  base::global::timeline::AllLayers().bits);
                }
            }
            break;
        }
        if (void* sink = self->owner->field_0x218) {
            UnkHypersparkParams_l42d044 params;
            params.SetDistance(distance);
            fn_71010c7e6c(static_cast<UnkEffectSink*>(sink), &params, 0);
        }
    }
    fn_710042bb44(reinterpret_cast<UnkKiCounter_l42f13c*>(self), dt);
}
