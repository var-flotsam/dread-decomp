// Unit 2573: (re)launches a shot: drops its old references, takes weak references to the shooter and the
// target, sets flags, velocity, angle, rotation and a random spin, then clears its state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;

void* fn_7100ed77a0(void* player);

// The shot manager's tunables: the shot speed at +0x22b8.
struct UnkShotTunables_lecc424 {
    u8 pad_0x0[0x22b8];
    f32 field_0x22b8;
};
struct UnkStruct_71729cf280;
extern UnkStruct_71729cf280 g_tunable_shot_manager;

// A counted reference released on destruction.
struct UnkShotRef_lecc424 {
    UnkRefObject* p;
    ~UnkShotRef_lecc424() {
        if (UnkRefObject* r = p) {
            if (--r->ref_count == 0)
                r->vf_0x10();
        }
    }
};

struct UnkShotRecord18_lecc424 {
    UnkShotRef_lecc424 ref;
    u8 pad_0x8[0x10];
};

struct UnkShotRecord10_lecc424 {
    UnkShotRef_lecc424 ref;
    u8 pad_0x8[0x8];
};

struct UnkShotLock_lecc424 {
    u8 pad_0x0[0x680];
    WeakHandle* target;  // 0x680
};

struct UnkShotSource_lecc424 : UnkWeakTarget {
    u8 pad_0x8[0x3c];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x2b0 - 0x68];
    UnkShotLock_lecc424* lock;  // 0x2b0

    Vector3 Position() const { return Vector3(x, y, z); }
};

struct UnkShotParams_lecc424 {
    s32 kind;
    u8 field_0x4;
    u8 field_0x5;
};

struct UnkShot_lecc424 {
    void** vtable;
    u8 pad_0x8[0x4];
    u32 field_0xc;
    u8 pad_0x10[0x10];
    u32 flags;  // 0x20
    u8 pad_0x24[0x4];
    WeakHandle* field_0x28;
    WeakHandle* field_0x30;
    u8 pad_0x38[0x30];
    WeakHandle* shooter;  // 0x68
    WeakHandle* source;   // 0x70
    WeakHandle* target;   // 0x78
    void* field_0x80;
    f32 speed;  // 0x88
    u8 pad_0x8c[0x4];
    f32 field_0x90;
    Vector3 velocity;  // 0x94
    u8 pad_0xa0[0xc];
    Vector3 source_pos;  // 0xac
    Vector3 direction;   // 0xb8
    u8 pad_0xc4[0xc];
    Vector3 field_0xd0;
    Vector3 field_0xdc;
    Vector3 field_0xe8;
    u8 pad_0xf4[0x4];
    base::global::CRntVector<UnkShotRecord18_lecc424> field_0xf8;
    base::global::CRntVector<UnkShotRecord10_lecc424> field_0x120;
    u8 pad_0x148[0x1];
    bool field_0x149;
    u8 pad_0x14a[0x1];
    bool field_0x14b[9];
    u8 pad_0x154[0x170 - 0x154];
    f32 field_0x170;
    f32 angle;                       // 0x174
    f32 spin;                        // 0x178
    base::math::Matrix44 rotation;   // 0x17c
    bool field_0x1bc;
    u8 pad_0x1bd[0x3];
    f32 field_0x1c0;
    u8 pad_0x1c4[0x28c - 0x1c4];
    bool field_0x28c;
};
static_assert(__builtin_offsetof(UnkShot_lecc424, field_0xf8) == 0xf8, "placeholder layout");
static_assert(__builtin_offsetof(UnkShot_lecc424, rotation) == 0x17c, "placeholder layout");
static_assert(__builtin_offsetof(UnkShot_lecc424, field_0x1c0) == 0x1c0, "placeholder layout");
static_assert(__builtin_offsetof(UnkShot_lecc424, field_0x28c) == 0x28c, "placeholder layout");

static inline f32 Random(f32 lo, f32 hi) {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)) * (hi - lo) + lo;
}

// A weak reference's assignment: the handle of what `other` refers to.
static inline void AssignWeak(WeakHandle** slot, WeakHandle* const* other) {
    if (slot != other) {
        WeakHandle* handle = *other;
        if (UnkWeakTarget* target = handle ? handle->target : nullptr)
            AssignRef(slot, GetWeakHandle(target));
        else
            ResetRef(slot);
    }
}

inline Vector3 Scaled_lecc424(const Vector3& v, f32 s) {
    const f32 x = v.x * s;
    const f32 y = v.y * s;
    const f32 z = v.z * s;
    return Vector3(x, y, z);
}

inline Vector3 Scaled3_lecc424(Vector3 v, f32 s) {
    Vector3 out;
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
    return out;
}

inline void Scale_lecc424(Vector3& out, const Vector3& v, f32 s) {
    out.x = v.x * s;
    out.y = v.y * s;
    out.z = v.z * s;
}

inline f32 AngleOf_lecc424(Vector3 v) {
    return atan2f(v.y, v.x);
}

void fn_7100ecc424(UnkShot_lecc424* self, const UnkShotParams_lecc424* params, UnkWeakTarget* shooter,
                   UnkShotSource_lecc424* source, void* arg, bool flag) {
    self->speed = reinterpret_cast<const UnkShotTunables_lecc424&>(g_tunable_shot_manager).field_0x22b8;
    self->field_0xf8.Clear();
    self->field_0x120.Clear();

    AssignRef(&self->shooter, GetWeakHandle(shooter));
    self->field_0x80 = arg;
    Vector3 position;
    if (source) {
        AssignRef(&self->source, fn_7100d78378(source));
        position = source->Position();
    } else {
        ResetRef(&self->source);
        position = Vector3(0.0f, 0.0f, 0.0f);
    }
    self->source_pos = position;
    self->field_0x149 = flag;

    ResetRef(&self->target);
    if (params->field_0x5) {
        self->flags |= 0x100;
        AssignWeak(&self->target, &source->lock->target);
    }
    if (params->kind == 2)
        self->flags |= 0x80;
    if (params->field_0x4)
        self->flags |= 0x400;
    self->field_0xc = params->field_0x4;

    const f32 speed = self->speed;
    self->velocity = Vector3(speed * self->direction.x, speed * self->direction.y, speed * self->direction.z);
    self->field_0x170 = 0.0f;
    f32 angle = atan2f(self->direction.y, self->direction.x);
    self->angle = angle < 0.0f ? angle + 6.28318548f : angle;
    base::math::CopyMatrix(&self->rotation, MakeRotationMatrixZ(self->angle));

    self->spin = Random(0.0f, 6.28318548f);
    self->field_0x1c0 = 0.0f;
    self->field_0xdc = self->field_0xd0;
    self->field_0xe8 = self->field_0xd0;
    self->field_0x90 = 0.0f;
    for (bool& b : self->field_0x14b)
        b = false;
    ResetRef(&self->field_0x28);
    ResetRef(&self->field_0x30);
    self->field_0x28c = false;
    self->field_0x1bc = fn_7100ed77a0(g_unk_71726af0b0) != nullptr;
}
