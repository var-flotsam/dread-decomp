// From unit 1730 of tools/tu_map.py (0x7100b8c7c0-0x7100b8eb60, no reflected class): times on an
// animation's clock given in one of three units (frames, seconds, or a fraction of the whole), and
// their conversion. An animation's timing has its frame count at +0x24 and its length in seconds
// at +0x28; fn_7100b8aff0 turns seconds into frames and fn_7100b8af0c frames into seconds, through
// its table of (seconds, frame, frames per second) points. Holds fn_7100b8deec and fn_7100b8dff0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimTime.h"
#include "game/UnkTU1728.h"
#include "types.h"

struct UnkAnimTiming {
    u8 pad_0x0[0x24];
    s32 frame_count;
    f32 length;
};

f32 fn_7100b8af0c(const UnkAnimTiming* timing, f32 frames);   // frames -> seconds

// `time` in `unit` on `timing`'s clock; 0 for an unknown unit.
f32 fn_7100b8deec(const AnimTime* time, AnimTimeUnit unit, const UnkAnimTiming* timing) {
    switch (unit) {
    case kAnimTimeSeconds:
        if (time->unit == kAnimTimeFrames)
            return fn_7100b8af0c(timing, time->value);
        if (time->unit == kAnimTimeSeconds)
            return time->value;
        return fn_7100b8af0c(timing, (f32)timing->frame_count * time->value);
    case kAnimTimeFrames:
        if (time->unit == kAnimTimeFrames)
            return time->value;
        if (time->unit == kAnimTimeSeconds)
            return fn_7100b8aff0(time->value, timing);
        return (f32)timing->frame_count * time->value;
    case kAnimTimeFraction: {
        f32 frames;
        if (time->unit == kAnimTimeFrames)
            frames = time->value;
        else if (time->unit == kAnimTimeSeconds)
            frames = fn_7100b8aff0(time->value, timing);
        else
            return time->value;
        return frames / (f32)timing->frame_count;
    }
    default:
        return 0.0f;
    }
}

// A player of an animation: its timing and the current frame.
struct UnkAnimPlayer {
    u8 pad_0x0[0x10];
    const UnkAnimTiming* timing;
    u8 pad_0x18[0x60 - 0x18];
    f32 frame;
};

static inline AnimTime Position(const UnkAnimPlayer* player) { return {player->frame, kAnimTimeFrames}; }

// `value` in `unit` on `timing`'s clock, in seconds.
static inline f32 ToSeconds(f32 value, AnimTimeUnit unit, const UnkAnimTiming* timing) {
    if (unit == kAnimTimeFrames)
        return fn_7100b8af0c(timing, value);
    if (unit == kAnimTimeSeconds)
        return value;
    return fn_7100b8af0c(timing, value * (f32)timing->frame_count);
}

// `ref` in seconds on `timing`'s clock: the time itself, the player's position (converted to
// ref's unit on the player's clock, read back on `timing`'s) or what is left of `timing` after it.
// 0 without a player.
f32 fn_7100b8dff0(const AnimTimeRef* ref, const UnkAnimPlayer* player, const UnkAnimTiming* timing) {
    if (ref->origin == kAnimTimeAbsolute)
        return ToSeconds(ref->value, ref->unit, timing);
    if (player) {
        AnimTime position = Position(player);
        f32 time = ToSeconds(fn_7100b8deec(&position, ref->unit, player->timing), ref->unit, timing);
        if (ref->origin == kAnimTimeFromPlaying)
            return time;
        if (ref->origin == kAnimTimeFromPlayingToEnd)
            return timing->length - time;
    }
    return 0.0f;
}
