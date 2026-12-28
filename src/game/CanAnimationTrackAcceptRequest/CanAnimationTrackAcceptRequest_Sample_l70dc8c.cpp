// Unit 1134 (CanAnimationTrackAcceptRequest), fn_710070dc8c: samples the motion a track's playing action made
// since the last step, for the motion parts the action has, and adds it to the track's motion; then keeps the
// action's time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActionInstance.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "types.h"

struct UnkPlayer_b42;
struct UnkTrackAction_l70da74;

// The action being played, a timeline.
struct UnkTrackDef_l70dc8c {
    u8 pad_0x0[0x34];
    u32 flags;  // 0x34
};

struct UnkTrackInstance_l70dc8c {
    u8 pad_0x0[0x10];
    UnkTrackDef_l70dc8c* def;  // 0x10
    u8 pad_0x18[0x98];
    UnkMotionTracks* tracks;  // 0xb0

    UnkPlayer_b42* Player() { return reinterpret_cast<UnkPlayer_b42*>(this); }
};

struct UnkTrackAction_l70dc8c {
    u8 pad_0x0[0x28];
    UnkTrackInstance_l70dc8c* player;  // 0x28
    u8 pad_0x30[0x8];
    UnkStruct_71007142e8 motion;  // 0x38
    f32 time;                     // 0xa8
};
static_assert(__builtin_offsetof(UnkTrackAction_l70dc8c, time) == 0xa8, "layout");

void fn_710070dc8c(UnkTrackAction_l70da74* action, const UnkFlags_71007142e8& mode, bool flag) {
    UnkTrackAction_l70dc8c* self = reinterpret_cast<UnkTrackAction_l70dc8c*>(action);
    if (!fn_7100c95ed8(self->player->Player())) {
        UnkTrackDef_l70dc8c* def = self->player->def;
        const u32 parts = mode.bits;
        const u32 flags = def->flags;
        if (((parts & 2) && (flags & 1)) || ((parts & 4) && (flags & 2))) {
            UnkStruct_71007142e8 sampled;
            fn_71007142e8(&sampled);
            UnkStruct_71007142e8* motion = &self->motion;
            f32 from = fn_7100b8aff0(self->time, reinterpret_cast<UnkAnimTiming*>(def));
            s32 to = fn_7100c95f28(self->player->Player());
            fn_7100b8b3bc(reinterpret_cast<UnkTimeline*>(def), &sampled, self->player->tracks, &mode.bits, from, to);
            if (flag)
                fn_71007143c8(motion, UnkFlagsAll_71007142e8());
            fn_7100714808(motion, reinterpret_cast<UnkStruct_71007142e8_ovb0257*>(&sampled), 1);
        }
    }
    self->time = fn_7100c95f34(self->player->Player());
}
