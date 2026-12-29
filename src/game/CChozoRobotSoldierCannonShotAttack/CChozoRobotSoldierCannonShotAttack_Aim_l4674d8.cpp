// CChozoRobotSoldierCannonShotAttack's unit: the cannon's shot matrix for an aim angle, taken from the
// sampled table g_unk_71726cb9c8 (one sample per degree), turned by the frame's rotation and moved to its
// translation; identity until the table is sampled.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkAimSampleArray.h"
#include "game/UnkTU54.h"
#include "types.h"

// Turns m by the rotation angles.
inline void Rotate(base::math::Matrix44* m, const base::math::Vector3& angles) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *m));
}

base::math::Matrix44 fn_71004674d8(void* self, const base::math::Matrix44& frame, f32 angle) {
    base::math::Matrix44 result;
    if (!g_unk_71726cb9c0) {
        base::math::CopyMatrix(&result, g_unk_7101a1a680);
        return result;
    }

    if (angle < -180.0f)
        angle += 360.0f;
    if (angle > 180.0f)
        angle -= 360.0f;

    f32 x = frame.m[3];
    f32 y = frame.m[7];
    f32 z = frame.m[11];
    base::math::Vector3 rotation = fn_7100076acc(reinterpret_cast<const Transform*>(&frame));
    u32 index = static_cast<u32>(angle + 180.0f);

    UnkAimSampleArray* samples = reinterpret_cast<UnkAimSampleArray*>(&g_unk_71726cb9c8);
    base::math::CopyMatrix(&result, samples->At(index).matrix);
    Rotate(&result, rotation);
    result.m[3] = x + result.m[3];
    result.m[7] = y + result.m[7];
    result.m[11] = z + result.m[11];
    return result;
}
