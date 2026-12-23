// CAbilityEnergyWave unit (tools/tu_map.py unit 429): the ability component's input step. Goes through the button
// events of the frame (pressed, held, released), telling the abilities they belong to, then starts and stops the optic
// camouflage, the shinespark, the multi-lockon's charge, the selected ability and the sonar by what was gathered.
// Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityMultiLockon.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CGrabComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineCalls.h"
#include "reflected/CCharClassCantChargeTrack.h"
#include "reflected/CCharClassIgnoreOpticCamouflageTrack.h"
#include "reflected/CCharClassIgnoreSonarTrack.h"
#include "types.h"

using base::global::CStrId;
using base::global::EnsureStringPool;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::reflection::CClass;

struct UnkEnergyWaveKey_b60a2;
struct UnkGhostAura_A2_b70;
struct UnkGhostAura_b66a2;
struct UnkGhostAura_l30bcdc;
struct UnkMultiLockon_l304c84;
struct UnkSelf_710030c0c0;
struct UnkShinespark_b67a2;
struct UnkShinesparkSet_A2_b65;
struct UnkSpeedBooster_b67a2;

CAbility* fn_7100300380(CAbilityComponent* self, const CStrId* id);
CAbility* fn_71003004b0(CAbilityComponent* self, const CStrId* id);
CAbility* fn_71003005e0(CAbilityComponent* self, const CStrId* id);
CAbility* fn_7100300710(CAbilityComponent* self, const CStrId* id);
CAbility* fn_7100300840(CAbilityComponent* self, const CStrId* id);
CAbility* fn_7100300970(CAbilityComponent* self, const CStrId* id);
CAbility* fn_7100300aa0(CAbilityComponent* self, const CStrId* id);
void fn_7100300ec0(CAbilityComponent* self);
bool fn_71003010e0(CAbilityComponent* self, const CStrId* id, bool notify, bool);
bool fn_71003091a0(UnkGhostAura_b66a2* self);
bool fn_710030968c(CAbility* self);
void fn_710030bcdc(UnkGhostAura_l30bcdc* self);
void fn_710030c0c0(UnkSelf_710030c0c0* self);
void fn_710030d358(UnkGhostAura_A2_b70* self, bool keep);
void fn_710031a818(CAbility* self);
bool fn_710031c798(UnkMultiLockon_l304c84* self);
void fn_710032e220(UnkShinesparkSet_A2_b65* self);
bool fn_7100331218(UnkShinespark_b67a2* self);
void fn_7100331288(CAbility* self, bool on);
const CStrId& fn_7100334d60();  // The sonar ability's id.
bool fn_710033c2e4(UnkSpeedBooster_b67a2* self);
void fn_710033e3fc(CAbility* self, bool on);
extern UnkEnergyWaveKey_b60a2 g_unk_7101648cf8;  // The timeline keys of the lockon's charge.
extern const u64 g_unk_7101648d00;
extern const u64 g_unk_7101648d08;
extern const u64 g_unk_7101648d10;

struct UnkManager {
    u8 unk_0x0[0x110];
    u32 ready;
};

// A button event of the frame.
struct UnkButtonEvent_l2fe9c0 {
    u32 button;  // 0x0: one bit of the ones below
    s32 kind;    // 0x4
    u8 pad_0x8[0x14];
};
static_assert(sizeof(UnkButtonEvent_l2fe9c0) == 0x1c, "event layout");

enum { kPressed = 1, kHeld = 2, kReleased = 3 };

enum {
    kButtonLockon = 0x4,
    kButtonCharge = 0x10,
    kButtonShinespark = 0x20,
    kButtonFire = 0x40,
    kButtonGhostAura = 0x100,
    kButtonOpticB = 0x40000,
    kButtonSpeedBooster = 0x80000,
    kButtonOpticA = 0x100000,
    kButtonSonar = 0x200000,
};

// The component's events, inside its input listener.
struct UnkComponentEvents_l2fe9c0 {
    u8 pad_0x0[0xb0];
    u32 capacity;
    u32 count;                       // 0xb4
    UnkButtonEvent_l2fe9c0* events;  // 0xb8
};

struct UnkOpticTunable_l2fe9c0 {
    u8 pad_0x0[0x84];
    s32 hold_mode;    // 0x84: 0 toggles, 1 is on while held
    s32 button_mode;  // 0x88
};

struct UnkGhostAuraTunable_l2fe9c0 {
    u8 pad_0x0[0xa7];
    bool field_0xa7;
};

struct UnkLockonTunable_l2fe9c0 {
    u8 pad_0x0[0x54];
    f32 min_charge;   // 0x54
    f32 full_charge;  // 0x58
};

struct UnkAimLimits_l2fe9c0 {
    u8 pad_0x0[0xa8];
    f32 max_angle;  // 0xa8
    u8 pad_0xac[0xc];
    f32 min_angle;  // 0xb8
};

struct UnkManagerTimes_l2fe9c0 {
    u8 pad_0x0[0x6a4];
    f32 time_scale;  // 0x6a4
    u8 pad_0x6a8[0x2328 - 0x6a8];
    s32 mode;  // 0x2328
};

// The owner's input component: the stick.
struct UnkInputStick_l2fe9c0 {
    u8 pad_0x0[0x9ec];
    f32 x;       // 0x9ec
    f32 y;       // 0x9f0
    f32 length;  // 0x9f4
};

struct UnkMovementFlag_l2fe9c0 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkMorph_l2fe9c0 {
    u8 pad_0x0[0x40];
    f32 field_0x40;
};

struct UnkSpeedBooster_l2fe9c0 {
    u8 pad_0x0[0x39c];
    u32 field_0x39c;
    u8 pad_0x3a0;
    bool field_0x3a1;
};

struct UnkMultiLockon_l2fe9c0 : CAbility {
    u8 pad_0x390[0x260];
    bool field_0x5f0;
};

struct UnkShinesparkState_l2fe9c0 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkShinespark_l2fe9c0 : CAbility {
    u8 pad_0x390[0x6b0 - 0x390];
    UnkShinesparkState_l2fe9c0* sub_state;  // 0x6b0
};

static inline UnkActor* Owner(const CAbilityComponent* self) { return self->Owner<UnkActor>(); }

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// Whether the ghost aura may start: it is ready, its tunable lets the button start it and the sub-area allows it.
static inline bool CanStartGhostAura(CAbility* ghost) {
    bool ready = fn_71003091a0(reinterpret_cast<UnkGhostAura_b66a2*>(ghost));
    return reinterpret_cast<const UnkGhostAuraTunable_l2fe9c0&>(g_tunable_ability_ghost_aura).field_0xa7 && ready &&
           (SubAreaManager()->ready == 1 || SubAreaManager()->ready == 0);
}

// Whether the ability's state is below `state`.
static inline bool IsBelow(const CAbility* ability, u32 state) { return static_cast<u32>(ability->State()) < state; }

static inline void Start(CAbility* ability) { fn_71002fa070(reinterpret_cast<UnkSmAbility3_A2_b63*>(ability)); }

// Whether the ability may be stopped (vtable slot 0xb0).
static inline bool CanStop(CAbility* ability) {
    return (*reinterpret_cast<bool (***)(CAbility*)>(ability))[0xb0 / 8](ability);
}

static inline void Stop(CAbility* ability) { ability->Virtual(0xa0, true); }

// Whether the owner's character class plays no track of class `track` (false without a character class).
static inline bool HasNoTrack(const CAbilityComponent* self, const CClass* (*track)()) {
    auto* character = static_cast<UnkAnimationComponent*>(Owner(self)->field_0x220);
    return character && !fn_710117b348(character, track());
}

// Sets a key on all the layers of an actor's timeline.
static inline void SetTimelineKey(UnkActor* owner, const u64* key) {
    auto* timeline = static_cast<UnkTimelineComponent*>(owner->field_0x2e8);
    alignas(8) u32 layers = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, key, &layers, false, -1.0f);
}

static inline const u64* ChargeKey() { return reinterpret_cast<const u64*>(&g_unk_7101648cf8); }

static inline const UnkLockonTunable_l2fe9c0& LockonTunable() {
    return reinterpret_cast<const UnkLockonTunable_l2fe9c0&>(g_tunable_ability_multi_lockon);
}

static inline UnkManagerTimes_l2fe9c0* Manager() {
    return reinterpret_cast<UnkManagerTimes_l2fe9c0*>(g_unk_7101d47310);
}

static inline bool IsOpticButton(u32 button, s32 mode) {
    return (mode == 0 && button == kButtonOpticA) || (mode == 1 && button == kButtonOpticB);
}

// Whether the lockon is active and neither busy nor flagged.
static inline bool CanReleaseLockon(UnkMultiLockon_l2fe9c0* lockon) {
    return lockon->State() == 6 && !fn_710031c798(reinterpret_cast<UnkMultiLockon_l304c84*>(lockon)) &&
           !lockon->field_0x5f0;
}

// Whether the owner's movement or aim keeps the shinespark from starting.
static inline bool IsShinesparkBlocked(const CAbilityComponent* self) {
    UnkActor* owner = Owner(self);
    if (owner->field_0x208) {
        if (static_cast<UnkMovementFlag_l2fe9c0*>(owner->field_0x1f0)->field_0xf9) {
            if (fn_71009e75e8(static_cast<UnkFlagged*>(owner->field_0x208)))
                return true;
            return static_cast<UnkMorph_l2fe9c0*>(Owner(self)->field_0x208)->field_0x40 != 0.0f;
        }
    } else if (!owner->field_0x210) {
        return false;
    }
    auto* stick = static_cast<UnkInputStick_l2fe9c0*>(owner->field_0x1d8);
    f32 length = stick->length;
    f32 angle = atan2f(stick->y, fabsf(stick->x));
    const auto& limits = reinterpret_cast<const UnkAimLimits_l2fe9c0&>(g_tunable_aim);
    return length > 0.0f && angle > limits.min_angle && angle < limits.max_angle;
}

static inline bool IsReleased(bool held) { return !held; }

// Lets the ghost aura go when its button was released.
static inline void UpdateGhostAura(CAbility* ghost, bool held) {
    if (ghost && IsReleased(held) && ghost->State() == 6)
        fn_710030c0c0(reinterpret_cast<UnkSelf_710030c0c0*>(ghost));
}

// Whether the sonar was asked for, with nothing on the owner in the way.
static inline bool WantsSonar(const CAbilityComponent* self, bool pressed, const CAbility* wave) {
    if (!pressed)
        return false;
    auto* character = static_cast<UnkAnimationComponent*>(Owner(self)->field_0x220);
    if (character && fn_710117b348(character, CCharClassIgnoreSonarTrack::refl_GetClass()))
        return false;
    if (wave->State() == 6)
        return false;
    return true;
}

// The id of the ability to select, empty until one is set. Released by the text it held before the selection.
struct UnkSelectedId_l2fe9c0 : base::global::StrIdBase {
    UnkSelectedId_l2fe9c0() : StrIdBase(BuiltOutOfLine()) {
        data = nullptr;
        if (!g_string_pool)
            EnsureStringPool();
        data = &g_string_pool->empty;
    }
    void Release(StringPoolEntry* held) {
        if (StringPool* pool = g_string_pool) {
            if (held && held != &pool->empty) {
                --held->ref_count;
                if (held->ref_count == 0) {
                    StringPool_Release(pool, held);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

void fn_71002fe9c0(CAbilityComponent* self, f32 dt) {
    auto* input = reinterpret_cast<UnkComponentEvents_l2fe9c0*>(self);
    void* grab = Owner(self)->field_0x260;
    if (!(grab && fn_710113d83c(grab)) && self->field_0xd1) {
        CAbility* optic = fn_7100300380(self, &fn_7100323590());
        const auto& optic_tunable = reinterpret_cast<const UnkOpticTunable_l2fe9c0&>(g_tunable_ability_optic_camouflage);
        s32 hold_mode = optic_tunable.hold_mode;
        s32 button_mode = optic_tunable.button_mode;
        bool optic_on = hold_mode == 0 && optic->State() == 6;
        CAbility* ghost = fn_71003004b0(self, &fn_7100308c74());
        CAbility* booster = fn_71003005e0(self, &fn_710033b6a4());
        CAbility* wave = fn_7100300710(self, &GameManagerIdTable().field_0xf18);
        auto* shinespark = static_cast<UnkShinespark_l2fe9c0*>(fn_7100300840(self, &fn_7100327d14()));
        auto* lockon = static_cast<UnkMultiLockon_l2fe9c0*>(fn_7100300970(self, &fn_71003182d8()));
        CAbility* sonar = fn_7100300aa0(self, &fn_7100334d60());
        UnkSelectedId_l2fe9c0 selected;

        bool fire_held = false;
        bool ghost_held = false;
        bool shinespark_ready = false;
        bool lockon_pressed = false;
        bool sonar_pressed = false;
        bool sonar_held = false;
        bool ghost_pressed = false;
        bool charge_held = false;
        for (u32 i = 0; i < input->count; ++i) {
            const UnkButtonEvent_l2fe9c0& event = input->events[i];
            switch (event.kind) {
            case kPressed:
                if (event.button == kButtonGhostAura) {
                    if (ghost && CanStartGhostAura(ghost)) {
                        Start(ghost);
                        optic_on = false;
                    } else if (fn_710030968c(ghost) && (ghost->State() == 4 || ghost->State() == 3) && Owner(self) &&
                               HasNoTrack(self, fn_7100d0b788)) {
                        fn_7100300bd0(self, 1);
                        fn_710030d358(reinterpret_cast<UnkGhostAura_A2_b70*>(ghost), false);
                    }
                    ghost_pressed = true;
                } else if (IsOpticButton(event.button, button_mode)) {
                    if (hold_mode == 0)
                        optic_on = !optic_on;
                } else if (event.button == kButtonSpeedBooster) {
                    if (booster && booster->Virtual<bool>(0x120)) {
                        if (fn_710033c174(reinterpret_cast<UnkSmAbility2_A2_b63*>(booster))) {
                            auto* flags = reinterpret_cast<UnkSpeedBooster_l2fe9c0*>(booster);
                            flags->field_0x3a1 = true;
                            flags->field_0x39c = 0;
                        } else if (fn_710033c2e4(reinterpret_cast<UnkSpeedBooster_b67a2*>(booster))) {
                            fn_710033e3fc(booster, true);
                        } else if (HasNoTrack(self, fn_7100c35498)) {
                            fn_7100300bd0(self, 0);
                        }
                    }
                } else if (event.button == kButtonShinespark) {
                    if (!IsBelow(shinespark, 2)) {
                        if (shinespark->Virtual<bool>(0xa8))
                            shinespark_ready = true;
                        else if (fn_7100331218(reinterpret_cast<UnkShinespark_b67a2*>(shinespark)))
                            fn_7100331288(shinespark, true);
                    }
                } else if (event.button == kButtonLockon) {
                    if (lockon->State() == 6)
                        fn_710031a818(lockon);
                    lockon_pressed = true;
                } else if (event.button == kButtonSonar) {
                    sonar_pressed = true;
                }
                break;
            case kHeld:
                if (event.button == kButtonCharge) {
                    charge_held = true;
                    fire_held = true;
                } else if (event.button == kButtonFire) {
                    fire_held = true;
                } else if (event.button == kButtonGhostAura) {
                    if (ghost && !IsBelow(ghost, 3))
                        fn_710030bcdc(reinterpret_cast<UnkGhostAura_l30bcdc*>(ghost));
                    ghost_held = true;
                } else if (IsOpticButton(event.button, button_mode)) {
                    if (hold_mode == 1)
                        optic_on = true;
                } else if (event.button == kButtonSonar) {
                    sonar_held = true;
                }
                break;
            case kReleased:
                if (event.button == kButtonGhostAura) {
                    if (ghost && !IsBelow(ghost, 3))
                        fn_710030c0c0(reinterpret_cast<UnkSelf_710030c0c0*>(ghost));
                } else if (event.button == kButtonLockon) {
                    if (CanReleaseLockon(lockon))
                        fn_710031a818(lockon);
                }
                break;
            }
        }

        if (optic_on) {
            if (optic->Virtual<bool>(0xa8)) {
                Start(optic);
                if (optic->Virtual<bool>(0x120) && shinespark->sub_state && shinespark->sub_state->state == 2)
                    fn_710032e220(reinterpret_cast<UnkShinesparkSet_A2_b65*>(shinespark));
            } else if (optic->Virtual<bool>(0x120) && optic->State() == 4 && HasNoTrack(self, CCharClassIgnoreOpticCamouflageTrack::refl_GetClass)) {
                fn_7100300bd0(self, 1);
            }
        } else if (CanStop(optic)) {
            Stop(optic);
        }

        if (shinespark_ready && !IsShinesparkBlocked(self) && !(Manager()->mode == 1 || Manager()->mode == 2))
            Start(shinespark);

        bool charged = false;
        if (Owner(self)->field_0x208) {
            if (fn_710031c798(reinterpret_cast<UnkMultiLockon_l304c84*>(lockon)) ||
                fn_710117b348(static_cast<UnkAnimationComponent*>(Owner(self)->field_0x220), CCharClassCantChargeTrack::refl_GetClass())) {
                self->timer = 0.0f;
            } else if (charge_held && wave->State() != 6 && !IsBelow(lockon, 2)) {
                // The lockon charges while its button is held.
                bool charging = lockon->Virtual<bool>(0xa8);
                f32 before = self->timer;
                if (charging) {
                    self->timer = before + dt;
                    if (before == 0.0f)
                        SetTimelineKey(Owner(self), ChargeKey());
                }
                f32 min_charge = LockonTunable().min_charge;
                if (before < min_charge && self->timer >= min_charge) {
                    if (charging)
                        SetTimelineKey(Owner(self), &g_unk_7101648d00);
                    else
                        SetTimelineKey(Owner(self), &g_unk_7101648d08);
                }
                f32 time = self->timer;
                f32 full_charge = LockonTunable().full_charge;
                if (Owner(self)->field_0x208)
                    fn_71009eaa88(Owner(self)->field_0x208);
                if (time >= full_charge) {
                    if (lockon->State() != 6 && lockon->Virtual<bool>(0xa8)) {
                        SetTimelineKey(Owner(self), &g_unk_7101648d10);
                        Start(lockon);
                        if (lockon_pressed)
                            fn_710031a818(lockon);
                    }
                    charged = true;
                }
            } else {
                if (self->timer >= LockonTunable().min_charge)
                    SetTimelineKey(Owner(self), ChargeKey());
                self->timer = 0.0f;
            }
        } else {
            if (self->timer > 0.0f)
                SetTimelineKey(reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310)), ChargeKey());
            self->timer = 0.0f;
        }
        if (!charged && CanReleaseLockon(lockon)) {
            SetTimelineKey(Owner(self), ChargeKey());
            Stop(lockon);
        }
        if (lockon_pressed) {
            if (self->timer >= LockonTunable().min_charge)
                SetTimelineKey(Owner(self), ChargeKey());
            if (lockon->Virtual<bool>(0xa8))
                self->timer = 0.0f;
        }

        UpdateGhostAura(ghost, ghost_held);

        if (!self->field_0xd0 && fire_held)
            self->field_0xd3 = true;
        self->field_0xd0 = fire_held;

        if (self->field_0xc8 && !ghost_held) {
            self->field_0xc8 = false;
            if (self->hold.mode == 0)
                fn_7100300ec0(self);
        } else {
            const bool still_held = ghost_held && self->field_0xc8;
            if (ghost_pressed || still_held)
                self->field_0xc8 = true;
        }
        if (self->field_0xc8)
            self->field_0xcc += dt / Manager()->time_scale;
        else
            self->field_0xcc = 0.0f;

        const bool sonar_wanted = WantsSonar(self, sonar_pressed, wave);
        if (!IsBelow(sonar, 2)) {
            if (sonar_wanted && sonar->State() != 5) {
                if (sonar->Virtual<bool>(0xa8))
                    Start(sonar);
                else
                    fn_7100300bd0(self, 1);
            }
            if (!sonar_held && sonar->State() == 5)
                Stop(sonar);
        }

        auto* held_id = selected.data;
        if (held_id != &g_string_pool->empty && self->hold.mode == 0)
            fn_71003010e0(self, reinterpret_cast<const CStrId*>(&selected), true, true);
        selected.Release(held_id);
    }
    input->count = 0;
}
