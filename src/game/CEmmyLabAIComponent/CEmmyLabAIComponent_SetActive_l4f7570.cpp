// CEmmyLabAIComponent's unit (tools/tu_map.py unit 787): switches the lab EMMI's active state (+0x2a70d),
// updating the owner's audio and timeline, then while active tracks whether its target is out of range
// (+0x2a70e), with a timeline id for each change.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/CAudioComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkEmmyLabAI_A2_b70.h"
#include "game/UnkTU811.h"
#include "game/UnkTimelineCalls.h"
#include "reflected/CCharClassEmmyLabAIComponent/CTunableEmmyLabAIComponent.h"
#include "types.h"

using base::reflection::UnkReflTypeIdArg;

extern const u64 g_unk_7101649ce8;
extern const u64 g_unk_7101649cf0;
extern const u64 g_unk_7101649cf8;
extern const u64 g_unk_7101649d00;

extern CCharClassEmmyLabAIComponent::CTunableEmmyLabAIComponent g_tunable_emmy_lab_ai_component;

struct UnkEmmyLabOwner_l4f7570 {
    u8 pad_0x0[0x218];
    void* movement;  // 0x218
    u8 pad_0x220[0x98];
    UnkAudioVolumes_l71a398* audio;  // 0x2b8
    u8 pad_0x2c0[0x28];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkEmmyLabRange_l4f7570 {
    u8 pad_0x0[0xa4];
    f32 field_0xa4;
};

struct UnkEmmyLabTarget_l4f7570;
struct UnkEmmyLabTargetVt_l4f7570 {
    void* pad_0x0[27];
    UnkEmmyLabRange_l4f7570* (*GetRange)(UnkEmmyLabTarget_l4f7570* self);  // 0xd8
};
struct UnkEmmyLabTarget_l4f7570 {
    UnkEmmyLabTargetVt_l4f7570* vt;
};

// Sets the timeline value of `id` to the mask of all timeline layers.
inline void PlayTimeline_l4f7570(UnkTimelineComponent* timeline, const u64* id) {
    UnkReflTypeIdArg value;
    value.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &value.id, false, -1.0f);
}

inline UnkEmmyLabOwner_l4f7570* OwnerOf(UnkEmmyLabAI_A2_b70* self) {
    return reinterpret_cast<UnkEmmyLabOwner_l4f7570*>(self->owner);
}

// The target's tracking.
struct UnkEmmyLabTracking_l4f7570 {
    // Whether the target is out of reach: never in the movement's state 4.
    static bool OutOfReach(UnkEmmyLabAI_A2_b70* self) {
        if (fn_71010cc3a4(OwnerOf(self)->movement) == 4)
            return false;
        if (!self->field_0x27720 && self->field_0x29ef0 == 0 &&
            self->field_0x29ef8 < self->target->vt->GetRange(self->target)->field_0xa4)
            return false;
        return true;
    }

    // Records whether the target is out of range and plays the change's timeline id.
    static void SetOutOfRange(UnkEmmyLabAI_A2_b70* self, UnkTimelineComponent* timeline, bool out) {
        if (self->mark.out_of_range == out)
            return;
        self->mark.out_of_range = out;
        if (out)
            PlayTimeline_l4f7570(timeline, &g_unk_7101649cf8);
        else
            PlayTimeline_l4f7570(timeline, &g_unk_7101649d00);
    }
};

struct UnkChannelMask_ovb0008 {
    u32 bits;
    UnkChannelMask_ovb0008() { bits = 0; }
};

inline const UnkChannelMask_ovb0008& NoChannels_ovb0008() {
    static UnkChannelMask_ovb0008 s_none;
    return s_none;
}

// Every channel (the low 11 bits).
inline u32 AllChannels_ovb0008() {
    static const u32 s_all = ~NoChannels_ovb0008().bits & 0x7ff;
    return s_all;
}

void fn_71004f7570(UnkEmmyLabAI_A2_b70* self, bool on) {
    UnkEmmyLabOwner_l4f7570* owner = OwnerOf(self);
    UnkTimelineComponent* timeline = owner->timeline;
    UnkReflTypeIdArg mask;
    if (self->mark.active != on) {
        self->mark.active = on;
        self->field_0x2a710 = 0;
        if (UnkAudioVolumes_l71a398* audio = owner->audio) {
            mask.id = AllChannels_ovb0008();
            f32 volume = on ? g_tunable_emmy_lab_ai_component.fSpeedBoosterAudioVolumeIncrease : 1.0f;
            fn_710071a398(audio, &mask.id, volume, 1.0f);
        }
        if (self->mark.active)
            PlayTimeline_l4f7570(timeline, &g_unk_7101649ce8);
        else
            PlayTimeline_l4f7570(timeline, &g_unk_7101649cf0);
    }
    if (!self->mark.active) {
        UnkEmmyLabTracking_l4f7570::SetOutOfRange(self, timeline, false);
        return;
    }
    bool out = UnkEmmyLabTracking_l4f7570::OutOfReach(self);
    if (!self->mark.out_of_range) {
        f32 distance = 0.0f;
        fn_7100546738(self, &distance, false);
        bool unknown = !(distance >= 0.0f);
        bool far = !(distance < 250.0f);
        out &= far | unknown;
    }
    UnkEmmyLabTracking_l4f7570::SetOutOfRange(self, timeline, out);
}
