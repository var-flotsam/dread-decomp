// Unit 224 (tools/tu_map.py, no class hint): the view's matrix, rebuilt on first use from its position and scale
// (fn_710019d920, which also sets the aspect ratio of the size it is given), and the growth of an array of two-word
// elements to hold an index (fn_710019cf9c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/global/CRntVector.h"
#include "game/UnkSize_ovb0245.h"
#include "game/UnkTU178.h"
#include "game/UnkTU54.h"
#include "game/UnkView_ovb0245.h"
#include "game/UnkXformNode.h"
#include "types.h"

static_assert(__builtin_offsetof(UnkView_ovb0245, matrix_valid) == 0x1ac, "layout");

base::math::Matrix44* fn_710019d920(UnkView_ovb0245* self, UnkSize_ovb0245* size) {
    if (!self->matrix_valid) {
        self->matrix_valid = 1;
        base::math::Matrix44 m = fn_71000791a8(self->position, base::math::Vector3(0.0f, 0.0f, 0.0f), self->scale);
        base::math::CopyMatrix(&self->matrix, m);
        fn_710015bf40(&self->matrix, (f32)size->width / (f32)size->height);
    }
    return &self->matrix;
}


struct UnkPair_ovb0245 {
    typedef u32 U32A;
    U32A w[2];
    UnkPair_ovb0245() {
        w[0] = 0;
        w[1] = 0;
    }
    UnkPair_ovb0245(const UnkPair_ovb0245& o) {
        w[0] = o.w[0];
        w[1] = o.w[1];
    }
};

// As src/game/UnkFrameSource.cpp declares it (UnkFrameVector derives from CRntVector, UnkFramePair is the element above).
template <class T>
struct UnkFrameVector;
struct UnkFramePair;

// GrowAt inlined whole (flatten): the original's out-of-line GrowAt copy for this array.
__attribute__((flatten)) UnkFramePair* fn_710019cf9c(UnkFrameVector<UnkFramePair>* v, u32 index) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkPair_ovb0245>*>(v);
    return reinterpret_cast<UnkFramePair*>(&self->GrowAt(index));
}
