// CHecathonAIComponent's unit (tools/tu_map.py unit 865): the update. After the base update it turns the
// owner to face along its blend vector while the turn timer runs, probes the ground with the plankton effect
// while that is on, else runs the timers that open and close it, then writes the fade values into the
// animation's property bag and ramps the first state value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <stdlib.h>

#include "../../../src/game_s7/PropertyBagS7.h"
#include "base/math/Matrix44.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/CHecathonAIComponent.h"
#include "game/CHecathonPlanktonFXComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::Vector3;

struct UnkPlanktonFX_A3_b71;

// The keys of the animation's fade values, reached PC-relative.
extern char g_unk_71726e91a8[] __attribute__((visibility("hidden")));
extern char g_unk_71726e91b0[] __attribute__((visibility("hidden")));
extern char g_unk_71726e91b8[] __attribute__((visibility("hidden")));

void fn_7100c66c60(const Vector3* center, const Vector3* axisA, const Vector3* axisB, u32 flags,
                   f32 startAngle, f32 step, f32 radius, f32 offset, UnkTileOutlines* out,
                   u32 count);

struct UnkHecathonAI_l5aa4b4;

// The plankton effect.
struct UnkHecathonFX_l5aa4b4 {
    void** vtable;
    u8 pad_0x8[0x1284 - 0x8];
    f32 field_0x1284;
    u8 pad_0x1288;
    bool on;     // 0x1289
    bool probe;  // 0x128a, whether it is to probe
};
static_assert(__builtin_offsetof(UnkHecathonFX_l5aa4b4, probe) == 0x128a, "layout");

UnkHecathonFX_l5aa4b4* fn_71005aad7c(void* owner);  // refl_FindTyped of "HECATHONPLANKTONFX"

struct UnkHecathonOutlines_l5aa4b4 {
    u8 data[0x120];

    UnkHecathonOutlines_l5aa4b4() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    ~UnkHecathonOutlines_l5aa4b4() { fn_7100d62bd8(this); }
};

struct UnkPlanktonFX_l808234;
struct UnkPlanktonPolygons_l808598;
void fn_7100808598(UnkPlanktonFX_l808234* self, UnkPlanktonPolygons_l808598* polygons,
                   const base::math::CVector3D* position, bool instant, f32 t);

struct UnkHecathonActor_l5aa4b4;
struct UnkHecathonActorVt_l5aa4b4 {
    void* pad_0x0[27];
    void (*SetAngle)(UnkHecathonActor_l5aa4b4* self, const Vector3* angle, bool flag);  // 0xd8
};

struct UnkHecathonActor_l5aa4b4 {
    UnkHecathonActorVt_l5aa4b4* vt;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkHecathonActor_l5aa4b4, xform) == 0x38, "layout");

struct UnkHecathonState_l5aa4b4 {
    f32 field_0x0;
    u8 pad_0x4[0x98 - 0x4];
    f32 field_0x98;
    f32 field_0x9c;
    f32 field_0xa0;
    f32 field_0xa4;
    f32 field_0xa8;
    f32 field_0xac;
    f32 field_0xb0;
    f32 turn_time;     // 0xb4
    f32 turn_elapsed;  // 0xb8
    f32 turn_x;        // 0xbc
    f32 turn_y;        // 0xc0
    u8 pad_0xc4[0xd8 - 0xc4];
    f32 fade_target;   // 0xd8
    f32 fade;          // 0xdc
    f32 fade_time;     // 0xe0
    f32 fade_elapsed;  // 0xe4
    f32 ramp_time;     // 0xe8
    f32 ramp_elapsed;  // 0xec
    f32 ramp_end;      // 0xf0
    f32 field_0xf4;
    f32 field_0xf8;
    bool field_0xfc;
    bool turning;  // 0xfd
    u8 ramp_up;    // 0xfe, 0 when the ramp goes down
    u8 pad_0xff;
    bool field_0x100;
    bool field_0x101;
    u8 pad_0x102;
    bool field_0x103;
};

struct UnkHecathonAI_l5aa4b4 {
    u8 pad_0x0[0x18];
    void* field_0x18;
    u8 pad_0x20[0x10];
    UnkHecathonActor_l5aa4b4* owner;  // 0x30
    u8 pad_0x38[0x146cc - 0x38];
    UnkHecathonState_l5aa4b4 state;  // 0x146cc
};
static_assert(__builtin_offsetof(UnkHecathonAI_l5aa4b4, state) == 0x146cc, "layout");

// The component's tunable, as far as the update reads it.
struct UnkHecathonTunable_l5aa4b4 {
    u8 pad_0x0[0x28];
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
};

static inline const UnkHecathonTunable_l5aa4b4& Tunable() {
    return reinterpret_cast<const UnkHecathonTunable_l5aa4b4&>(g_tunable_char_class_hecatho_ai_component);
}

static inline UnkHecathonAI_b60* AsAI(UnkHecathonAI_l5aa4b4* self) {
    return reinterpret_cast<UnkHecathonAI_b60*>(self);
}

static inline f32 Random() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 r = Random();
    return lo + (hi - lo) * r;
}

static inline UnkHecathonFX_l5aa4b4* FindFx(UnkHecathonAI_l5aa4b4* self) {
    return fn_71005aad7c(self->field_0x18);
}

static inline void SetBag(UnkAnimationComponent* animation, const char* key, f32 value) {
    fn_710033187c(reinterpret_cast<PropertyBag*>(animation->field_0x80),
                  *reinterpret_cast<const base::global::CStrId*>(key), value);
}

static inline void SetBagFour(UnkAnimationComponent* animation, f32 value) {
    SetBag(animation, g_unk_71726e91b8, value);
    SetBag(animation, g_unk_71726e91b8 + 8, value);
    SetBag(animation, g_unk_71726e91b8 + 0x10, value);
    SetBag(animation, g_unk_71726e91b8 + 0x18, value);
}

static inline void SetFade(UnkAnimationComponent* animation, UnkHecathonState_l5aa4b4& st, f32 value) {
    st.fade = value;
    SetBag(animation, g_unk_71726e91a8, value);
    SetBag(animation, g_unk_71726e91b0, st.fade);
}

static inline bool IsStopping(UnkAnimationComponent* animation) {
    return fn_710117b348(animation, fn_7100c50d58());
}

// Closes the effect: both delays are drawn again from the tunable's ranges.
static inline void Redraw(UnkHecathonState_l5aa4b4& st) {
    st.field_0x100 = false;
    st.field_0xa8 = RandomRange(Tunable().field_0x34, Tunable().field_0x38);
    st.field_0x9c = Tunable().field_0x28;
    st.field_0xac = RandomRange(Tunable().field_0x3c, Tunable().field_0x40);
    st.field_0xa4 = Tunable().field_0x30;
}

static inline void Restart(UnkHecathonAI_l5aa4b4* self) {
    Redraw(self->state);
    fn_710080c5d4(reinterpret_cast<UnkPlanktonFX_A3_b71*>(FindFx(self)), Tunable().field_0x28);
    fn_71005ab080(AsAI(self), false);
}

// Has the effect probe a half circle of 1600 units below the owner.
static inline void Probe(UnkHecathonAI_l5aa4b4* self) {
    UnkHecathonFX_l5aa4b4* fx = FindFx(self);
    fx->probe = true;
    UnkHecathonOutlines_l5aa4b4 shape;
    Vector3 center = self->owner->xform.GetTranslation();
    Vector3 right(1.0f, 0.0f, 0.0f);
    Vector3 down(-0.0f, -1.0f, -0.0f);
    fn_7100c66c60(&center, &right, &down, 0x8040b, -2.7f, 0.04363323f, 1600.0f, 200.0f,
                  reinterpret_cast<UnkTileOutlines*>(&shape), 20);
    Vector3 position = self->owner->xform.GetTranslation();
    f32 value = fx->field_0x1284;
    Vector3 from(position.x, position.y + 200.0f, 0.0f);
    fn_7100808598(reinterpret_cast<UnkPlanktonFX_l808234*>(fx), reinterpret_cast<UnkPlanktonPolygons_l808598*>(&shape),
                  reinterpret_cast<const base::math::CVector3D*>(&from), true, value);
}

// Whether the effect is on; one that is not stops probing (the original writes through a missing one too).
static inline bool IsOn(UnkHecathonFX_l5aa4b4* fx) {
    bool on = false;
    if (fx) {
        on = fx->on;
        if (!on)
            fx->probe = false;
    } else {
        fx->probe = false;
    }
    return on;
}

void fn_71005aa4b4(UnkHecathonAI_l5aa4b4* self, f32 dt) {
    UnkHecathonState_l5aa4b4& st = self->state;
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    if (st.turning) {
        st.turn_elapsed += dt;
        if (st.turn_elapsed >= st.turn_time) {
            st.turn_elapsed = 0.0f;
            st.turning = false;
        } else {
            // Face along the blend of the owner's forward axis and the turn's direction.
            Vector3 angle = self->owner->xform.GetAngle();
            const base::math::Matrix44& m = self->owner->xform.GetMatrix();
            f32 t = st.turn_elapsed / st.turn_time;
            f32 x;
            f32 y;
            if (t >= 1.0f) {
                x = st.turn_x;
                y = st.turn_y;
            } else {
                f32 forward_y = m.m[6];
                f32 forward_x = m.m[2];
                f32 from_x = (1.0f - t) * forward_x;
                f32 from_y = (1.0f - t) * forward_y;
                f32 to_x = t * st.turn_x;
                f32 to_y = t * st.turn_y;
                x = from_x + to_x;
                y = from_y + to_y;
            }
            f32 side = angle.y;
            angle.z = 0.0f;
            f32 heading = atan2f(y, x);
            f32 flipped = heading + 3.14159274f;
            angle.x = side > 0.0f ? -heading : flipped;
            self->owner->vt->SetAngle(self->owner, &angle, true);
            (void)self->owner->xform.GetAngle();
        }
    }

    UnkAnimationComponent* animation = self->owner->animation;
    UnkHecathonFX_l5aa4b4* fx = FindFx(self);
    if (IsOn(fx)) {
        if ((st.field_0xfc || st.field_0x100) && fx->probe)
            Probe(self);
    } else {
        if (st.field_0xfc) {
            if (st.field_0x100) {
                if (IsStopping(animation)) {
                    Redraw(st);
                } else {
                    st.field_0xa8 -= dt;
                    if (st.field_0xa8 <= 0.0f) {
                        fx->probe = true;
                        Restart(self);
                    } else {
                        fn_71005aae70(AsAI(self), dt, false);
                    }
                }
            } else {
                st.field_0xac -= dt;
                if (!IsStopping(animation) && st.field_0xac <= 0.0f && fn_71005ab190(AsAI(self)) && !st.field_0x103) {
                    st.field_0x103 = true;
                    fn_71005ab414(AsAI(self), false);
                }
            }
        } else {
            bool restart = false;
            if (IsStopping(animation)) {
                if (st.field_0x98 <= 1.0f) {
                    st.field_0x98 = 0.0f;
                    restart = true;
                } else {
                    st.field_0x100 = true;
                }
            } else {
                st.field_0x98 -= dt;
                if (st.field_0x98 <= 0.0f) {
                    fx->probe = true;
                    restart = true;
                } else if (st.field_0x100) {
                    fn_71005aae70(AsAI(self), dt, false);
                }
            }
            if (restart) {
                Restart(self);
                fn_71005a9eac(AsAI(self));
            }
        }
        if (st.field_0x103) {
            st.field_0xf4 += dt;
            if (st.field_0xf4 >= st.field_0xf8) {
                st.field_0x103 = false;
                st.field_0xf4 = 0.0f;
                st.field_0x100 = true;
                st.field_0xa0 = Tunable().field_0x2c;
            }
        }
    }

    if (st.field_0xb0 > 0.0f) {
        st.field_0xb0 -= dt;
        if (st.field_0xb0 < 0.0f) {
            st.field_0xb0 = 0.0f;
            st.field_0x101 = true;
        }
    }

    if (st.fade < st.fade_target) {
        st.fade_elapsed += dt;
        f32 value = st.fade_target;
        if (st.fade_elapsed >= st.fade_time)
            st.fade_elapsed = st.fade_time;
        else
            value = st.fade_elapsed / st.fade_time;
        SetFade(animation, st, value);
    } else if (st.fade > st.fade_target) {
        st.fade_elapsed -= dt;
        f32 value = st.fade_target;
        if (st.fade_elapsed <= 0.0f)
            st.fade_elapsed = 0.0f;
        else
            value = st.fade_elapsed / st.fade_time;
        SetFade(animation, st, value);
    }

    if (st.field_0xa4 > 0.0f && !st.field_0x100) {
        st.field_0xa4 -= dt;
        if (st.field_0xa4 <= 0.0f)
            st.field_0xa4 = 0.0f;
        else
            SetBagFour(animation, st.field_0xa4 / Tunable().field_0x30);
    }
    if (st.field_0xa0 > 0.0f && st.field_0x100 && !IsStopping(animation)) {
        st.field_0xa0 -= dt;
        if (st.field_0xa0 <= 0.0f)
            st.field_0xa0 = 0.0f;
        else
            SetBagFour(animation, 1.0f - st.field_0xa0 / Tunable().field_0x2c);
    }

    if (st.ramp_elapsed < st.ramp_time) {
        f32 total = st.ramp_time;
        st.ramp_elapsed += dt;
        f32 t = st.ramp_elapsed / total;
        f32 end = st.ramp_end;
        u8 up = st.ramp_up;
        f32 value;
        if (up != 0) {
            if (t >= 1.0f)
                value = 1.0f;
            else if (t < 0.0f)
                value = end;
            else
                value = t + (1.0f - t) * end;
            st.field_0x0 = value;
        } else {
            if (t >= 1.0f)
                value = end;
            else if (t < 0.0f)
                value = 1.0f;
            else
                value = (1.0f - t) + t * end;
            if (st.field_0x0 < end)
                st.field_0x0 = value;
        }
        if (st.ramp_elapsed >= total) {
            st.field_0x0 = up == 0 ? end : 1.0f;
            st.ramp_elapsed = total;
        }
    }
}
