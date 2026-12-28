// Unit 20: how an animation track's matrix moves between two times: the whole matrix's change, only its translation's,
// or, without the translation, only its rotation's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAnimTrack_b67a1.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU20.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CopyMatrix;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkMatrix44_7100004f50;
struct UnkTrackSet_7100004f50;

Matrix44 fn_71000782c4(const Matrix44* src);
extern f32 (*g_unk_7101a19088[2])(void* channels, u32 index, f32 t);

// A track's nine channels (translation, angles, scale) and which of the two functions reads each.
struct UnkChannelSet_ovb0262p {
    u8 pad_0x0[8];
    u32 flags;  // 0x8
    u8 channels[1];  // 0xc
};

static inline f32 Channel(UnkChannelSet_ovb0262p* self, u32 index, f32 t) {
    using ReadChannel = f32 (*)(f32 t, void* channels, u32 index);
    return reinterpret_cast<ReadChannel>(g_unk_7101a19088[(self->flags >> index) & 1])(t, self->channels, index);
}

static inline void SetIdentity(Matrix44* m) {
    __builtin_memset(m, 0, sizeof(*m));
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

static inline void SetTranslation(Matrix44* m, f32 x, f32 y, f32 z) {
    m->m[3] = x;
    m->m[7] = y;
    m->m[11] = z;
}

// The inverse of a rotation.
static inline Matrix44 InverseRotation(const Matrix44& rotation) { return fn_71000782c4(&rotation); }

bool fn_7100012d6c(UnkTrackSet_7100004f50* tracks, bool with_translation, bool whole, UnkMatrix44_7100004f50* result,
                   f32 from, f32 to, f32) {
    auto* track = reinterpret_cast<UnkChannelSet_ovb0262p*>(tracks);
    auto* out = reinterpret_cast<Matrix44*>(result);
    if (with_translation) {
        Matrix44 start;
        EvaluateAnimTrackMatrixAtTime(&start, reinterpret_cast<const UnkAnimTrack_b67a1*>(track), from);
        Matrix44 inverse = fn_7100078314(&start);
        if (whole) {
            Matrix44 end;
            EvaluateAnimTrackMatrixAtTime(&end, reinterpret_cast<const UnkAnimTrack_b67a1*>(track), to);
            CopyMatrix(out, fn_71000127c8(inverse, end));
        } else {
            Vector3 position;
            position.x = Channel(track, 0, to);
            position.y = Channel(track, 1, to);
            position.z = Channel(track, 2, to);
            SetIdentity(out);
            Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(
                reinterpret_cast<const UnkMat4f*>(&inverse), &position);
            SetTranslation(out, moved.x, moved.y, moved.z);
        }
    } else {
        Vector3 start;
        start.x = Channel(track, 3, from);
        start.y = Channel(track, 4, from);
        start.z = Channel(track, 5, from);
        Vector3 end;
        end.x = Channel(track, 3, to);
        end.y = Channel(track, 4, to);
        end.z = Channel(track, 5, to);
        Matrix44 change = fn_71000127c8(InverseRotation(fn_7100078fc8(start)), fn_7100078fc8(end));
        CopyMatrix(out, change);
    }
    return true;
}
