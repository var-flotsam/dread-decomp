// CBossRushSurvivalConfiguration's unit (no reliable name): adds the finished level's penalties to the run's
// time and moves the run on to the next level, or ends it after the last one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

struct UnkRushKey_ldcbd88;
extern UnkRushKey_ldcbd88 g_unk_710164bcb0;  // reached through the GOT

// The survival run, as far as this function touches it.
struct UnkSurvivalRun_ldcbd88 {
    u8 pad_0x0[0xba];
    bool flag_0xba;
    bool flag_0xbb;
    f32 time;  // 0xbc
    u8 pad_0xc0[4];
    f32 field_0xc4;
    f32 field_0xc8;
    f32 field_0xcc;
    s32 field_0xd0;
    u8 pad_0xd4[0x100 - 0xd4];
    s32 level;  // 0x100
    u8 pad_0x104[0xa44 - 0x104];
    bool flag_0xa44;
    bool flag_0xa45;

    // The run's time stops at 59:59.
    void SetTime(f32 seconds) { time = seconds < 3599.0f ? seconds : 3599.0f; }
    void ClearFlags() {
        flag_0xa44 = false;
        flag_0xa45 = false;
    }
};
static_assert(__builtin_offsetof(UnkSurvivalRun_ldcbd88, level) == 0x100, "layout");
static_assert(__builtin_offsetof(UnkSurvivalRun_ldcbd88, flag_0xa44) == 0xa44, "layout");

// The unit's tunable (g_unk_71727bd078), as read here.
struct UnkRushTunable_ldca36c {
    u8 pad_0x0[0x34];
    s32 field_0x34;
};

struct UnkBossRush_dccd90;

void fn_7100dcbd88(UnkRush_b0195* rush) {
    UnkSurvivalRun_ldcbd88* self = reinterpret_cast<UnkSurvivalRun_ldcbd88*>(rush);
    if (self->flag_0xbb)
        self->SetTime(self->field_0xc4 + self->time + self->field_0xc8);
    self->ClearFlags();
    bool last;
    if (self->flag_0xbb)
        last = self->level == 12 &&
               self->field_0xd0 >= reinterpret_cast<const UnkRushTunable_ldca36c&>(g_unk_71727bd078).field_0x34 * 12 - 1;
    else
        last = !self->flag_0xba && self->level == 12;
    if (last) {
        fn_7100dccd90(reinterpret_cast<UnkBossRush_dccd90*>(self));
        return;
    }
    if (self->flag_0xbb)
        self->SetTime(self->field_0xcc + self->time);
    if (self->level == 10) {
        if (UnkActor* actor = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310))) {
            if (auto* timeline = static_cast<UnkTimelineComponent*>(actor->field_0x2e8)) {
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_710164bcb0), &mask.id, false, -1.0f);
            }
        }
    }
    self->level = self->level > 11 ? 1 : self->level + 1;
    fn_7100dcb178(rush, self->level, false);
}
