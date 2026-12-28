// Builds two axes perpendicular to an up vector: either from a rotation matrix around that
// up vector (columns 0/1, re-orthogonalised with cross products) or from fixed unit axes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/math/CVectorOps.h"

using base::math::CVector3D;

struct UnkOwner_710016fa84 {
    u8 pad[0x438];
    bool field_0x438;
    bool field_0x439;
};

extern const CVector3D unk_71016481b0 __attribute__((visibility("hidden")));
extern const CVector3D unk_71016481bc __attribute__((visibility("hidden")));

void MakeZRotationMatrix(f32 angle, base::math::Matrix44* out);
void fn_7100079584(const CVector3D* axis, base::math::Matrix44* out, f32 angle);
void fn_710007a620(const CVector3D* axis, const CVector3D* rot, CVector3D* out);

static inline void Cross(CVector3D* out_, const CVector3D* a_, const CVector3D* b_) {
    f32* out = &out_->x;
    const f32* a = &a_->x;
    const f32* b = &b_->x;
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

// Fills the rotation matrix around the up vector, if this owner uses one.
static inline bool BuildMatrix(const UnkOwner_710016fa84* self, const CVector3D* up,
                               const CVector3D* rot, base::math::Matrix44* m) {
    if (self->field_0x438 && self->field_0x439) {
        f32 angle = rot->z;
        if (up->z < -0.8f)
            MakeZRotationMatrix(-angle, m);
        else
            fn_7100079584(up, m, angle);
        return true;
    }
    if (self->field_0x439) {
        fn_7100079584(up, m, rot->z);
        return true;
    }
    return false;
}

void fn_710016fa84(UnkOwner_710016fa84* self, const CVector3D* up, const CVector3D* rot,
                   CVector3D* side, CVector3D* fwd) {
    {
        base::math::Matrix44 m;
        if (BuildMatrix(self, up, rot, &m)) {
            if (self->field_0x438) {
                side->x = m.m[1];
                side->y = m.m[5];
                side->z = m.m[9];
                Cross(fwd, side, up);
                *fwd = Normalized(*fwd);
            } else {
                fwd->x = m.m[0];
                fwd->y = m.m[4];
                fwd->z = m.m[8];
            }
            Cross(side, up, fwd);
            return;
        }
    }
    fn_710007a620(&unk_71016481b0, rot, side);
    if (self->field_0x438) {
        Cross(fwd, side, up);
        *fwd = Normalized(*fwd);
    } else {
        fn_710007a620(&unk_71016481bc, rot, fwd);
    }
}
