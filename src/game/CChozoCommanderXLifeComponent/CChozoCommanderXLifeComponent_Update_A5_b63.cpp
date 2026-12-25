// CChozoCommanderXLifeComponent's unit (tools/tu_map.py): after the base update fn_7101160078, follows the
// wanted flag (+0x269) with the active flag (+0x268), setting a timeline id on the owner (+0x30, +0x2e8) when
// it turns on and removing it when it turns off. While active it clears the wanted flag, adds the time to
// +0x26c and puts the +0x240 object's +0xa8 (at least 0.1) into +0x7c of the tunable g_tunable_char_class_tweak_play_rate_track;
// otherwise it moves that value towards 1.3 at twice the time step. Then counts +0x274 down at twice the time
// step and reports the owner's +0x220 bag value (fn_710033187c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "../../game_s7/PropertyBagS7.h"
#include "game/CCharClassTweakPlayRateTrack.h"
#include "game/CLifeComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkGlobal2;
extern u64 g_unk_710164aff8;
extern char g_unk_71727302a8[] __attribute__((visibility("hidden")));  // the bag key

struct UnkCommanderLife_A5_b63;


struct UnkCommanderOwner_A5_b63 {
    u8 pad_0x0[0x220];
    char* field_0x220;
    u8 pad_0x228[0x2e8 - 0x228];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkCommanderTunable_A5_b63 {
    u8 pad_0x0[0xa8];
    f32 field_0xa8;
};

struct UnkCommanderLife_A5_b63 {
    u8 pad_0x0[0x30];
    UnkCommanderOwner_A5_b63* owner;
    u8 pad_0x38[0x240 - 0x38];
    UnkCommanderTunable_A5_b63* tunable;  // 0x240
    u8 pad_0x248[0x268 - 0x248];
    u8 active;  // 0x268 (a flag)
    u8 wanted;  // 0x269 (a flag)
    u8 pad_0x26a[2];
    f32 field_0x26c;
    u8 pad_0x270[4];
    f32 field_0x274;
};

static inline f32& Rate_A5_b63() {
    return g_tunable_char_class_tweak_play_rate_track.field_0x7c;
}

struct UnkCommanderBagHolder_A5_b63 {
    u8 pad_0x0[0x80];
    PropertyBag field_0x80;  // 0x80
};

void fn_71008be25c(UnkCommanderLife_A5_b63* self, f32 dt) {
    fn_7101160078(self, dt);
    if (!self->active && self->wanted) {
        UnkTimelineComponent* timeline = self->owner->timeline;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_710164aff8, &mask.id, false, -1.0f);
    } else if (self->active && !self->wanted) {
        fn_7100a2b7b8(self->owner->timeline, &g_unk_710164aff8);
    }
    self->active = self->wanted;
    if (self->active) {
        self->wanted = 0;
        self->field_0x26c += dt;
        f32 rate = self->tunable->field_0xa8;
        if (rate <= 0.1f)
            rate = 0.1f;
        else
            rate = 1.3f < rate ? 1.3f : rate;
        Rate_A5_b63() = rate;
    } else {
        f32 rate = Rate_A5_b63();
        f32 lo = rate - 0.001f;
        f32 hi = rate + 0.001f;
        if (!(hi >= 1.3f && lo <= 1.3f)) {
            rate = (dt + dt) + rate;
            Rate_A5_b63() = rate;
            if (rate > 1.3f)
                Rate_A5_b63() = 1.3f;
        }
    }
    self->field_0x274 -= dt + dt;
    if (char* bag = self->owner->field_0x220)
        fn_710033187c(&reinterpret_cast<UnkCommanderBagHolder_A5_b63*>(bag)->field_0x80,
                                    *reinterpret_cast<const base::global::CStrId*>(g_unk_71727302a8),
                                    self->field_0x274);
}
