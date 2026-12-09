// The CSamusAirMovementState::CParams unit: the air state's update. It runs the base movement state's update,
// counts its air timers, runs its steps while the machine stays in the air state (15), and while falling in a
// jump track sends the tweak-jump-to-fall action's track (or a default one). Names and layouts are placeholders.
#include "../../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CSamusMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2689.h"
#include "reflected/CCharClassJumpTrack.h"
#include "types.h"

struct UnkAirState_l989754;
struct UnkAirSend_b56;
struct CSamusMovementState3;
struct UnkStandState_ovb0103;

void fn_7100989754(UnkAirState_l989754* self);
void fn_710098d8b8(UnkAirSend_b56* self);
bool fn_71009b16c0(CSamusMovementState3* self);

struct UnkAirMachine_l989278 {
    u8 pad_0x0[0xa4];
    s32 state;  // 0xa4
};

struct UnkAirGrab_l989278 {
    u8 pad_0x0[0x134];
    s32 state;  // 0x134
    u8 pad_0x138[0x178 - 0x138];
    bool active;  // 0x178
};

struct UnkAirOwner_l989278 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2a8 - 0x228];
    UnkAirGrab_l989278* grab;  // 0x2a8
};

struct UnkAirMovement_l989278 {
    u8 pad_0x0[0x1dc];
    f32 speed_y;  // 0x1dc
    u8 pad_0x1e0[0x7e4 - 0x1e0];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2325 - 0x7e5];
    bool field_0x2325;
};

struct UnkAirConfig_l989278 {
    u8 pad_0x0[0xd8];
    f32 field_0xd8;
};

struct UnkAirState_l989278 {
    void** vtable;
    UnkAirMachine_l989278* machine;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkAirOwner_l989278* owner;  // 0x30
    UnkAirMovement_l989278* movement;  // 0x38
    UnkAirConfig_l989278* config;  // 0x40
    u8 pad_0x48[0x190 - 0x48];
    f32 field_0x190;
    f32 field_0x194;
    f32 field_0x198;
    f32 field_0x19c;
    u8 pad_0x1a0[0x20c - 0x1a0];
    f32 field_0x20c;
};
static_assert(__builtin_offsetof(UnkAirState_l989278, field_0x20c) == 0x20c, "layout");

// CPlayerMovement's tunable, the two flags read here.
struct UnkMoveTunable_l989278 {
    u8 pad_0x0[0x38];
    bool field_0x38 : 1;
    u8 pad_0x39[0x55 - 0x39];
    bool field_0x55;
};

void fn_710098996c(UnkAirState_l989278* self, const f32* dt);
void fn_7100989ba4(UnkAirState_l989278* self, const f32* dt);
void fn_7100989c80(UnkAirState_l989278* self);
void fn_7100989ef0(UnkAirState_l989278* self, bool flag);
void fn_710098a660(UnkAirState_l989278* self, const f32* dt);
void fn_710098908c(UnkAirState_l989278* self);

static inline bool InAir(UnkAirState_l989278* self) {
    return self->machine->state == 15;
}

// The value, or zero when it is within 0.001 of zero.
static inline f32 ZeroIfNear(f32 v) {
    const f32 eps = 0.001f;
    return (!(v - eps <= 0.0f) || !(v + eps >= 0.0f)) ? v : 0.0f;
}

static inline const UnkMoveTunable_l989278& MoveTunable() {
    return *reinterpret_cast<const UnkMoveTunable_l989278*>(&g_unk_7172a03d80);
}

void fn_7100989278(void* object, void* arg) {
    UnkAirState_l989278* self = static_cast<UnkAirState_l989278*>(object);
    const f32* dt = static_cast<const f32*>(arg);
    fn_71009b0d24(object, arg);

    if (!fn_71009e75e8(reinterpret_cast<UnkFlagged*>(self->movement)) &&
        g_unk_7101d47310->pad_0x10d[0x430 - 0x10d])
        self->field_0x19c = 0.0f;

    f32 step = *dt;
    if (fn_71009e75e8(reinterpret_cast<UnkFlagged*>(self->movement))) {
        self->field_0x194 = step + self->field_0x194;
        self->field_0x190 = step + self->field_0x190;
        if (fn_71009e8524(self->movement))
            self->field_0x198 = step + self->field_0x198;
        else
            self->field_0x198 = 0.0f;
    } else {
        self->field_0x190 = 0.0f;
        self->field_0x194 = 0.0f;
        self->field_0x198 = 0.0f;
    }

    fn_7100989754(reinterpret_cast<UnkAirState_l989754*>(self));
    if (InAir(self)) {
        fn_710098996c(self, dt);
        if (InAir(self)) {
            fn_7100989ba4(self, dt);
            if (InAir(self)) {
                fn_7100989c80(self);
                if (!self->movement->field_0x2325 && MoveTunable().field_0x55)
                    fn_71009b170c(reinterpret_cast<UnkStandState_ovb0103*>(self));
                fn_7100989ef0(self, false);
                if (InAir(self))
                    fn_710098a660(self, dt);
            }
        }
    }

    step = *dt;
    if (fn_71009e75e8(reinterpret_cast<UnkFlagged*>(self->movement)) &&
        ((self->movement->field_0x7e4 && MoveTunable().field_0x38) ||
         (self->owner->grab->active && self->owner->grab->state == 2))) {
        self->field_0x20c = step + self->field_0x20c;
        if (self->field_0x20c > self->config->field_0xd8)
            fn_710098d8b8(reinterpret_cast<UnkAirSend_b56*>(self));
    } else {
        self->field_0x20c = 0.0f;
    }
    if (!InAir(self))
        return;

    f32 speed_y = self->movement->speed_y;
    if (ZeroIfNear(speed_y) < 0.0f) {
        // Declared past a goto (no lifetime markers), so each keeps its own slot.
        goto send;
        UnkTrackQuery query;
        base::reflection::UnkReflTypeIdArg mode;
        base::reflection::UnkReflTypeIdArg mask;
        base::reflection::UnkReflTypeIdArg default_mode;
        base::reflection::UnkReflTypeIdArg default_mask;
    send:
        UnkAnimationComponent* animation = self->owner->animation;
        if (fn_710117b348(animation, CCharClassJumpTrack::refl_GetClass())) {
            query.cls = fn_7100d31908();
            query.result = nullptr;
            query.value = -1.0f;
            fn_710117b08c(self->owner->animation, &query);
            // A CCharClassTweakJumpToFallAction, whose declaration is not generated yet.
            UnkTrackRecord* record = static_cast<UnkTrackRecord*>(query.result);
            void* target = self->owner->animation;
            if (record) {
                u64 track = record->sAction.data->Key();
                mode.id = 0;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(target, track, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                                      &g_anim_time_ref_start, &mask);
            } else {
                const base::global::CStrId& id =
                    *reinterpret_cast<const base::global::CStrId*>(GameManagerIdTable().pad_0x0 + 0x1568);
                u64 track = id.data->Key();
                default_mode.id = 0;
                default_mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(target, track, 0xf4061ff25a2163d6, &default_mode,
                                                      &g_action_blend_time_default, &g_anim_time_ref_start, &default_mask);
            }
        }
    }

    fn_71009b16c0(reinterpret_cast<CSamusMovementState3*>(self));
    if (InAir(self))
        fn_710098908c(self);
}
