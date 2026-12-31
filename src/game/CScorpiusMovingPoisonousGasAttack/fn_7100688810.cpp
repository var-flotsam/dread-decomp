// build-flags: debug-info
// CScorpiusMovingPoisonousGasAttack: the attack's update, a five-state machine (+0x70): start the
// attack's animation, wait out the tunable times, move the gas cloud to where a probe from the owner
// lands and close in on it, then mark the Scorpius AI.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAttack.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CScorpiusAttack.h"
#include "game/CScorpiusPoisonousGasAttack.h"
#include "game/UnkActor.h"
#include "game/UnkScorpiusTunable.h"
#include "game/UnkXformNode.h"
#include "types.h"

#include <math.h>

using base::global::CStrId;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypeIdArg;

// A reference-counted object: the last release runs its vf_0x10.
struct UnkGasShared {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
};

struct UnkGasRef {
    UnkGasShared* ptr;
    UnkGasRef() : ptr(nullptr) {}
    ~UnkGasRef() {
        if (UnkGasShared* shared = ptr) {
            if (--shared->ref_count == 0)
                shared->vf_0x10();
        }
    }
};

// What the probe hit.
struct UnkGasHit {
    UnkGasRef owner;    // 0x0
    UnkGasRef shape;    // 0x8
    s32 index;          // 0x10
    base::math::Vector3 point;     // 0x14
    base::math::Vector3 normal;    // 0x20
    f32 field_0x2c[6];  // 0x2c
    UnkGasHit() : index(-1), point(0, 0, 0), normal(0, 0, 0), field_0x2c() {}
};

// The probe the owner's component at +0x218 runs from a point, up to a range.
struct UnkGasProbe {
    void** vtable;
    base::math::Vector3 vf_0x198(const base::math::Vector3* from, void* filter, UnkGasHit* hit, f32 range) {
        return reinterpret_cast<base::math::Vector3 (*)(UnkGasProbe*, const base::math::Vector3*, void*, UnkGasHit*, f32)>(vtable[0x198 / 8])(
            this, from, filter, hit, range);
    }
};

// The gas cloud's transform: its translation column and the dirty flag.
struct UnkGasCloudBody {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x348];
    bool moved;  // 0x3b0
};

struct UnkGasCloud {
    u8 pad_0x0[0x10];
    UnkGasCloudBody* body;  // 0x10
};

struct UnkScorpiusAI_l688810 {
    u8 pad_0x0[0x14cfa];
    bool field_0x14cfa;
};

struct UnkMovingGasAttack {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x24];
    f32 field_0x34;           // the time in the current state
    UnkGasCloud* cloud;       // 0x38
    bool field_0x40;
    u8 pad_0x41[0x7];
    void* mover;              // 0x48
    base::math::Vector3 position;        // 0x50
    u8 pad_0x5c[0x14];
    u32 state;                // 0x70
};

// The play request's timing: the start (-1: none) and the speed with its set flag.
struct UnkGasPlaySpeed {
    f32 value;
    u32 enabled;
};

struct UnkGasPlayTiming {
    s64 start;
    UnkGasPlaySpeed speed;
    UnkGasPlayTiming(s64 start, UnkGasPlaySpeed speed) : start(start), speed(speed) {}
};

struct UnkGasTunable {
    u8 pad_0x0[0x24];
    f32 field_0x24;  // the wind-up time
    f32 field_0x28;  // how close the cloud must get
    f32 field_0x2c;  // the wind-down time
};

extern base::reflection::UnkTunable g_tunable_char_class_scorpius_moving_poisonous_gas_attack;
extern const u64 g_unk_710164a520;
extern __attribute__((visibility("hidden"))) char g_unk_71727032f0[];
extern __attribute__((visibility("hidden"))) char g_unk_71727032f8[];
extern __attribute__((visibility("hidden"))) char g_unk_7172703300[];

struct UnkHydrogigaAttack_b47;
struct UnkGrappleAnswer_b50;
struct UnkPoisonGasAttack_l689f80;
void fn_7100689f80(UnkPoisonGasAttack_l689f80* self, f32 dt);
void fn_71003627d0(UnkHydrogigaAttack_b47* self);
void fn_710080f3c4(void* mover, f32 distance, f32 speed);
struct UnkAttack_7100688c18;
f32 fn_7100688c18(UnkAttack_7100688c18* self);

static inline UnkGasAttack* AsGasAttack(UnkMovingGasAttack* self) {
    return reinterpret_cast<UnkGasAttack*>(self);
}

static inline const UnkGasTunable& GasTunable_l688810() {
    return reinterpret_cast<const UnkGasTunable&>(g_tunable_char_class_scorpius_moving_poisonous_gas_attack);
}

void fn_7100688810(UnkMovingGasAttack* self, f32 dt) {
    fn_7100689f80(reinterpret_cast<UnkPoisonGasAttack_l689f80*>(self), dt);
    switch (self->state) {
    case 0:
        UnkReflTypeIdArg mode;
        UnkReflTypeIdArg mask;
        if (fn_7100689c0c(AsGasAttack(self))) {
            self->state = 1;
            void* animation = self->owner->field_0x220;
            const CStrId* name = reinterpret_cast<const CStrId* (*)(UnkMovingGasAttack*)>(fn_71003627d0)(self);
            u64 hash = name->data->Key();
            mode.id = 0;
            UnkGasPlayTiming timing(-1, UnkGasPlaySpeed{0.12f, 1});
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &timing, &g_anim_time_ref_start, &mask);
        }
        break;
    case 1:
        if (self->field_0x34 >= GasTunable_l688810().field_0x24) {
            fn_7100686960(AsGasAttack(self), g_unk_71727032f0, 0, -1.0f, -1.0f);
            self->state = 2;
        }
        break;
    case 2: {
        UnkGasHit hit;
        UnkActor* owner = self->owner;
        base::math::Vector3 from(owner->field_0x44, owner->field_0x54, owner->field_0x64);
        if (owner->field_0x228 && fn_71011735d0(static_cast<UnkModelPart_l1f48dc*>(owner->field_0x228), &g_unk_710164a520))
            fn_710117364c(self->owner->field_0x228, &g_unk_710164a520, reinterpret_cast<UnkGrappleAnswer_b50*>(&from));
        UnkGasProbe* probe = static_cast<UnkGasProbe*>(self->owner->field_0x218);
        base::math::Vector3 target = probe->vf_0x198(&from, nullptr, &hit, 1000.0f);
        if (UnkGasCloud* cloud = self->cloud) {
            if (UnkGasCloudBody* body = cloud->body) {
                base::math::Vector3 point = hit.point;
                body->x = point.x;
                body->y = point.y;
                body->z = point.z;
                body->moved = true;
            }
        }
        f32 dx = self->position.x - target.x;
        f32 dy = self->position.y - target.y;
        f32 dz = self->position.z - target.z;
        f32 distance = sqrtf(dx * dx + dy * dy + dz * dz);
        f32 speed = self->field_0x34 * g_tunable_char_class_scorpius_poisonous_gas_attack.radius / g_tunable_char_class_scorpius_poisonous_gas_attack.growing_time;
        fn_710080f3c4(self->mover, distance, speed);
        const f32 distance_sq = fn_7100688c18(reinterpret_cast<UnkAttack_7100688c18*>(self));
        const f32 reach_sq = GasTunable_l688810().field_0x28 * GasTunable_l688810().field_0x28;
        if (distance_sq <= reach_sq) {
            fn_7100686960(AsGasAttack(self), g_unk_71727032f8, 0, -1.0f, -1.0f);
            self->field_0x34 = 0.0f;
            self->state = 3;
            fn_710080f3c4(self->mover, 0.0f, -1.0f);
            self->field_0x40 = false;
        }
        break;
    }
    case 3:
        if (self->field_0x34 >= GasTunable_l688810().field_0x2c) {
            fn_7100686960(AsGasAttack(self), g_unk_7172703300, 0, -1.0f, -1.0f);
            self->state = 4;
        }
        break;
    case 4: {
        ReflectedObject* object = static_cast<ReflectedObject*>(self->owner->field_0x240);
        UnkScorpiusAI_l688810* ai = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100690c74())
                                        ? reinterpret_cast<UnkScorpiusAI_l688810*>(object)
                                        : nullptr;
        ai->field_0x14cfa = true;
        break;
    }
    }
}
