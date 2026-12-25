// CShakernautAIComponent's unit: the matrix for an aim angle, taken from a cache of per-angle samples
// (added on a miss when the cache may grow), turned by the owner's rotation and moved to its translation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkTU54.h"
#include "types.h"

#include <new>

struct UnkAimSamples_b8fb48;

// One sample: the angle and the bone's matrix.
struct UnkAimSample_b8fb48 {
    f32 time;
    base::math::Matrix44 matrix;

    explicit UnkAimSample_b8fb48(f32 t) : matrix() {
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
        time = t;
    }
};

struct UnkAngleCache_l6b011c {
    UnkAimSample_b8fb48* data;  // 0x0
    u32 count;                  // 0x8
    u32 capacity;               // 0xc
    u32 growStep;               // 0x10
    bool autoGrow;              // 0x14

    // The index of the sample taken at the angle, or the count when there is none.
    u32 Find(f32 key) const {
        u32 index = 0;
        for (const UnkAimSample_b8fb48 *it = data, *end = data + count; it != end; ++it) {
            const bool found = it->time == key;
            index += !found;
            if (found)
                break;
        }
        return index;
    }

    UnkAimSample_b8fb48& At(u32 index) {
        if (autoGrow && index >= count) {
            u32 newCapacity = capacity;
            if (index >= newCapacity && growStep != 0)
                newCapacity = (index / growStep + 1) * growStep;
            UnkAimSamples_b8fb48* self = reinterpret_cast<UnkAimSamples_b8fb48*>(this);
            fn_7100467cc4(self, newCapacity);
            u32 newCount = index + 1;
            fn_7100467cc4(self, newCount);
            for (u32 i = count; i < newCount; i++)
                new (&data[i]) UnkAimSample_b8fb48(0.0f);
            count = newCount;
        }
        return data[index];
    }
};

struct UnkAimMatrix {
    f32 m[16];

    UnkAimMatrix& operator=(const UnkAimMatrix& other) {
        for (s32 i = 0; i < 16; i++)
            m[i] = other.m[i];
        return *this;
    }
};

using base::math::CVector2D;

struct UnkShakernautAim {
    void* field_0x0;
    void* field_0x8;
    CVector2D* field_0x10;
};

extern bool g_unk_7172706401;
extern UnkAimSamples_b8fb48 g_unk_7172706408;  // UnkAngleCache_l6b011c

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

    UnkAngleCache_l6b011c* cache = reinterpret_cast<UnkAngleCache_l6b011c*>(&g_unk_7172706408);
    u32 index = cache->Find(key);

    base::math::CopyMatrix(&result, cache->At(index).matrix);
    Rotate(&result, rotation);
    result.m[3] = x + result.m[3];
    result.m[7] = y + result.m[7];
    result.m[11] = z + result.m[11];
    return out;
}
