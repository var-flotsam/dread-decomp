// CGunComponent unit (tools/tu_map.py unit 1304): fires one of the gun's two weapons, the alternative one (+0x118)
// or the main one (+0x120). While a grab holds the gun the shot is only buffered, or handed to the gun of the
// player's other body. A charge that was put off is completed first and ended after the shot.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedDeferredSet.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CDroppableComponent.h"
#include "game/CFireComponent.h"
#include "game/CGunComponent.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2689.h"
#include "reflected/CCharClassCantFireTrack.h"
#include "types.h"

// A virtual call by vtable slot offset.
template <typename R, typename... A, typename T>
static inline R VCall_710083d27c(T* object, u32 offset, A... args) {
    using Fn = R (*)(T*, A...);
    return (*reinterpret_cast<Fn**>(object))[offset / 8](object, args...);
}

struct UnkGunWeapon_l83d27c {
    void* vtable;
    u8 pad_0x8[0x70];
    bool ready;  // 0x78
};

struct UnkGunMovement_l83d27c {
    u8 pad_0x0[0x3a8];
    u8 field_0x3a8;
    u8 pad_0x3a9[0x43b];
    u8 field_0x7e4;
};

struct UnkAimComponent_l349b30;
struct UnkGrabComponent;

struct UnkGunActor_l83d27c {
    u8 pad_0x0[0x200];
    UnkGunMovement_l83d27c* movement;  // 0x200
    u8 pad_0x208[0x18];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x38];
    UnkGrabComponent* grab;  // 0x260
    u8 pad_0x268[0x48];
    UnkAimComponent_l349b30* aim;  // 0x2b0
};
static_assert(__builtin_offsetof(UnkGunActor_l83d27c, aim) == 0x2b0, "layout");

// A reference to an object through its handle.
struct UnkGunHandle_l83d27c {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkGunRef_l83d27c {
    UnkGunHandle_l83d27c* handle;

    void* Get() const { return handle ? handle->object : nullptr; }
};

// What holds the gun: whether it buffers the shot.
struct UnkGunGrab_l83d27c {
    u8 pad_0x0[0x18];
    bool buffers;  // 0x18
};

// The track that says how firing looks.
struct UnkFireTrack_l83d27c {
    u8 pad_0x0[0x58];
    bool field_0x58;
};

// A callback: called with the object at +0x8; kept while it returns true.
struct UnkGunListener_l83d27c {
    u8 pad_0x0[0x8];
    void* object;                          // 0x8
    bool (*callback)(void* object, bool);  // 0x10
};

struct UnkGunComponent_l83d27c {
    void* vtable;
    u8 pad_0x8[0x28];
    UnkGunActor_l83d27c* actor;  // 0x30
    u8 pad_0x38[0x8];
    UnkGunRef_l83d27c target;  // 0x40
    u8 pad_0x48[0xd0];
    UnkGunWeapon_l83d27c* alt;   // 0x118
    UnkGunWeapon_l83d27c* main;  // 0x120
    bool use_alt;                // 0x128
    u8 pad_0x129[0x3];
    f32 field_0x12c;
    bool buffering;  // 0x130
    bool field_0x131;
    u8 pad_0x132[0x2];
    s32 mode;  // 0x134
    u8 pad_0x138[0x38];
    f32 charge_start;  // 0x170
    f32 charge_full;   // 0x174
    bool charging;     // 0x178
    u8 pad_0x179[0x3];
    f32 charge;  // 0x17c
    bool field_0x180;
    bool field_0x181;
    u8 pad_0x182[0x2];
    f32 field_0x184;
    bool field_0x188;
    bool field_0x189;
    u8 pad_0x18a[0x9e];
    base::UnkCountedDeferredSet<void> listeners;  // 0x228
    u8 pad_0x2a8[0x20];
    UnkGunGrab_l83d27c* grab;  // 0x2c8
    u8 pad_0x2d0[0x10];
    UnkFireTrack_l83d27c* track;  // 0x2e0
    u8 pad_0x2e8[0x10];
    void* field_0x2f8;
    u8 pad_0x300[0x10];
    void* field_0x310;
    u8 pad_0x318[0x8];
    u8 field_0x320;

    UnkGunWeapon_l83d27c* Weapon(bool alternative) const { return alternative ? alt : main; }
    bool Charged() const {
        if (charging && charge >= charge_full)
            return true;
        return false;
    }
};
static_assert(__builtin_offsetof(UnkGunComponent_l83d27c, listeners) == 0x228, "layout");
static_assert(__builtin_offsetof(UnkGunComponent_l83d27c, field_0x320) == 0x320, "layout");

struct UnkGunGame_l83d27c {
    u8 pad_0x0[0x1040];
    u8 field_0x1040[0x12e8];
    u32 field_0x2328;
    u8 pad_0x232c[0x674];
    UnkGunRef_l83d27c other_player;  // 0x29a0
};
static_assert(__builtin_offsetof(UnkGunGame_l83d27c, other_player) == 0x29a0, "layout");

struct UnkGunAbility_l83d27c {
    u8 pad_0x0[0x3d8];
    f32 charge;  // 0x3d8
};

struct UnkGunPlayRateTunable_l83d27c {
    u8 pad_0x0[0x98];
    f32 rate;  // 0x98
};

struct UnkGunMovementTunable_l83d27c {
    u8 pad_0x0[0x3a];
    u8 field_0x3a;
};

struct UnkGunAnimationTunable_l83d27c {
    u8 pad_0x0[0x34];
    f32 field_0x34;
};

struct UnkAimBlendTimes_c9a818;
extern UnkAimBlendTimes_c9a818 g_tunable_samus_animation_component;

struct UnkChargeTimes_ovb0091 {
    u32 unk_0x0;
    f32 start;  // 0x4
    f32 full;   // 0x8
};
struct UnkGunReleaseArgs_ovb0091 {
    s32 mode;
    bool full;
    bool field_0x5;
};
struct UnkGunComponent_ovb0091;
using UnkGun_ovb0091 = UnkGunComponent_ovb0091;
struct UnkGunWeapon_ovb0091;
struct UnkAimWeapon_l349b30;
const UnkChargeTimes_ovb0091* GetGunModeParamsFromTunable(s32 mode);
void fn_7100349b30(UnkAimComponent_l349b30* self, UnkAimWeapon_l349b30* gun);
void fn_710083dd48(UnkGun_ovb0091* self, void* value);
void fn_710113f01c(UnkGrabComponent* self, s32 state);
bool fn_7100831e2c(void* object);
void fn_7100841c4c(base::UnkCountedDeferredWalk<void>* walk);

static inline UnkGunGame_l83d27c* Game_710083d27c() {
    return reinterpret_cast<UnkGunGame_l83d27c*>(g_unk_7101d47310);
}

static inline UnkManager* SubAreaManager_710083d27c() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// Completes the active weapon's charge at once (as fn_710083e250).
static inline void CompleteCharge_710083d27c(UnkGunComponent_l83d27c* self, f32 value, bool flag) {
    bool charging = self->charging;
    self->field_0x188 = false;
    if (charging && self->charge >= self->charge_full)
        return;
    UnkGunWeapon_l83d27c* weapon = self->Weapon(self->use_alt);
    if (!weapon || !weapon->ready)
        return;
    if (!charging) {
        self->charging = true;
        self->charge = 0.0f;
        self->field_0x131 = false;
        const UnkChargeTimes_ovb0091* times = GetGunModeParamsFromTunable(self->mode);
        self->charge_start = times->start;
        self->charge_full = times->full;
        VCall_710083d27c<void, s32, bool>(weapon, 0xc8, self->mode, false);
    }
    self->field_0x184 = value;
    self->field_0x180 = true;
    self->field_0x181 = true;
    self->charge = self->charge_full;
    self->field_0x189 = flag;
    VCall_710083d27c<void>(self, 0x190);
}

// Ends the charge: fires the active weapon's charged shot first when `fire` is set.
static inline void Release_710083d27c(UnkGunComponent_l83d27c* self, bool fire) {
    if (fire) {
        if (UnkGunWeapon_l83d27c* weapon = self->Weapon(self->use_alt))
            VCall_710083d27c<void, s32, bool>(weapon, 0xd8, self->mode, false);
    }
    self->charging = false;
    self->charge = 0.0f;
    self->field_0x180 = false;
    self->field_0x181 = false;
    self->field_0x184 = -1.0f;
    self->field_0x189 = false;
}

static inline void CancelCharge_710083d27c(UnkGunComponent_l83d27c* self) {
    if (self->field_0x181) {
        Release_710083d27c(self, true);
    } else if (self->charging) {
        self->field_0x131 = false;
        if (!self->field_0x188)
            Release_710083d27c(self, self->charge >= self->charge_start);
    }
}

// Tells the listeners of a shot; one that does not want another leaves the list.
static inline void NotifyFired_710083d27c(UnkGunComponent_l83d27c* self) {
    base::UnkCountedDeferredWalk<void> walk(&self->listeners);
    void** it = self->listeners.items.data;
    u32 count = self->listeners.items.count;
    for (void** end = it + count; it != end; ++it) {
        auto* listener = static_cast<UnkGunListener_l83d27c*>(*it);
        if (!listener || !listener->callback || !listener->callback(listener->object, true))
            fn_7100841838(&self->listeners, listener);
    }
    fn_7100841c4c(&walk);
}

static inline bool IsBlocked_710083d27c(const UnkGunMovement_l83d27c& movement,
                                        const UnkGunMovementTunable_l83d27c& tunable) {
    return (movement.field_0x7e4 != 0) & (tunable.field_0x3a == 0);
}

void fn_710083d27c(UnkSamusGunComponent_b50* gun, bool alternative) {
    UnkGunComponent_l83d27c* self = reinterpret_cast<UnkGunComponent_l83d27c*>(gun);
    if ((alternative && !self->alt) || (!alternative && !self->main))
        return;
    UnkGunMovement_l83d27c* movement = self->actor->movement;
    if (movement &&
        IsBlocked_710083d27c(*movement,
                             reinterpret_cast<const UnkGunMovementTunable_l83d27c&>(g_tunable_player_movement)))
        return;
    if (fn_7100eef674(SubAreaManager_710083d27c()) && fn_7101053a98(Game_710083d27c()->field_0x1040))
        return;

    UnkGunWeapon_l83d27c* weapon = self->Weapon(alternative);
    if (self->field_0x188) {
        bool flag = self->field_0x189;
        self->field_0x188 = false;
        CompleteCharge_710083d27c(self, -1.0f, flag);
    }

    if (self->grab) {
        if (self->actor && self->actor->animation &&
            (self->field_0x2f8 || (self->field_0x310 && Game_710083d27c()->field_0x2328 == 2))) {
            // The player's other body fires.
            void* player = Game_710083d27c()->other_player.Get();
            if (!player)
                return;
            UnkGunComponent_l83d27c* other = static_cast<UnkGunComponent_l83d27c*>(fn_71007bad34(player));
            void* body = fn_7100302014(player);
            if (!other || !body || fn_7100831e2c(body))
                return;
            fn_710083d27c(reinterpret_cast<UnkSamusGunComponent_b50*>(other),
                          alternative || !other->main || !VCall_710083d27c<bool>(other->main, 0x30));
            return;
        }
        bool buffers = self->grab->buffers;
        self->buffering = buffers;
        reinterpret_cast<UnkGunPlayRateTunable_l83d27c&>(g_tunable_char_class_tweak_play_rate_track).rate =
            buffers ? 3.0f : 1.0f;
        if (!buffers || !self->actor || !self->actor->animation)
            return;
        // The action the animation's track names for a gun that cannot fire.
        UnkTrackQuery query = {fn_7100cf0d38(), nullptr, -1.0f};
        fn_710117b08c(self->actor->animation, &query);
        if (query.result) {
            auto* track = static_cast<CCharClassCantFireTrack*>(query.result);
            UnkAnimationComponent* animation = self->actor->animation;
            u64 action = track->sBufferInputAction.data->Key();
            base::reflection::UnkReflTypeIdArg flags;
            flags.id = 0;
            const AnimTimeRef* start;
            if (track->bBufferInputActionSynchronized)
                start = &g_anim_time_ref_from_playing_frames;
            else
                start = &g_anim_time_ref_start;
            base::reflection::UnkReflTypeIdArg layers;
            layers.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, &flags,
                                                  &g_action_blend_time_zero, start, &layers);
        }
        return;
    }

    if (!VCall_710083d27c<bool>(weapon, 0x48)) {
        VCall_710083d27c<void>(weapon, 0x78);
        return;
    }
    if (self->mode != 2 && self->actor && self->actor->aim)
        fn_7100349b30(self->actor->aim, reinterpret_cast<UnkAimWeapon_l349b30*>(weapon));

    UnkFireTrack_l83d27c* track = nullptr;
    if (self->track && !fn_710117b348(self->actor->animation, fn_7100cf0d38())) {
        track = self->track;
        if (movement && movement->field_0x3a8 != self->field_0x320) {
            UnkTrackQuery query = {fn_7100cf6ef8(), nullptr, -1.0f};
            track = fn_710117b08c(self->actor->animation, &query)
                        ? reinterpret_cast<UnkFireTrack_l83d27c*>(query.result)
                        : nullptr;
        }
        if (track)
            fn_710083dd48(reinterpret_cast<UnkGun_ovb0091*>(self), track);
    }
    if (!track || track->field_0x58)
        self->field_0x12c =
            reinterpret_cast<const UnkGunAnimationTunable_l83d27c&>(g_tunable_samus_animation_component).field_0x34;

    VCall_710083d27c<void, bool>(self, 0x198, alternative);
    if (self->actor && self->actor->grab)
        fn_710113f01c(self->actor->grab, self->mode);
    if (self->target.Get()) {
        auto* ability = static_cast<UnkGunAbility_l83d27c*>(fn_7100df5460(g_unk_7101d47310));
        bool charged = self->Charged();
        s32 mode = self->mode;
        bool full = charged || (ability && mode == 2 && (self->use_alt || ability->charge >= 1.0f));
        bool flag = self->field_0x189;
        UnkGunReleaseArgs_ovb0091 args;
        args.mode = mode;
        args.full = full;
        args.field_0x5 = flag;
        fn_7100831dcc(self->target.Get(), reinterpret_cast<UnkGunWeapon_ovb0091*>(weapon), !alternative, &args);
    }
    if (self->field_0x181 || self->Charged())
        CancelCharge_710083d27c(self);
    self->field_0x189 = false;
    NotifyFired_710083d27c(self);
}
