// The world matrix of one bone of a skinned model, if it exists: the owner's transform matrix
// (Transform at +0x80, include/game/UnkXformNode.h) times the bone's matrix (fn_71000127c8). The
// bones (0x98-byte entries keyed by u64 ids, in the skeleton reached through +0x78 and +0x80) are
// updated first (fn_710019b9c8). By index (fn_71001c1b70) or by id (fn_71001c1694).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneCalls.h"
#include "base/math/Matrix44.h"
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "game/UnkSlots.h"
#include "game/UnkSphere.h"
#include "game/UnkTU218.h"
#include "game/UnkTU222.h"
#include "game/UnkTU23.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"

using base::color::CColor4F;
using base::math::CVector4D;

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

struct UnkBoneOwner {
    u8 pad_0x0[0x20];
    UnkSphere sphere;
    u8 pad_0x70[0x8];
    UnkBoneArrayHolder* holder;
    Transform xform;
    u8 pad_0xdc[0xc];
    struct UnkBoneDriver* driver;
    u8 matrices_by_id[0x28];  // fn_7100015508 looks a matrix up by id
    u8 pad_0x118[0x1f0];
    struct UnkColorBlend* blends[9];
    u32 blend_count;
    u8 pad_0x354[0x5];
    bool field_0x359;
    u8 pad_0x35a[0x7];
    bool field_0x361;
};
static_assert(offsetof(UnkBoneOwner, matrices_by_id) == 0xf0, "layout");

// What drives the bones (+0xe8).
struct UnkBoneDriver {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkBoneArrayHolder* holder);
};

bool GetBoneWorldMatrixByIndex(UnkBoneOwner* self, u32 index, base::math::Matrix44* out) {
    UnkBoneArray* bones = self->holder->bones;
    fn_710019b9c8(bones);
    UnkBone_0x98* bone = &bones->bones[index];
    if (!bone)
        return false;
    base::math::Matrix44 m = fn_71000127c8(self->xform.GetMatrix(), bone->matrix);
    base::math::CopyMatrix(out, m);
    return true;
}

// The bone with an id, or null (the lookup is written as a null-or-pointer result).
static inline UnkBone_0x98* FindBone(UnkBoneArray* bones, const u64& id) {
    UnkBone_0x98* p = bones->by_id.Find(id);
    return p == bones->by_id.End() ? nullptr : p;
}

bool fn_71001c1694(UnkBoneOwner* self, const u64* id, base::math::Matrix44* out) {
    UnkBoneArray* bones = self->holder->bones;
    fn_710019b9c8(bones);
    UnkBone_0x98* bone = FindBone(bones, *id);
    if (bone) {
        base::math::Matrix44 m = fn_71000127c8(self->xform.GetMatrix(), bone->matrix);
        base::math::CopyMatrix(out, m);
        return true;
    }
    return false;
}

// The model-space matrix of a bone: the matrices up its chain of parents (a bone starts with its
// parent and a pointer to its matrix), times the owner's scale (fn_7100079138 builds the scale
// matrix): fn_71001c1c70.
struct UnkLinkedBone {
    UnkLinkedBone* parent;
    const base::math::Matrix44* matrix;
};

static inline void SetIdentity(base::math::Matrix44* m) {
    // Zeroes everything, then sets the diagonal from the last element.
    for (int i = 0; i < 16; ++i)
        m->m[i] = 0.0f;
    for (int i = 3; i >= 0; --i)
        m->m[i * 5] = 1.0f;
}

bool fn_71001c1c70(UnkBoneOwner* self, u32 index, base::math::Matrix44* out) {
    UnkLinkedBone* bone = reinterpret_cast<UnkLinkedBone*>(&self->holder->bones->bones[index]);
    SetIdentity(out);
    for (; bone; bone = bone->parent) {
        base::math::Matrix44 m = fn_71000127c8(*bone->matrix, *out);
        base::math::CopyMatrix(out, m);
    }
    base::math::Vector3 s = self->xform.GetScale();
    base::math::Matrix44 m = fn_71000127c8(fn_7100079138(s.x, s.y, s.z), *out);
    base::math::CopyMatrix(out, m);
    return true;
}

// Sets the owner's scale, unless it is within 0.001 of the current one: the size of the part at
// 0x20 follows the largest component (fn_710021693c) and the holder takes the new matrix
// (fn_71001c1f9c).

// By reference, as std::max (by value the compiler orders the loads differently).
static inline const f32& Larger(const f32& a, const f32& b) { return a < b ? b : a; }

static inline f32 Largest(base::math::Vector3 v) { return Larger(Larger(v.x, v.y), v.z); }

void SetScaleRescalingSphereAndHolderMatrix(UnkBoneOwner* self, const base::math::Vector3* scale) {
    base::math::Vector3 old = self->xform.GetScale();
    if (__builtin_fabsf(old.x - scale->x) < 0.001f && __builtin_fabsf(old.y - scale->y) < 0.001f &&
        __builtin_fabsf(old.z - scale->z) < 0.001f)
        return;
    f32 old_largest = Largest(self->xform.GetScale());
    self->xform.SetScale(*scale);
    fn_710021693c(&self->sphere, self->sphere.radius * (Largest(self->xform.GetScale()) / old_largest));
    const base::math::Matrix44& m = self->xform.GetMatrix();
    base::math::CopyMatrix(&self->holder->matrix, m);
}

// The same by id (fn_71001c1920).
bool GetScaledBoneChainMatrixById(UnkBoneOwner* self, const u64* id, base::math::Matrix44* out) {
    UnkBoneArray* bones = self->holder->bones;
    UnkBone_0x98* found = FindBone(bones, *id);
    if (!found)
        return false;
    UnkLinkedBone* bone = reinterpret_cast<UnkLinkedBone*>(found);
    SetIdentity(out);
    for (; bone; bone = bone->parent) {
        base::math::Matrix44 m = fn_71000127c8(*bone->matrix, *out);
        base::math::CopyMatrix(out, m);
    }
    base::math::Vector3 s = self->xform.GetScale();
    base::math::Matrix44 m = fn_71000127c8(fn_7100079138(s.x, s.y, s.z), *out);
    base::math::CopyMatrix(out, m);
    return true;
}

// Stores a bone's matrix relative to its parent, from one relative to the owner: the owner's matrix
// times the parent's, inverted in place (fn_710007839c), times the given one. Kept in the owner's
// matrices by id (fn_7100015508) when the id has one; the skeleton is then marked for update
// (fn_71001c1514).

bool fn_71001c1514(UnkBoneOwner* self, const u64* id, const base::math::Matrix44* m) {
    UnkBoneArray* bones = self->holder->bones;
    UnkBone_0x98* bone = FindBone(bones, *id);
    if (!bone)
        return false;
    base::math::Matrix44 inv = fn_71000127c8(self->xform.GetMatrix(), bone->parent->matrix);
    fn_710007839c(&inv);
    base::math::Matrix44 local = fn_71000127c8(inv, *m);
    if (base::math::Matrix44* stored = fn_7100015508(self->matrices_by_id, *id))
        base::math::CopyMatrix(stored, local);
    bones->field_0x30 = false;
    return true;
}

// A bone's own matrix, or the one it points to at 0x10, by id after the update (fn_71001c17e4,
// fn_71001c1e5c).
bool fn_71001c17e4(UnkBoneOwner* self, const u64* id, base::math::Matrix44* out) {
    UnkBoneArray* bones = self->holder->bones;
    fn_710019b9c8(bones);
    UnkBone_0x98* bone = FindBone(bones, *id);
    if (!bone)
        return false;
    base::math::CopyMatrix(out, bone->matrix);
    return true;
}

bool fn_71001c1e5c(UnkBoneOwner* self, const u64* id, base::math::Matrix44* out) {
    UnkBoneArray* bones = self->holder->bones;
    fn_710019b9c8(bones);
    UnkBone_0x98* bone = FindBone(bones, *id);
    if (!bone)
        return false;
    base::math::CopyMatrix(out, *bone->matrix_0x10);
    return true;
}

// Sets the owner's matrix when it differs (the matrix becomes valid and a global mask of flags is
// cleared): the part at 0x20 takes its point moved by the new matrix (fn_7100077c70,
// fn_7100216978) and a size scaled as the largest scale component, and the holder the new matrix
// (fn_71001c21d4).
extern u32 g_unk_716e554858 __attribute__((visibility("hidden")));
base::math::Vector3 fn_7100077c70(const base::math::Matrix44& m, const base::math::Vector3& p);

void fn_71001c21d4(UnkBoneOwner* self, const base::math::Matrix44* m) {
    if (__builtin_memcmp(m, &self->xform.GetMatrix(), sizeof(base::math::Matrix44)) == 0)
        return;
    f32 old_largest = Largest(self->xform.GetScale());
    for (int i = 0; i < 16; ++i)
        (&self->xform.m[0][0])[i] = m->m[i];
    self->xform.flags = (self->xform.flags | 8) & ~g_unk_716e554858;
    UnkSphere* sphere = &self->sphere;
    {
        base::math::Vector3 p = fn_7100077c70(self->xform.GetMatrix(), sphere->offset);
        fn_7100216978(sphere, &p);
    }
    f32 size = sphere->radius;
    fn_710021693c(sphere, size * (Largest(self->xform.GetScale()) / old_largest));
    const base::math::Matrix44& n = self->xform.GetMatrix();
    base::math::CopyMatrix(&self->holder->matrix, n);
    self->field_0x359 = false;
}

// The same from a whole transform, copied when it is another one (fn_71001c2480).
void fn_71001c2480(UnkXformTarget* target, Transform* x) {
    // The transform nodes know this owner as UnkXformTarget (include/game/UnkXformNode.h).
    UnkBoneOwner* self = reinterpret_cast<UnkBoneOwner*>(target);
    if (__builtin_memcmp(&x->GetMatrix(), &self->xform.GetMatrix(), sizeof(base::math::Matrix44)) == 0)
        return;
    f32 old_largest = Largest(self->xform.GetScale());
    if (&self->xform != x)
        new (&self->xform) Transform(*x);
    UnkSphere* sphere = &self->sphere;
    {
        base::math::Vector3 p = fn_7100077c70(self->xform.GetMatrix(), sphere->offset);
        fn_7100216978(sphere, &p);
    }
    f32 size = sphere->radius;
    fn_710021693c(sphere, size * (Largest(self->xform.GetScale()) / old_largest));
    const base::math::Matrix44& n = self->xform.GetMatrix();
    base::math::CopyMatrix(&self->holder->matrix, n);
}

// Attaches a driver, which takes the holder (its slot 0x18), and flags the owner (fn_71001c1400).
void fn_71001c1400(UnkBoneOwner* self, UnkBoneDriver* driver) {
    self->driver = driver;
    driver->vf_0x18(self->holder);
    self->field_0x361 = true;
}

// The colour of a slot of the slot table (the holder; game/UnkSlots.h) looked up by id
// (fn_7100199d88), each component clamped to be non-negative and stored through the colour's
// assignment, fn_7100030728, as fn_71001c287c (src/game_lo/fn_71001c287c.cpp) does by index
// (fn_71001c2bac).

static inline f32 NonNegative(f32 x) { return x <= 0.0f ? 0.0f : x; }

bool fn_71001c2bac(UnkBoneOwner* self, u64 id, u32 a, CColor4F* out, u32 mode) {
    CVector4D m;
    CColor4F clamped;
    u32 index = 0;
    if (!fn_7100199d88(self->holder, &id, &index))
        return false;
    m = {};
    u32 found = index;
    bool r = fn_71001997c8(self->holder, found, a, &m, mode);
    clamped.r = NonNegative(m.x);
    clamped.g = NonNegative(m.y);
    clamped.b = NonNegative(m.z);
    clamped.a = NonNegative(m.w);
    *out = clamped;
    return r;
}

// A blend of a slot's colour (up to 9 at 0x308, count at 0x350; src/game/UnkSlotBlend.cpp) for a
// key of three words.
struct UnkColorBlend {
    CColor4F from;
    CColor4F to;
    f32 time;
    f32 duration;
    u32 a;
    u32 b;
    u32 c;
};
