// CSluggerSpitAttack's unit: whether the aim query fn_71006c1c04 succeeds against the actor's target,
// aiming with the owner's angles (pitch mirrored when the target is behind).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CSluggerSpitAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSluggerRefCounted_l6c0e38 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    s32 ref_count;
};

// A counted reference; assigned by fn_71002a5d1c.
struct UnkSluggerHandle_l6c0e38 {
    UnkSluggerRefCounted_l6c0e38* ptr;

    UnkSluggerHandle_l6c0e38() : ptr(nullptr) {}
    UnkSluggerHandle_l6c0e38& operator=(const UnkSluggerHandle_l6c0e38& o) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&o));
        return *this;
    }
    ~UnkSluggerHandle_l6c0e38() {
        UnkSluggerRefCounted_l6c0e38* old = ptr;
        if (old && --old->ref_count == 0)
            old->Delete();
    }
};

struct UnkSluggerAimTrack_l6c0e38 {
    UnkSluggerHandle_l6c0e38 a;
    UnkSluggerHandle_l6c0e38 b;
    s32 field_0x10;
    u32 field_0x14[12];

    UnkSluggerAimTrack_l6c0e38() : field_0x10(-1) {
        for (int i = 0; i < 12; i++)
            field_0x14[i] = 0;
    }
    UnkSluggerAimTrack_l6c0e38& operator=(const UnkSluggerAimTrack_l6c0e38& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
            field_0x10 = o.field_0x10;
            for (int i = 0; i < 12; i++)
                field_0x14[i] = o.field_0x14[i];
        }
        return *this;
    }
};

struct UnkSluggerAim_l6c0e38;

struct UnkSluggerSpit_l6c1108 {
    void* vtable;
    UnkActor* actor;  // 0x8
};

static inline Transform* XformOf(UnkActor* actor) {
    return reinterpret_cast<Transform*>(actor->field_0x38);
}

struct UnkSpitAttack_b38;

bool fn_71006c1108(UnkSpitAttack_b38* attack) {
    UnkSluggerSpit_l6c1108* self = reinterpret_cast<UnkSluggerSpit_l6c1108*>(attack);
    if (!self->actor)
        return false;
    UnkActor* target = fn_7100d7c990(self->actor);
    if (!target)
        return false;

    base::math::Vector3 angles;
    bool ok = false;
    UnkSluggerAimTrack_l6c0e38 track;
    base::math::Vector3 p0(0.0f, 0.0f, 0.0f);
    base::math::Vector3 p1(0.0f, 0.0f, 0.0f);
    f32 f0 = -1.0f;
    f32 f1 = -1.0f;
    base::math::Vector3 p2(0.0f, 0.0f, 0.0f);
    f32 f2;

    UnkActor* owner = self->actor;
    f32 tx = target->field_0x44, ty = target->field_0x54, tz = target->field_0x64;
    f32 ox = owner->field_0x44, oy = owner->field_0x54, oz = owner->field_0x64;
    f32 dx = tx - ox;
    f32 dy = ty - oy;
    f32 dz = tz - oz;
    const base::math::Matrix44& m = XformOf(owner)->GetMatrix();
    f32 fx = m.m[2], fy = m.m[6], fz = m.m[10];
    f32 facing = dx * fx + dy * fy + dz * fz;

    angles = XformOf(self->actor)->GetAngle();
    if (facing < -0.001f)
        angles.y = -angles.y;

    fn_71006c1c04(reinterpret_cast<UnkSluggerAim_l6c0e38*>(self), true, &angles, &ok, &track, &p0, &p1, &f0, &f1,
                  &p2, &f2, false);
    return ok;
}
