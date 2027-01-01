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

int main() {
    const Vector3 dir(0, 0, -1), plane(0, 0, 50);
    const float depths[] = {1000, 1665.8074f, 2250, 2630};
    for (float d : depths) {
        const Vector3 pos(17, -11, plane.z + d);
        for (int inset = 0; inset <= 1; ++inset) {
            Vector3 c[4];
            fn_71007654b0(&pos, 45, &dir, &plane, c, c+1, c+2, c+3, true, inset);
            const double h = 3.141592653589793 / 8;
            const double x = d * tan(h) - inset * 40;
            const double y = d * tan(2 * atan(tan(h / 2) * 9 / 16)) - inset * 24;
            for (int i = 0; i < 4; ++i)
                if (!(fabs(c[i].x - pos.x - (i & 1 ? -x : x)) < 0.002 &&
                      fabs(c[i].y - pos.y - (i & 2 ? -y : y)) < 0.002 && c[i].z == plane.z))
                    return 1;
            printf("%.4f %d %.2f %.2f\n", d, inset, c[0].x - c[3].x, c[0].y - c[3].y);
        }
    }
}
