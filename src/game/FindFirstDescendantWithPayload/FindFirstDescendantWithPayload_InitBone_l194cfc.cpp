// Unit 212: sets up a skeleton's bone: its local matrix, its matrix in the skeleton (the parent's times its own), on
// request a matrix to blend and the inverse of its first one, its name and its place among the parent's children.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/FindFirstDescendantWithPayload.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;

// A matrix built as the identity, or as a copy taken one element at a time.
struct UnkBoneMatrix_l194cfc : Matrix44 {
    UnkBoneMatrix_l194cfc() {
        for (u32 i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
    }
    explicit UnkBoneMatrix_l194cfc(const Matrix44& other) { base::math::CopyMatrix(this, other); }
};

struct UnkBone_l194cfc {
    UnkBone_l194cfc* parent;                              // 0x0
    const Matrix44* local;                                // 0x8
    const Matrix44* current;                              // 0x10
    Matrix44 matrix;                                      // 0x18
    Matrix44* inverse;                                    // 0x58
    Matrix44* blended;                                    // 0x60
    CStrId name;                                          // 0x68
    base::global::CRntVector<UnkBone_l194cfc*> children;  // 0x70
};
static_assert(sizeof(UnkBone_l194cfc) == 0x98, "bone size");

void fn_7100194cfc(UnkRecord98_b54a1* self, u8* transform, UnkRecord98_b54a1* parent, const char* name, bool flag) {
    UnkBone_l194cfc* bone = reinterpret_cast<UnkBone_l194cfc*>(self);
    UnkBone_l194cfc* owner = reinterpret_cast<UnkBone_l194cfc*>(parent);
    const Matrix44* local = reinterpret_cast<const Matrix44*>(transform);

    bone->parent = owner;
    bone->local = local;
    bone->current = local;
    if (owner)
        base::math::CopyMatrix(&bone->matrix, fn_71000127c8(owner->matrix, *local));
    else
        base::math::CopyMatrix(&bone->matrix, *local);

    if (flag) {
        bone->blended = new (AllocateObject(sizeof(UnkBoneMatrix_l194cfc), 0x36)) UnkBoneMatrix_l194cfc();
        bone->inverse = new (AllocateObject(sizeof(UnkBoneMatrix_l194cfc), 0x36)) UnkBoneMatrix_l194cfc(bone->matrix);
        fn_710007839c(bone->inverse);
    } else {
        bone->inverse = nullptr;
        bone->blended = nullptr;
    }

    bone->name.ReleaseAndTake(CStrId(name, true));
    if (owner)
        owner->children.PushBack(bone);
}
