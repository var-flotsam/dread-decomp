// CHyperBeamGun unit: arms the gun. Releases a charged shot that is held; unless one is held still, sends the owner's
// animation the action fitting its current one, sets a timeline value, scales a part of the effects component by the
// charge and restarts the two sounds. Then looks the current fire action track up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAnimationComponent.h"
#include "game/CFXComponent.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkHyperBeam_l8435f0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTimelineCalls.h"
#include "game/sound/SoundPathCopyTag.h"
#include "game/sound/UnkSoundDesc.h"
#include "reflected/CHyperBeamGun/CTunableHyperBeam.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::Vector3;
using base::reflection::UnkReflTypeIdArg;

struct UnkEntityWithSound;
base::snd::SoundHandle fn_7100d7c3b0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);

struct UnkHyperBeamTunable_l8472d4;
extern UnkHyperBeamTunable_l8472d4 g_tunable_hyper_beam;
extern const u64 g_unk_710164ac90;  // reached through the GOT
extern const u64 g_unk_710164ac98;  // reached through the GOT
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727265b8;
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71727265c0;
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71727265c8;

// The part of the effects component: its slot 0x20 takes a scale.
struct UnkFXPart_l843a50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(const Vector3* scale);
};

// Sends an action with the mode `value` and the mask of all layers; the two arguments are the caller's.
static inline void SendAction(UnkAnimationComponent* animation, u64 action, UnkReflTypeIdArg* mode, u32 value,
                              const AnimTimeRef* start, UnkReflTypeIdArg* mask) {
    mode->id = value;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, action, 0xf4061ff25a2163d6, mode, &g_action_blend_time_default,
                                          start, mask);
}

static inline const CHyperBeamGun::CTunableHyperBeam& Tunable() {
    return reinterpret_cast<const CHyperBeamGun::CTunableHyperBeam&>(g_tunable_hyper_beam);
}

// Sets how long the charge takes and returns the part's scale at its start.
static inline f32 SetChargeTime(UnkHyperBeamGun_l8435f0* self) {
    if (!self->charged) {
        self->charge_max = Tunable().fFirstTimeChargeTime;
        return 0.2f;
    }
    if (self->field_0x18a4 != 0)
        self->charge_max = Tunable().fInterruptFireChargeTime;
    else if (self->field_0x18fc > 0.4f)
        self->charge_max = Tunable().fSingleFireChargeTime;
    else
        self->charge_max = Tunable().fRepeatedlyFireChargeTime;
    return 0.0f;
}

static inline void SetTimelineValue(UnkTimelineComponent* timeline, const u64* id) {
    UnkReflTypeIdArg value;
    value.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &value.id, false, -1.0f);
}

static inline void StopSound(UnkHyperBeamGun_l8435f0* self, base::snd::SoundHandle* sound) {
    if (sound->Get())
        fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(self->owner), sound, 0.0f, 0.0f);
}

static inline base::snd::SoundHandle PlaySound(UnkHyperBeamGun_l8435f0* self, const UnkInlineSoundDesc& desc) {
    return fn_7100d7c3b0(reinterpret_cast<UnkEntityWithSound*>(self->owner), reinterpret_cast<const u32*>(&desc), false,
                         true, true);
}

static inline bool IsPlaying(UnkAnimationComponent* animation, CStrId* name) {
    return CAnimationComponent_IsPlayingActionNameContaining(reinterpret_cast<UnkStruct_710117af10*>(animation),
                                                             reinterpret_cast<UnkCls_710117af10**>(name), false);
}

// CLEANUP(steering): tag: copies the description's default path by its pointer
void fn_7100843a50(char* gun, bool on) {
    auto* self = reinterpret_cast<UnkHyperBeamGun_l8435f0*>(gun);
    if (self->charged && self->field_0x1902) {
        fn_71008449ec(reinterpret_cast<UnkHyperBeamGun_b56*>(self), on, !self->field_0x1901);
        // The jump passes the declarations below, so each keeps a stack slot of its own, as in the original.
        if (self->charged && self->field_0x1902)
            goto find_track;
    }
    UnkReflTypeIdArg mode0, mask0, mode1, mask1, mode2, mask2, mode3, mask3;
    {
        const u64* key = &g_unk_710164ac98;
        if (UnkAnimationComponent* animation = self->owner->animation) {
            if (self->can_charge) {
                if (fn_710117ae38(animation, 0x2b58fe4f8b7b9dfd, false))
                    SendAction(self->owner->animation, 0x90b0b24b6a6a9e1d, &mode0, 1,
                               &g_anim_time_ref_to_end_fraction, &mask0);
                else
                    SendAction(self->owner->animation, 0x90b0b24b6a6a9e1d, &mode1, 0, &g_anim_time_ref_start, &mask1);
                key = &g_unk_710164ac90;
            } else if (IsPlaying(animation, &g_unk_71727265b8)) {
                SendAction(self->owner->animation, 0x1f116f3ab15940d6, &mode2, 1, &g_anim_time_ref_start, &mask2);
            } else if (fn_710117ae38(animation, 0x9d4fd5f36b87313a, false)) {
                SendAction(self->owner->animation, 0x1f370da637b7fc4b, &mode3, 1, &g_anim_time_ref_start, &mask3);
            }
        }
        self->delay = 0.0f;
        if (UnkTimelineComponent* timeline = self->owner->timeline) {
            SetTimelineValue(timeline, key);
            self->delay = 0x1.1111p-4f;
        }

        if (auto* part = reinterpret_cast<UnkFXPart_l843a50*>(fn_7101152b90(self->owner->fx, 0x805489787ebd4a19))) {
            f32 base = SetChargeTime(self);
            if (self->delay <= 0.0f) {
                f32 size = base + self->charge / self->charge_max * 0.5f;
                Vector3 scale(size, size, size);
                part->vf_0x20(&scale);
            } else {
                Vector3 scale(0.0f, 0.0f, 0.0f);
                part->vf_0x20(&scale);
            }
        }

        if (!self->charged) {
            StopSound(self, &self->sound_a);
            StopSound(self, &self->sound_b);
            UnkInlineSoundDesc desc(base::global::UnkCopyByPointer{});
            desc.kind.field_0x0 = 0;
            desc.field_0x6c = false;
            desc.path = g_unk_71727265c0;
            desc.field_0x5c = 2.0f;
            desc.field_0x6d = false;
            desc.field_0x6e = true;
            self->sound_a = PlaySound(self, desc);
            desc.path = g_unk_71727265c8;
            self->sound_b = PlaySound(self, desc);
        }
    }

find_track:
    UnkTrackQuery query = {fn_7100cf6ef8(), nullptr, -1.0f};
    if (UnkAnimationComponent* animation = self->owner->animation) {
        fn_710117b08c(animation, &query);
        auto* track = static_cast<UnkTrackRecord*>(query.result);
        if (track && track->sAction.data != &g_string_pool->empty)
            IsPlaying(animation, &track->sAction);
    }
}
