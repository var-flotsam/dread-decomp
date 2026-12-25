#pragma once

// base::animation::AnimationTrack: one bone's track in a skeletal animation file (.bcskla, base/animation/
// AnimationFile.h), 0x30 bytes. The type names and member names are inferred; the layout agrees with
// mercury-engine-data-structures' BoneTrack_Dread (docs/references.md), which reads the same three members.
//
// A track animates nine channels: translation x, y, z, rotation angles x, y, z and scale x, y, z. Each channel is
// a constant value, or the offset of its keyframes, as the channel's bit of keyframed_channels says. Unit 20's
// EvaluateAnimTrackMatrixAtTime (fn_7100012b60) evaluates the nine through the pair of functions at
// 0x7101a19088 (fn_7100004d9c reads the constant, fn_7100004da4 evaluates the keyframes at
// channels + keyframes_offset) and builds the track's matrix at a time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

namespace base::animation {

// A channel: its constant value, or where its keyframes start, counted in bytes from the track's first channel.
union AnimationChannel {
    f32 value;
    u32 keyframes_offset;
};

struct AnimationTrack {
    // The hashed name of the bone the track moves (the skeleton's matrix for it is found by this id,
    // fn_7100015508), or of DC_RootMotion for the track that moves the actor (base::animation::
    // CAnimationResource's root_motion_track).
    u64 bone_id;
    // Bit i set: channel i is keyframed; clear: it holds its value.
    u32 keyframed_channels;  // 0x8
    AnimationChannel channels[9];  // 0xc
};
static_assert(sizeof(AnimationTrack) == 0x30, "base::animation::AnimationTrack layout");

}  // namespace base::animation
