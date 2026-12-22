// CHyperBeamGun unit: stops the hyper beam. While charging it sends the stop action to the owner's animation,
// then switches the two beam objects off, updates the shot's timeline values, fades the sounds and the rumble
// out and tells the game manager. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CHyperBeamGun.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU50.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

// The timeline ids of the shot, reached through the GOT.
extern const u64 g_unk_710164acb0;
extern const u64 g_unk_710164acb8;
extern const u64 g_unk_710164acc0;
extern const u64 g_unk_710164ace0;
extern const u64 g_unk_710164ace8;
extern const u64 g_unk_710164acf0;

struct UnkBeamRumbleRef_l8458f8 {
    void* object;
    s64 serial;
};

struct UnkBeamRumble_l8458f8 {
    UnkBeamRumbleRef_l8458f8* ref;
    s64 serial;

    void* Get() const {
        if (ref && ref->serial == serial && serial != -1)
            return ref->object;
        return nullptr;
    }
};

struct UnkBeamCharge_l8458f8 {
    bool charging;  // 0x0
    bool field_0x1;
    u8 pad_0x2[8];
    bool field_0xa;
};

struct UnkBeamStopGun_l8458f8 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x1874 - 0x20];
    u32 field_0x1874;
    u8 pad_0x1878[0x1890 - 0x1878];
    UnkSwitchObject* field_0x1890;
    UnkSwitchObject* field_0x1898;
    u8 pad_0x18a0;
    bool field_0x18a1;
    u8 pad_0x18a2[6];
    base::snd::SoundHandle sound_a;  // 0x18a8
    u8 pad_0x18b8[0x20];
    base::snd::SoundHandle sound_b;  // 0x18d8
    UnkBeamRumble_l8458f8 rumble;    // 0x18e8
    bool charging;                   // 0x18f8
    u8 pad_0x18f9[0xf];

    UnkBeamCharge_l8458f8& Charge() { return reinterpret_cast<UnkBeamCharge_l8458f8&>(charging); }
};
static_assert(__builtin_offsetof(UnkBeamStopGun_l8458f8, field_0x1874) == 0x1874, "layout");
static_assert(__builtin_offsetof(UnkBeamStopGun_l8458f8, sound_a) == 0x18a8, "layout");
static_assert(__builtin_offsetof(UnkBeamStopGun_l8458f8, charging) == 0x18f8, "layout");

static inline void SetAll(UnkTimelineComponent* timeline, const u64* id) {
    u32 mask = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask, false, -1.0f);
}

static inline void Clear(UnkTimelineComponent* timeline, const u64* id) {
    if (fn_7100a2be94(timeline, id))
        fn_7100a2b7b8(timeline, id);
}

static inline void SetUnlessSet(UnkTimelineComponent* timeline, const u64* id) {
    if (!fn_7100a2be94(timeline, id))
        SetAll(timeline, id);
}

static inline UnkAnimationComponent* Animation(UnkActor* owner) {
    return static_cast<UnkAnimationComponent*>(owner->field_0x220);
}

void fn_71008458f8(CHyperBeamGunState_ovb0127* state, bool released) {
    UnkBeamStopGun_l8458f8* self = reinterpret_cast<UnkBeamStopGun_l8458f8*>(state);
    UnkBeamCharge_l8458f8& charge = self->Charge();
    if (charge.charging) {
        if (!fn_710117ae38(Animation(self->owner), 0x8b433509a5380892, false)) {
            if (fn_710117ae38(Animation(self->owner), 0x33963557fd146e7a, false) ||
                fn_710117ae38(Animation(self->owner), 0xc5ab5dad085632f3, false)) {
                UnkSendAction(Animation(self->owner), 0xe0a181c51453ea91, 0xf4061ff25a2163d6, 0,
                              base::global::timeline::AllLayers().bits);
            } else {
                UnkSendAction(Animation(self->owner), 0x2b58fe4f8b7b9dfd, 0xf4061ff25a2163d6, 0,
                              base::global::timeline::AllLayers().bits);
            }
        }
    }
    charge.field_0x1 = false;
    if (self->field_0x1890)
        fn_7100146dac(self->field_0x1890, false);
    if (self->field_0x1898)
        fn_7100145e94(self->field_0x1898, false);

    if (UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        Clear(timeline, &g_unk_710164acc0);
        Clear(timeline, &g_unk_710164acb8);
        Clear(timeline, &g_unk_710164acb0);
        if (self->field_0x18a1) {
            SetAll(timeline, &g_unk_710164ace8);
        } else if (charge.charging) {
            SetUnlessSet(timeline, &g_unk_710164ace0);
        } else if (released) {
            fn_7100a2b7b8(timeline, &g_unk_710164ace8);
            SetAll(timeline, &g_unk_710164ace8);
        } else if (charge.field_0xa) {
            SetUnlessSet(timeline, &g_unk_710164acf0);
        } else {
            SetUnlessSet(timeline, &g_unk_710164ace8);
        }
    }

    if (UnkSound* sound = self->sound_a.Get())
        fn_7100105a80(sound, 0.2f, 0.1f);
    fn_7100ed6af0(g_unk_71726af0b0, self->field_0x1874, 3);
    fn_7100e03a78(g_unk_7101d47310, const_cast<CStrId*>(&static_cast<const CStrId&>(CStrId("HYPER_BEAM_COMMANDERX", true))));
    if (UnkSound* sound = self->sound_b.Get())
        fn_7100105a80(sound, 0.2f, 0.0f);
    if (void* rumble = self->rumble.Get())
        fn_7100072328(rumble, 0.2f, 0.0f);
}
