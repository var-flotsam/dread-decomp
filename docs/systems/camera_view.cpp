// Flat view at an assumed 16:9. Build from the repository root as in camera.md.
#include <cmath>
#include <cstdio>
#include "base/math/Vector3.h"
#include "base/math/CVector.h"
using base::math::Vector3;
using base::math::CVector3D;
void fn_71007654b0(const Vector3*, float, const Vector3*, const Vector3*, Vector3*, Vector3*, Vector3*, Vector3*, bool, bool);
float fn_7100132fa0() { return 16.f / 9; }
namespace fret {
float fn_71012395f0(float x, float) { return tanf(x); }
float fn_71012399f0(float x) { return atanf(x); }
}
// The two plane intersections are unreachable in the flat branch.
struct UnkPoint3f;
extern const CVector3D g_unk_710164aa78 = {0, 0, 1};
float fn_71000764a0(const UnkPoint3f*, const UnkPoint3f*, const UnkPoint3f*, UnkPoint3f*, const UnkPoint3f*, float*) { __builtin_trap(); }
u32 fn_7100110cd4(const CVector3D*, const CVector3D*, const CVector3D*, const CVector3D*, CVector3D*) { __builtin_trap(); }

float fn_7100217ee0(float, float);

// Arithmetic model of one axis, not a raycast. Assume both inward walls at
// 0 and 100 are hit in each pass, with no extra motion or history weighting.
static int both_hits(int centre, int half) {
    const int low = centre - half, high = centre + half;
    if (low >= 0 || high <= 100)
        __builtin_trap();
    return centre + (0 - low) + (100 - high);
}

int main() {
    const Vector3 dir(0, 0, -1), plane(0, 0, 0);
    const float depths[] = {1000, 1665.8074f, 2250, 2630};
    for (float d : depths) {
        const Vector3 pos(17, -11, plane.z + d);
        // Perspective, unmodified view, scene +94 = 16/9 and +98 = 1.
        // The scene passes the whole angle to the vertical FOV conversion.
        const double radians = 3.141592653589793 / 180;
        const double h = 45 * radians / 2;
        const double scene = 2 * d * tan(fn_7100217ee0(45, fn_7100132fa0()) * radians / 2);
        if (!(fabs(scene - 2 * d * tan(h) * 9 / 16) < 0.002))
            return 1;
        for (int inset = 0; inset <= 1; ++inset) {
            Vector3 c[4];
            fn_71007654b0(&pos, 45, &dir, &plane, c, c+1, c+2, c+3, true, inset);
            const double x = d * tan(h) - inset * 40;
            const double y = d * tan(2 * atan(tan(h / 2) * 9 / 16)) - inset * 24;
            for (int i = 0; i < 4; ++i)
                if (!(fabs(c[i].x - pos.x - (i & 1 ? -x : x)) < 0.002 &&
                      fabs(c[i].y - pos.y - (i & 2 ? -y : y)) < 0.002 && c[i].z == plane.z))
                    return 1;
            const double width = c[0].x - c[3].x, height = c[0].y - c[3].y;
            if (!inset)
                printf("z %.4f  scene %.2f x %.2f  boundary %.2f x %.2f", d, width, scene, width, height);
            else
                printf("  inset %.2f x %.2f  vertical excess/edge %.2f\n", width, height, (scene - height) / 2);
        }
    }
    const int first = both_hits(43, 63);
    const int second = both_hits(first, 62);  // vertical recheck, corners one unit in
    if (first != 57 || second != 43)
        return 1;
    printf("opposing hits model: 43 -> %d -> %d (second pass on y)\n", first, second);
}
