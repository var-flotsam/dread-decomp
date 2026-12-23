// CEmmyLabAIComponent's unit (787): switches the lab EMMI's active state (+0x2a70d), updating the owner's
// audio and timeline, then while active tracks whether the target is out of range (+0x2a70e) and plays the
// matching timeline id when that changes. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAudioComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

extern const u64 g_unk_7101649ce8;
extern const u64 g_unk_7101649cf0;
extern const u64 g_unk_7101649cf8;
extern const u64 g_unk_7101649d00;

struct UnkEmmyLabTunable_l4f7570 {
    u8 pad_0x0[0x284];
    f32 field_0x284;
};
extern UnkEmmyLabTunable_l4f7570 g_tunable_emmy_lab_ai_component;

struct UnkEmmyLabOwner_l4f7570 {
    u8 pad_0x0[0x218];
    void* field_0x218;  // 0x218
    u8 pad_0x220[0x98];
    void* audio;  // 0x2b8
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

struct UnkEmmyLabAI_l4f7570 {
    u8 pad_0x0[0x30];
    UnkEmmyLabOwner_l4f7570* owner;  // 0x30
    u8 pad_0x38[0x27720 - 0x38];
    bool field_0x27720;
    u8 pad_0x27721[0x29ef0 - 0x27721];
    u32 field_0x29ef0;
    u8 pad_0x29ef4[0x4];
    f32 field_0x29ef8;
    u8 pad_0x29efc[0x2a6f8 - 0x29efc];
    UnkEmmyLabTarget_l4f7570* target;  // 0x2a6f8
    u8 pad_0x2a700[0xd];
    bool active;        // 0x2a70d
    bool out_of_range;  // 0x2a70e
    u8 pad_0x2a70f[0x1];
    u32 field_0x2a710;
};
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f7570, field_0x29ef0) == 0x29ef0, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f7570, target) == 0x2a6f8, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f7570, field_0x2a710) == 0x2a710, "layout");

void fn_7100546738(UnkEmmyLabAI_l4f7570* self, f32* distance, bool flag);

struct UnkAudioFlags_l4f7570 {
    u32 value;
    UnkAudioFlags_l4f7570() { value = 0; }
};

inline const UnkAudioFlags_l4f7570& NoAudioChannels_l4f7570() {
    static UnkAudioFlags_l4f7570 s_value;
    return s_value;
}

// The all-channels mask of the audio component.
inline const u32& AllChannels_l4f7570() {
    static u32 s_value = ~NoAudioChannels_l4f7570().value & 0x7ff;
    return s_value;
}

// Sets the timeline value of `id` to the all-bits mask.
inline void PlayTimeline_l4f7570(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg value;
    value.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &value.id, false, -1.0f);
}

void fn_71004f7570(UnkEmmyLabAI_l4f7570* self, bool on) {
    UnkEmmyLabOwner_l4f7570* owner = self->owner;
    UnkTimelineComponent* timeline = owner->timeline;
    auto playTimeline = [&](const u64* id) { PlayTimeline_l4f7570(timeline, id); };
    u32 mask;
    if (self->active != on) {
        self->active = on;
        self->field_0x2a710 = 0;
        if (void* audio = owner->audio) {
            mask = AllChannels_l4f7570();
            fn_710071a398(static_cast<UnkAudioVolumes_l71a398*>(audio), &mask, on ? g_tunable_emmy_lab_ai_component.field_0x284 : 1.0f, 1.0f);
        }
        if (self->active)
            playTimeline(&g_unk_7101649ce8);
        else
            playTimeline(&g_unk_7101649cf0);
    }
    if (!self->active) {
        if (self->out_of_range) {
            self->out_of_range = false;
            playTimeline(&g_unk_7101649d00);
        }
        return;
    }
    bool out;
    if (fn_71010cc3a4(self->owner->field_0x218) == 4) {
        out = false;
    } else {
        UnkEmmyLabTarget_l4f7570* target = self->target;
        f32 limit = self->field_0x29ef8;
        out = self->field_0x27720 || self->field_0x29ef0 != 0 || !(limit < target->vt->GetRange(target)->field_0xa4);
    }
    if (!self->out_of_range) {
        f32 distance = 0.0f;
        fn_7100546738(self, &distance, false);
        out = out & !(distance >= 0.0f && distance < 250.0f);
    }
    if (self->out_of_range != out) {
        self->out_of_range = out;
        if (out)
            playTimeline(&g_unk_7101649cf8);
        else
            playTimeline(&g_unk_7101649d00);
    }
}
