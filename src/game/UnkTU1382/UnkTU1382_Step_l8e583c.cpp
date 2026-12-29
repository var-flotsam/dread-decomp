// Unit 1382: steps an animated set of values by `dt`. Each value moves from its start toward its target
// over its duration; the two vectors tell the object after every step (virtual slots 0x78 and 0x80), the
// colours (fn_71008c6b0c) and the numbers only while they still differ from their targets (slots 0x88
// to 0xa8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CDemolitionBlockLifeComponent.h"
#include "game/ColorLerp.h"
#include "game/UnkFade1D.h"
#include "types.h"

using base::math::CVector3D;

static inline bool Near(f32 a, f32 b) {
    return a - 1e-5f <= b && a + 1e-5f >= b;
}

// The same test with the two bounds compared in the other order (as the original does for the last
// component).
static inline bool NearW(f32 a, f32 b) {
    return a + 1e-5f >= b && a - 1e-5f <= b;
}

// The same test with both bounds taken first (as the original does for a vector's z).
static inline bool Within(f32 a, f32 b) {
    f32 lo = a - 1e-5f;
    f32 hi = a + 1e-5f;
    return hi >= b && lo <= b;
}

// How far along the duration the elapsed time is, at most all the way.
static inline f32 Progress(f32 elapsed, f32 duration) {
    f32 t = elapsed / duration;
    return t > 1.0f ? 1.0f : t;
}

struct UnkTween3_l8e583c {
    CVector3D current;
    CVector3D start;
    CVector3D target;
    f32 duration;
    f32 elapsed;

    bool Done() const {
        return Near(current.x, target.x) && Near(current.y, target.y) && Within(current.z, target.z);
    }
    // The same asked the other way round (as the original does for the first one).
    bool Moving() const {
        return !Near(current.x, target.x) || !Near(current.y, target.y) || !Near(current.z, target.z);
    }
    void Step(f32 dt) {
        f32 t = elapsed + dt;
        elapsed = t;
        if (t < duration) {
            f32 k = Progress(t, duration);
            f32 dx = target.x - start.x;
            f32 dy = target.y - start.y;
            f32 dz = target.z - start.z;
            dx = k * dx;
            dy = k * dy;
            dz = k * dz;
            f32 x = start.x + dx;
            f32 y = start.y + dy;
            f32 z = start.z + dz;
            current.x = x;
            current.y = y;
            current.z = z;
        } else {
            current.x = target.x;
            current.y = target.y;
            current.z = target.z;
        }
    }
};

static inline bool Done(const ColorLerp& lerp) {
    return Near(lerp.current.x, lerp.target.x) && Near(lerp.current.y, lerp.target.y) &&
           Near(lerp.current.z, lerp.target.z) && NearW(lerp.current.w, lerp.target.w);
}

static inline bool Done(const UnkFade1D& fade) { return NearW(fade.current, fade.target); }

static inline f32 Step(UnkFade1D& fade, f32 dt) {
    f32 t = fade.elapsed + dt;
    fade.elapsed = t;
    if (t < fade.duration) {
        f32 k = Progress(t, fade.duration);
        return fade.start + k * (fade.target - fade.start);
    }
    return fade.target;
}

class UnkTweenSet_l8e583c {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();

    u8 pad_0x8[0x14];
    UnkTween3_l8e583c field_0x1c;
    UnkTween3_l8e583c field_0x48;
    ColorLerp field_0x74;
    ColorLerp field_0xac;
    UnkFade1D field_0xe4;
    UnkFade1D field_0xf8;
    UnkFade1D field_0x10c;
};
static_assert(__builtin_offsetof(UnkTweenSet_l8e583c, field_0x74) == 0x74, "layout");
static_assert(__builtin_offsetof(UnkTweenSet_l8e583c, field_0x10c) == 0x10c, "layout");

void fn_71008e583c(UnkTweenSet_l8e583c* self, f32 dt) {
    if (self->field_0x1c.Moving())
        self->field_0x1c.Step(dt);
    self->vf_0x78();
    if (!self->field_0x48.Done())
        self->field_0x48.Step(dt);
    self->vf_0x80();
    if (!Done(self->field_0x74)) {
        fn_71008c6b0c(reinterpret_cast<UnkColorLerp_A4_b75*>(&self->field_0x74), dt);
        self->vf_0x88();
    }
    if (!Done(self->field_0xac)) {
        fn_71008c6b0c(reinterpret_cast<UnkColorLerp_A4_b75*>(&self->field_0xac), dt);
        self->vf_0x90();
    }
    if (!Done(self->field_0xe4)) {
        self->field_0xe4.current = Step(self->field_0xe4, dt);
        self->vf_0x98();
    }
    if (!Done(self->field_0xf8)) {
        self->field_0xf8.current = Step(self->field_0xf8, dt);
        self->vf_0xa0();
    }
    if (!Done(self->field_0x10c)) {
        self->field_0x10c.current = Step(self->field_0x10c, dt);
        self->vf_0xa8();
    }
}
