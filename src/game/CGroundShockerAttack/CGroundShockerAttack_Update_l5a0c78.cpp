// CGroundShockerAttack unit: the update. Step 1 measures the distance to the ground and moves to 2 (or
// ends the attack); steps 3 and 5 count their timers down and then send the shock animation (steps 4
// and 7).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassGroundShockerAttack.h"
#include "game/CGroundShockerAIComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

extern const char g_unk_710164a070[] __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e8048 __attribute__((visibility("hidden")));
extern CStrId g_unk_71726e8050 __attribute__((visibility("hidden")));

struct UnkGroundShockerComponent;
void fn_71005a5110(UnkGroundShockerComponent* self, f32 value);
void fn_71005a4bd8(ReflectedObject* ai, f32 value);
bool fn_71005a4c84(ReflectedObject* ai, const char* name, f32* distance, CVector3D* point);

// An animation key: the hash of a name.
struct UnkShockKey_l5a0c78 {
    u64 hash;
    explicit UnkShockKey_l5a0c78(const CStrId& name) : hash(name.data->Key()) {}
};

// Play flags.
struct UnkShockFlags_l5a0c78 {
    u32 value;
    explicit UnkShockFlags_l5a0c78(u32 v) : value(v) {}
    UnkShockFlags_l5a0c78(const UnkShockFlags_l5a0c78& other) : value(other.value) {}
};

struct UnkGroundShockerTunable_l5a0c78 {
    u8 pad_0x0[0x34];
    f32 field_0x34;
};

struct UnkGroundShockerOwner_l5a0c78 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};

struct UnkGroundShockerUpdate_l5a0c78 {
    u8 pad_0x0[0x8];
    UnkGroundShockerOwner_l5a0c78* owner;  // 0x8
    u8 pad_0x10[0x20];
    s32 phase;       // 0x30
    s32 next_phase;  // 0x34
    f32 timer_3;     // 0x38
    f32 timer_5;     // 0x3c
};

struct UnkGroundShockerAttack_l5a0f00;
void fn_71005a0f00(UnkGroundShockerAttack_l5a0f00* self, bool from_end);

static inline void SendShock(ReflectedObject* ai, const CStrId& anim, const UnkShockKey_l5a0c78& key,
                             UnkShockFlags_l5a0c78 flags) {
    fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(ai), &anim,
                  reinterpret_cast<const UnkAnimKey_l38ce9c*>(&key),
                  reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
}

void fn_71005a0c78(UnkGroundShockerUpdate_l5a0c78* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    ReflectedObject* ai = self->owner->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71005a4004())) {
        fn_71005a0f00(reinterpret_cast<UnkGroundShockerAttack_l5a0f00*>(self), false);
        return;
    }
    s32 phase = self->next_phase;
    self->phase = phase;
    switch (phase) {
    case 1: {
        f32 distance = -1.0f;
        CVector3D point;
        point.x = 0.0f;
        point.y = 0.0f;
        point.z = 0.0f;
        if (!fn_71005a4c84(ai, g_unk_710164a070, &distance, &point) || !(distance >= 0.0f)) {
            fn_71005a0f00(reinterpret_cast<UnkGroundShockerAttack_l5a0f00*>(self), false);
            return;
        }
        fn_71005a5110(reinterpret_cast<UnkGroundShockerComponent*>(ai), distance);
        self->next_phase = 2;
        break;
    }
    case 3: {
        if (!(self->timer_3 > 0.0f))
            return;
        f32 t = self->timer_3 - dt;
        self->timer_3 = t;
        if (!(t <= 0.0f))
            return;
        SendShock(ai, g_unk_71726e8048, UnkShockKey_l5a0c78(GameManagerIdTable().field_0x10c0),
                  UnkShockFlags_l5a0c78(0));
        self->next_phase = 4;
        break;
    }
    case 5: {
        if (!(self->timer_5 > 0.0f))
            return;
        f32 t = self->timer_5 - dt;
        self->timer_5 = t;
        if (!(t <= 0.0f))
            return;
        SendShock(ai, g_unk_71726e8050, UnkShockKey_l5a0c78(GameManagerIdTable().field_0x10c0),
                  UnkShockFlags_l5a0c78(0));
        fn_71005a50ec(ai);
        fn_71005a4bd8(ai, reinterpret_cast<const UnkGroundShockerTunable_l5a0c78*>(&g_tunable_char_class_ground_shocker_attack)->field_0x34);
        self->next_phase = 7;
        break;
    }
    }
}
