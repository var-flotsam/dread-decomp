#pragma once

// base::animation::AnimationFile: the start of a skeletal animation file (.bcskla) as it is held in memory, its
// tracks following the header. The type name and the member names are inferred; the layout agrees with
// mercury-engine-data-structures' BCSKLA_DREAD (docs/references.md), which reads the magic "MANM", the version
// 1.10.0, a word it does not name, the frame count, the track count and the tracks at 0x18.
//
// base::animation::CAnimationResource keeps the file's contents as one of these (its `animation`). The readers:
// - the resource's own slots: fn_7100004ef0 finds a bone's track and evaluates it, and fn_7100004f50 evaluates
//   the root motion track; both scale the time they are given by frame_count;
// - CSkeletalAnimation's unit (tools/tu_map.py unit 21): fn_7100013be4 applies every track to the skeleton's
//   matrices, and fn_7100013a4c and fn_7100013b6c read wrap_mode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/animation/AnimationTrack.h"
#include "types.h"

namespace base::animation {

struct AnimationFile {
    char magic[4];  // "MANM"
    u16 version_major;  // 0x4
    u8 version_minor;   // 0x6
    u8 version_patch;   // 0x7
    // How a time past the animation's end is mapped back into it, as fn_7100027990's mode: 0 clamped to the
    // last frame, 1 wrapped around (a loop), 2 reflected back and forth. fn_7100013b6c maps the advanced time
    // with it; fn_7100013a4c reports an animation that does not clamp as never finished.
    s32 wrap_mode;  // 0x8
    // fn_7100004ef0 and fn_7100004f50 multiply the time they are given by it before they evaluate a track.
    f32 frame_count;  // 0xc
    s32 track_count;  // 0x10
    AnimationTrack tracks[1];  // 0x18, track_count of them
};
static_assert(__builtin_offsetof(AnimationFile, tracks) == 0x18, "base::animation::AnimationFile layout");

}  // namespace base::animation
