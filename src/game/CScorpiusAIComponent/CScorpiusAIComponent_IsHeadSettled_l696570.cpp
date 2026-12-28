// CScorpiusAIComponent unit: true when none of six timeline ids is playing and the head's progress has
// reached the target its state asks for (0 unless the state is 2 or 3). Before the tunable time at +0x40 only
// state 2 counts, and only during the avoid-medium-head-position track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/IsNear.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassScorpiusAIComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTimelineComponent.h"
#include "reflected/CCharClassScorpiusAvoidMediumHeadPositionTrack.h"
#include "types.h"

extern const u64 g_unk_710164a5e0;
extern const u64 g_unk_710164a5d8;
extern const u64 g_unk_710164a5d0;
extern const u64 g_unk_710164a5c8;
extern const u64 g_unk_710164a5c0;
extern const u64 g_unk_710164a5b8;

struct UnkScorpiusTunables_l696570 {
    u8 pad_0x0[0x40];
    f32 field_0x40;
};

struct UnkScorpiusProgress_l696570 {
    f32 value;  // 0x0
    u32 state;  // 0x4
    u8 pad_0x8[0x84];
    f32 elapsed;  // 0x8c
};

struct UnkScorpiusOwner_l696570 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0xc0];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkScorpiusAI_l696570 {
    u8 pad_0x0[0x30];
    UnkScorpiusOwner_l696570* owner;  // 0x30
    u8 pad_0x38[0x14c2c - 0x38];
    UnkScorpiusProgress_l696570 progress;  // 0x14c2c
};

bool fn_7100696570(UnkScorpiusAI_l696570* self) {
    UnkScorpiusOwner_l696570* owner = self->owner;
    if (UnkTimelineComponent* timeline = owner->timeline) {
        if (fn_7100a2be94(timeline, &g_unk_710164a5e0) || fn_7100a2be94(timeline, &g_unk_710164a5d8) ||
            fn_7100a2be94(timeline, &g_unk_710164a5d0) || fn_7100a2be94(timeline, &g_unk_710164a5c8) ||
            fn_7100a2be94(timeline, &g_unk_710164a5c0) || fn_7100a2be94(timeline, &g_unk_710164a5b8))
            return false;
        owner = self->owner;
    }
    UnkScorpiusProgress_l696570* progress = &self->progress;
    const auto* tunables = reinterpret_cast<const UnkScorpiusTunables_l696570*>(&g_tunable_char_class_scorpius_ai_component);
    if (progress->elapsed >= tunables->field_0x40 ||
        (owner->animation &&
         fn_710117b348(owner->animation, CCharClassScorpiusAvoidMediumHeadPositionTrack::refl_GetClass()) &&
         progress->state == 2)) {
        f32 target = 0.0f;
        if (progress->state == 2)
            target = 0.5f;
        if (progress->state == 3)
            target = 1.0f;
        if (IsNear(progress->value, target))
            return true;
    }
    return false;
}
