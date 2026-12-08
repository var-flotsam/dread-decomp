// CShakernautAIComponent's unit: the matrix for an aim angle, taken from a cache of per-angle matrices
// (added on a miss when the cache may grow), turned by the transform's angles and moved by its translation.
// Names and layouts are placeholders.
#include "types.h"
#include "base/math/Matrix44.h"
#include "base/math/CVector.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"

struct UnkAngleMatrix {
    f32 angle;
    base::math::Matrix44 matrix;

    UnkAngleMatrix() : angle(0.0f) {
        matrix.m[0] = 1.0f;
        matrix.m[1] = 0.0f;
        matrix.m[2] = 0.0f;
        matrix.m[3] = 0.0f;
        matrix.m[4] = 0.0f;
        matrix.m[5] = 1.0f;
        matrix.m[6] = 0.0f;
        matrix.m[7] = 0.0f;
        matrix.m[8] = 0.0f;
        matrix.m[9] = 0.0f;
        matrix.m[10] = 1.0f;
        matrix.m[11] = 0.0f;
        matrix.m[12] = 0.0f;
        matrix.m[13] = 0.0f;
        matrix.m[14] = 0.0f;
        matrix.m[15] = 1.0f;
    }
};
static_assert(sizeof(UnkAngleMatrix) == 0x44, "UnkAngleMatrix size");

struct UnkAngleMatrixCache {
    UnkAngleMatrix* data;
    u32 count;
    u32 capacity;
    u32 growStep;
    bool growable;
};

extern bool g_unk_7172706401;
extern UnkAngleMatrixCache g_unk_7172706408;

void fn_7100467cc4(char* p0, u32 p1);
base::math::Matrix44 fn_7100078e54(f32 a, f32 b, f32 c);

inline void* operator new(unsigned long, void* where) noexcept {
    return where;
}

// Turns m by the angles, then moves it by (x, y, z).
inline void TurnAndMove(base::math::Matrix44* m, const base::math::Vector3& angles, f32 x, f32 y, f32 z) {
    base::math::Matrix44 turned = fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *m);
    base::math::CopyMatrix(m, turned);
    m->m[3] = x + turned.m[3];
    m->m[7] = y + turned.m[7];
    m->m[11] = z + turned.m[11];
}

base::math::Matrix44 fn_71006b011c(void* self, f32 angle, const Transform* xf) {
    base::math::Matrix44 result;
    if (!g_unk_7172706401) {
        base::math::CopyMatrix(&result, g_unk_7101a1a680);
        return result;
    }

    f32 x = xf->m[0][3];
    f32 y = xf->m[1][3];
    f32 z = xf->m[2][3];
    base::math::Vector3 angles = fn_7100076acc(xf);

    UnkAngleMatrixCache& cache = g_unk_7172706408;
    f32 clamped = !(angle < -45.0f) ? angle : -45.0f;
    clamped = !(clamped >= 90.0f) ? clamped : 90.0f;
    f32 key = (f32)(s32)__builtin_roundf(clamped);

    u32 i = 0;
    if (cache.count != 0) {
        UnkAngleMatrix* it = cache.data;
        UnkAngleMatrix* end = it + cache.count;
        do {
            if ((it++)->angle == key) {
                break;
            }
            ++i;
        } while (it != end);
    }

    if (i >= cache.count && cache.growable) {
        u32 capacity = cache.capacity;
        if (i >= capacity && cache.growStep != 0) {
            capacity = (i / cache.growStep + 1) * cache.growStep;
        }
        fn_7100467cc4(reinterpret_cast<char*>(&cache), capacity);
        u32 count = i + 1;
        fn_7100467cc4(reinterpret_cast<char*>(&cache), count);
        for (u32 k = cache.count; k < count; ++k) {
            new (&cache.data[k]) UnkAngleMatrix();
        }
        cache.count = count;
    }

    base::math::CopyMatrix(&result, cache.data[i].matrix);
    TurnAndMove(&result, angles, x, y, z);
    return result;
}
