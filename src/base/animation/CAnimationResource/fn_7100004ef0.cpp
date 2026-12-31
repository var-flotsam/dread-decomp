// base::animation::CAnimationResource's unit (tools/tu_map.py unit 11): finds the track with the given
// id among the resource's tracks (+0x60) and, when there is one, applies it to the matrix at the time
// scaled by the animation's frame count (fn_7100012b60).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/AnimationFile.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU20.h"
#include "types.h"

struct UnkAnimResource_l004ef0 {
    u8 pad_0x0[0x60];
    base::animation::AnimationFile* animation;  // 0x60
};

bool fn_7100004ef0(UnkAnimResource_l004ef0* self, u64 id, base::math::Matrix44* out, f32 t) {
    const base::animation::AnimationFile* animation = self->animation;
    u32 i = -1;
    while (static_cast<s32>(++i) < animation->track_count) {
        const base::animation::AnimationTrack& track = animation->tracks[i];
        if (track.bone_id == id) {
            EvaluateAnimTrackMatrixAtTime(out, reinterpret_cast<const UnkAnimTrack_b67a1*>(&track),
                                          animation->frame_count * t);
            return true;
        }
    }
    return false;
}
