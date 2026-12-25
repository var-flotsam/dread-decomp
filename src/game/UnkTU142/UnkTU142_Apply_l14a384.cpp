// Unit 142: looks up the keyed pose matrix of the applier, brings the applier's matrix into the
// bone's parent space and/or the pose's space, then applies it (fn_710014a5c4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneCalls.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU23.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkMatrixApplier_ovb0176;
struct UnkKeyedEntry;

void fn_710014a5c4(UnkMatrixApplier_ovb0176* self, UnkKeyedEntry* entry, const base::math::Matrix44* matrix);

struct UnkBone_0x98 {
    UnkBone_0x98* parent;
    u8 pad_0x8[0x8];
    const base::math::Matrix44* matrix_0x10;
    base::math::Matrix44 matrix;
    u8 pad_0x58[0x40];
};

struct UnkBoneArrayTag;

struct UnkBoneArray {
    u8 pad_0x0[0x8];
    union {
        UnkBone_0x98* bones;
        base::UnkKeyedArray<UnkBoneArrayTag, u64, UnkBone_0x98> by_id;
    };
    u8 pad_0x20[0x10];
    bool field_0x30;
};

struct UnkBoneArrayHolder {
    u8 pad_0x0[0x80];
    UnkBoneArray* bones;
    base::math::Matrix44 matrix;
};

struct UnkPoseModel {
    u8 pad_0x0[0x70];
    UnkBoneArrayHolder* holder;
};

struct UnkPoseApplier {
    void* vtable;
    f32 weight;
    u8 pad_0xc[4];
    UnkPoseModel* model;
    base::math::Matrix44 matrix;
    u64 key;
    u32 in_model_space;
    bool keep_translation;
    bool relative;
};

static inline UnkBone_0x98* FindBone(UnkBoneArray* bones, const u64& id) {
    UnkBone_0x98* p = bones->by_id.Find(id);
    return p == bones->by_id.End() ? nullptr : p;
}

void fn_710014a384(UnkPoseApplier* self, void* matrices) {
    base::math::Matrix44* pose = fn_7100015508(matrices, self->key);
    if (!pose)
        return;

    base::math::Matrix44 m;
    base::math::CopyMatrix(&m, self->matrix);

    if (!self->in_model_space) {
        UnkBoneArrayHolder* holder = self->model->holder;
        UnkBone_0x98* bone = FindBone(holder->bones, self->key);
        if (bone) {
            base::math::Matrix44 inv = fn_71000127c8(holder->matrix, bone->parent->matrix);
            fn_710007839c(&inv);
            base::math::CopyMatrix(&m, fn_71000127c8(inv, self->matrix));
        }
    }

    if (self->relative)
        base::math::CopyMatrix(&m, fn_71000127c8(*pose, m));

    if (!self->keep_translation) {
        f32 x = pose->m[3];
        f32 y = pose->m[7];
        f32 z = pose->m[11];
        m.m[3] = x;
        m.m[7] = y;
        m.m[11] = z;
    }

    fn_710014a5c4(reinterpret_cast<UnkMatrixApplier_ovb0176*>(self), reinterpret_cast<UnkKeyedEntry*>(pose), &m);
}
