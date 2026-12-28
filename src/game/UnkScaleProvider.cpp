// From unit 2575 of tools/tu_map.py (0x7100ecf93c-0x7100ecfb5c, no reflected class): a holder of a
// polymorphic object that gives a 3D factor two ways (vtable slots 0x10 and 0x18).
// Holds fn_7100ecfa10 (scales a vector by one of the factors).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

// The factor the object hands back in memory (a user-provided destructor makes it so).
struct UnkScaleFactor {
    f32 x;
    f32 y;
    f32 z;
    ~UnkScaleFactor() {}
};

struct UnkScaleSource {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkScaleFactor vf_0x10(void* a, void* b, f32 t);
    virtual UnkScaleFactor vf_0x18(void* a, void* b, f32 t);
};

struct UnkScaleHolder {
    UnkScaleSource* source;
};

using base::math::CVector3D;

// Multiplies `v` component by component with the source's factor (the second one when `which` is
// set; `a`, `b` and `t` are passed on to it: the original never touches s0, so the callers' `t`,
// CShotManager's shot time, reaches the source). Nothing happens without a source.
void fn_7100ecfa10(UnkScaleHolder* self, void* a, void* b, CVector3D* v, f32 t, s32 which) {
    if (UnkScaleSource* source = self->source) {
        UnkScaleFactor f = which ? source->vf_0x18(a, b, t) : source->vf_0x10(a, b, t);
        v->x = f.x * v->x;
        v->y = f.y * v->y;
        v->z = f.z * v->z;
    }
}
