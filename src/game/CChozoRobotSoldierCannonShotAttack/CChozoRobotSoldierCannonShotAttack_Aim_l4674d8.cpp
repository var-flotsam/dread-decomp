// CChozoRobotSoldierCannonShotAttack's unit: the cannon's shot matrix for an aim angle, taken from the
// sampled table g_unk_71726cb9c8 (one sample per degree), turned by the frame's rotation and moved to its
// translation; identity until the table is sampled. Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "types.h"

#include <new>

struct UnkAimSamples_b8fb48;

void fn_7100467cc4(UnkAimSamples_b8fb48* self, s32 capacity);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);

extern bool g_unk_71726cb9c0;
extern UnkAimSamples_b8fb48 g_unk_71726cb9c8;

// One sample: the time and the bone's matrix.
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

struct UnkCannonSamples_l4674d8 {
    UnkAimSample_b8fb48* data;  // 0x0
    u32 count;                  // 0x8
    u32 capacity;               // 0xc
    u32 growStep;               // 0x10
    bool autoGrow;              // 0x14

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

    UnkCannonSamples_l4674d8* samples = reinterpret_cast<UnkCannonSamples_l4674d8*>(&g_unk_71726cb9c8);
    base::math::CopyMatrix(&result, samples->At(index).matrix);
    Rotate(&result, rotation);
    result.m[3] = x + result.m[3];
    result.m[7] = y + result.m[7];
    result.m[11] = z + result.m[11];
    return result;
}
