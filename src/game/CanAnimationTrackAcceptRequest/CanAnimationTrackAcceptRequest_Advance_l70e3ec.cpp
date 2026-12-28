// Unit 1134 (CanAnimationTrackAcceptRequest), fn_710070e3ec: samples the motion that a track's playing action makes
// over a step and adds it to a motion; past the action's end, the rest of the step comes from the action that
// follows it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "types.h"

bool fn_7100c95eac(char* p0);  // whether the player's time wraps
struct UnkUnit1134Upd_b68a4;
f32 fn_710070ddf8(UnkUnit1134Upd_b68a4* self, void* entry, f32 value, f32 dt);
void fn_7100b8b0dc(UnkTimeline* self, void* target, UnkMotionTracks* tracks, const u32* flags, f32 from, f32 to);

constexpr f32 kEpsilon_l70e3ec = 1.1920929e-07f;

// An action, a timeline.
struct UnkAction_l70e3ec {
    u8 pad_0x0[0x14];
    s32 loop;  // 0x14: 1, the action that follows keeps these tracks
    u8 pad_0x18[0xc];
    s32 frame_count;  // 0x24
    f32 length;       // 0x28
    u8 pad_0x2c[0x8];
    u32 motions;  // 0x34: bit 0, has a first motion; bit 1, has a second
    u8 pad_0x38[0x10];
    void* next;  // 0x48: the key of the action that follows
    u8 pad_0x50[0x30];
    UnkMotionTracks* tracks;  // 0x80

    UnkTimeline* Timeline() { return reinterpret_cast<UnkTimeline*>(this); }

    // The frame at `time` seconds.
    f32 FrameAt(f32 time) { return fn_7100b8aff0(time, reinterpret_cast<const UnkAnimTiming*>(this)); }

    // Whether it has one of the wanted motions.
    bool HasAny(const UnkFlags_71007142e8& parts) const {
        const u32 wanted = parts.bits;
        const u32 has = motions;
        if ((wanted & 2) && (has & 1))
            return true;
        return (wanted & 4) && (has & 2);
    }
};

struct UnkActionPlayer_l70e3ec {
    u8 pad_0x0[0x10];
    UnkAction_l70e3ec* action;  // 0x10
    u8 pad_0x18[0x98];
    UnkMotionTracks* tracks;  // 0xb0
};

struct UnkActor_l70e3ec {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animation;  // 0x220
};

struct UnkTrack_l70e3ec {
    void** vtable;
    UnkActor_l70e3ec* actor;  // 0x8
    u8 pad_0x10[0x18];
    UnkActionPlayer_l70e3ec* player;  // 0x28
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710070e3ec(UnkTrack* track, void* target, UnkFlags_71007142e8 parts, f32 time, f32 frames) {
    auto* self = reinterpret_cast<UnkTrack_l70e3ec*>(track);
    if (!self->player || parts.bits == 0)
        return;
    UnkAction_l70e3ec* action = self->player->action;
    if (fn_7100c95eac(reinterpret_cast<char*>(self->player))) {
        fn_7100b8b0dc(action->Timeline(), target, self->player->tracks, &parts.bits, time, frames);
    } else {
        // Within a thousandth of the end is the end.
        const f32 length = action->length;
        f32 end = time + frames;
        if (end - 0.001f <= length && end + 0.001f >= length)
            end = length;
        const f32 from = action->FrameAt(time);
        const f32 to = end > length ? static_cast<f32>(action->frame_count) : action->FrameAt(end);
        const bool has_any = action->HasAny(parts);
        if ((to > from + kEpsilon_l70e3ec) & has_any) {
            UnkMotionTracks* tracks = self->player->tracks;
            fn_7100b8b3bc(action->Timeline(), target, tracks, &parts.bits, from, to);
        }

        if (end > length) {
            if (!self->actor->animation)
                return;
            auto* next = static_cast<UnkAction_l70e3ec*>(fn_7101176d34(self->actor->animation, action->next));
            if (!next)
                return;
            const bool first = (parts.bits & 2) && (next->motions & 1);
            const bool second = (parts.bits & 4) && (next->motions & 2);
            if (!(first | second))
                return;
            const f32 rest = fn_710070ddf8(reinterpret_cast<UnkUnit1134Upd_b68a4*>(self), next, 0.0f, end - length);
            const f32 frame = next->FrameAt(rest);
            const f32 last = static_cast<f32>(next->frame_count);
            const f32 next_to = frame < last ? frame : last;
            if (next_to > kEpsilon_l70e3ec) {
                UnkStruct_71007142e8 sampled;
                fn_71007142e8(&sampled);
                UnkFlags_71007142e8 wanted(0);
                if (first)
                    wanted.bits |= 2;
                if (second)
                    wanted.bits |= 4;
                fn_7100b8b3bc(next->Timeline(), &sampled, action->loop == 1 ? self->player->tracks : next->tracks,
                              &wanted.bits, 0.0f, next_to);
                fn_7100714808(target, reinterpret_cast<UnkStruct_71007142e8_ovb0257*>(&sampled), 1);
            }
        }
    }
}
