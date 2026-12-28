// CChozoCommanderKiStrikeAttack's unit: reads the motion's end (+0x2c) of the owner's timeline named by
// the attack's own (vf 0xb0) into +0x64, and the absolute end of timeline 0xf8d5c0f49322e887 into +0x68.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTimeline.h"
#include "types.h"

struct UnkStruct_7101176ea8;

// The motion fn_71007142e8 initialises: the time it ends on at +0x2c.
struct UnkMotionTracks;

struct UnkKiStrikeOwner_l4365a8 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* actions;  // 0x220
};

// What names the attack's timeline: the key at +0x30.
struct UnkKiStrikeDesc_l4365a8 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkKiStrikeInfo_l4365a8 {
    UnkKiStrikeDesc_l4365a8* desc;
};

struct UnkKiStrikeAttack_l4365a8;

struct UnkKiStrikeAttackVtbl_l4365a8 {
    void* pad_0x0[0xb0 / 8];
    UnkKiStrikeInfo_l4365a8* (*GetInfo)(UnkKiStrikeAttack_l4365a8* self);  // 0xb0
};

struct UnkKiStrikeAttack_l4365a8 {
    UnkKiStrikeAttackVtbl_l4365a8* vtbl;
    UnkKiStrikeOwner_l4365a8* owner;  // 0x8
    u8 pad_0x10[0x64 - 0x10];
    f32 field_0x64;
    f32 field_0x68;
};

void fn_71004365a8(UnkKiStrikeAttack_l4365a8* self) {
    self->field_0x64 = 0.0f;
    UnkStruct_7101176ea8* actions = self->owner->actions;
    if (!actions)
        return;
    u64 key = self->vtbl->GetInfo(self)->desc->key;
    UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101176d34(actions, reinterpret_cast<void*>(key)));
    if (timeline) {
        UnkStruct_71007142e8 motion;
        fn_71007142e8(&motion);
        UnkMotionTracks* tracks = timeline->tracks;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
        self->field_0x64 = motion.xform.m[2][3];
    }
    timeline = static_cast<UnkTimeline*>(
        fn_7101176d34(self->owner->actions, reinterpret_cast<void*>(0xf8d5c0f49322e887ull)));
    if (!timeline)
        return;
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    self->field_0x68 = __builtin_fabsf(motion.xform.m[2][3]);
}
