// CShakernautAIComponent's unit: the matrix for an aim angle, taken from a cache of per-angle samples
// (added on a miss when the cache may grow), turned by the owner's rotation and moved to its translation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkAimMatrix.h"
#include "game/UnkAimSampleArray.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;

struct UnkShakernautAim {
    void* field_0x0;
    void* field_0x8;
    CVector2D* field_0x10;
};

extern bool g_unk_7172706401;
extern UnkAimSamples_b8fb48 g_unk_7172706408;  // UnkAimSampleArray

// Turns m by the rotation angles.
inline void Rotate(base::math::Matrix44* m, const base::math::Vector3& angles) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *m));
}

UnkAimMatrix fn_71006b011c(UnkShakernautAim* self, void* owner, f32 angle) {
    UnkAimMatrix out;
    base::math::Matrix44& result = reinterpret_cast<base::math::Matrix44&>(out);
    if (!g_unk_7172706401) {
        base::math::CopyMatrix(&result, g_unk_7101a1a680);
        return out;
    }

    const Transform* frame = static_cast<const Transform*>(owner);
    f32 x = frame->m[0][3];
    f32 y = frame->m[1][3];
    f32 z = frame->m[2][3];
    base::math::Vector3 rotation = fn_7100076acc(frame);

    f32 clamped = !(angle < -45.0f) ? angle : -45.0f;
    clamped = !(clamped >= 90.0f) ? clamped : 90.0f;
    f32 key = static_cast<f32>(static_cast<s32>(__builtin_roundf(clamped)));

    UnkAimSampleArray* cache = reinterpret_cast<UnkAimSampleArray*>(&g_unk_7172706408);
    u32 index = cache->Find(key);

    base::math::CopyMatrix(&result, cache->At(index).matrix);
    Rotate(&result, rotation);
    result.m[3] = x + result.m[3];
    result.m[7] = y + result.m[7];
    result.m[11] = z + result.m[11];
    return out;
}
