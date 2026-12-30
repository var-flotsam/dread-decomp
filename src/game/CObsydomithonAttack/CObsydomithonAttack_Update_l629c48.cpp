// CObsydomithonAttack unit (unit 945): the attack's update. Enters the requested stage, runs it
// (interrupt checks, stage timers and the AI's next action) and follows the AI's attack check.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassObsydomithonAttack.h"
#include "game/CObsydomithonAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::global::CStrId;

struct UnkTunable;
extern CStrId g_unk_71726f8e08 __attribute__((visibility("hidden")));

struct UnkObsydomithonAttack_b39;

struct UnkObsydomithonAI_l62eb20;
void fn_710062eb20(UnkObsydomithonAI_l62eb20* self);

// The attack's tunable: the two stage times.
struct UnkObsydomithonTunable_l629c48 {
    u8 pad_0x0[0x2c];
    f32 aim_time;     // 0x2c
    f32 charge_time;  // 0x30
};

static inline const UnkObsydomithonTunable_l629c48& Tunable_l629c48() {
    return reinterpret_cast<const UnkObsydomithonTunable_l629c48&>(g_tunable_char_class_obsydomithon_attack);
}

struct UnkObsydomithonCheck_l629c48 {
    void** vtable;

    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkObsydomithonCheck_l629c48*)>(vtable[0x58 / 8])(this); }
};

struct UnkObsydomithonAI_l629c48 : base::reflection::ReflectedObject {
    void vf_0x668() {
        reinterpret_cast<void (*)(UnkObsydomithonAI_l629c48*)>((*reinterpret_cast<void***>(this))[0x668 / 8])(this);
    }

    u8 pad_0x8[0x179e - 0x8];
    bool interrupted;  // 0x179e
    u8 pad_0x179f[0x147a8 - 0x179f];
    UnkObsydomithonCheck_l629c48* check;  // 0x147a8
};
static_assert(__builtin_offsetof(UnkObsydomithonAI_l629c48, check) == 0x147a8, "layout");

struct UnkObsydomithonParams_l629c48 {
    u8 pad_0x0[0xf0];
    f32 limit;  // 0xf0
};

struct UnkObsydomithonAttack_l629c48 {
    void* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x28 - 0x10];
    UnkObsydomithonParams_l629c48* params;  // 0x28
    u8 pad_0x30[0x50 - 0x30];
    s32 stage;           // 0x50
    s32 next;            // 0x54
    f32 aim_timer;       // 0x58
    f32 charge_timer;    // 0x5c
    bool interrupted;    // 0x60
    bool check_passing;  // 0x61
};

// Interrupts the attack (once per stage 2) when the value of fn_7100629368 lies strictly between -0.001 and
// the limit and the character class is not playing a CCharClassAttackFailTrack.
static inline void TryInterrupt_l629c48(UnkObsydomithonAttack_l629c48* self) {
    UnkActor* owner = self->owner;
    UnkObsydomithonAI_l629c48* ai = owner ? static_cast<UnkObsydomithonAI_l629c48*>(owner->field_0x240) : nullptr;
    UnkAnimationComponent* anim = ai ? static_cast<UnkAnimationComponent*>(owner->field_0x220) : nullptr;
    if (self->params && anim && !self->interrupted) {
        f32 value = fn_7100629368(reinterpret_cast<UnkObsydomithonAttack_b39*>(self));
        bool failing = fn_710117b348(anim, fn_7100c0d1d8());
        if (value > -0.001f && !failing && value < self->params->limit) {
            ai->vf_0x668();
            self->interrupted = true;
            ai->interrupted = true;
        }
    }
}

// Counts a running timer down; true once it has run out.
static inline bool Elapse_l629c48(f32& timer, f32 dt) {
    if (timer > 0.0f)
        timer -= dt;
    return timer <= 0.0f;
}

// Has the AI, if there is one, play `action` on the full body, in `mode` 0.
static inline bool Play_l629c48(UnkObsydomithonAI_l629c48* ai, const CStrId* action,
                                base::reflection::UnkReflTypeIdArg& mode) {
    u64 track;
    if (!ai)
        return false;
    track = GameManagerIdTable().field_0x10c0.data->Key();  // "FullBody"
    mode.id = 0;
    return fn_7101110964(reinterpret_cast<UnkInPathPatrolAI_l38ce9c*>(ai), action,
                         reinterpret_cast<const UnkAnimKey_l38ce9c*>(&track),
                         reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&mode), -1.0f, 0.0f);
}

void fn_7100629c48(UnkObsydomithonAttack_l629c48* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkObsydomithonAI_l629c48* ai =
        self->owner ? static_cast<UnkObsydomithonAI_l629c48*>(self->owner->field_0x240) : nullptr;
    if (self->stage != self->next) {
        switch (self->next) {
        case 2:
            self->interrupted = false;
            if (self->params)
                self->aim_timer = Tunable_l629c48().aim_time;
            break;
        case 4:
            if (self->params)
                self->charge_timer = Tunable_l629c48().charge_time;
            break;
        case 6:
            if (ai)
                fn_710111094c(ai, 1);
            break;
        }
        self->stage = self->next;
    }
    switch (self->stage) {
    case 2:
        base::reflection::UnkReflTypeIdArg aim_mode;
        TryInterrupt_l629c48(self);
        if (Elapse_l629c48(self->aim_timer, dt) && Play_l629c48(ai, &g_unk_71726f8e08, aim_mode))
            self->next = 3;
        break;
    case 3:
        TryInterrupt_l629c48(self);
        break;
    case 4:
        base::reflection::UnkReflTypeIdArg charge_mode;
        if (Elapse_l629c48(self->charge_timer, dt) && Play_l629c48(ai, &g_unk_71726f8e10, charge_mode))
            self->next = 5;
        break;
    }

    UnkObsydomithonAI_l629c48* current = static_cast<UnkObsydomithonAI_l629c48*>(self->owner->field_0x240);
    if (current && fn_710009d50c(current->refl_GetDynamicClass(), fn_710062c51c())) {
        if (UnkObsydomithonCheck_l629c48* check = current->check) {
            bool was = self->check_passing;
            bool passing = check->vf_0x58() != 0;
            self->check_passing = passing;
            if (!was && passing)
                fn_710062eb20(reinterpret_cast<UnkObsydomithonAI_l62eb20*>(current));
        }
    }
}
