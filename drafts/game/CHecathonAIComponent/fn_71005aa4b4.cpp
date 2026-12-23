// CHecathonAIComponent's unit (tools/tu_map.py unit 865): the update. After the base update it turns the
// owner to face along its blend vector while the turn timer runs, then runs the attack's timers (restart
// delays, the fade values written into the animation's property bag, the ramp of the first state value)
// and shoots a ray probe through the FX child when it is armed. Names and layouts are placeholders.
#include <math.h>
#include <stdlib.h>

#include "../../../src/game_s7/PropertyBagS7.h"
#include "base/math/Matrix44.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/CHecathonPlanktonFXComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

struct UnkRefl_fn_71005aad7c;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71005aad7c>(void*);
struct UnkPlanktonFX_A3_b71;

extern char g_unk_71726e91a8[] __attribute__((visibility("hidden")));
extern char g_unk_71726e91b0[] __attribute__((visibility("hidden")));
extern char g_unk_71726e91b8[] __attribute__((visibility("hidden")));

struct UnkHecathonAI_l5aa4b4;
void fn_71005ab080(UnkHecathonAI_l5aa4b4* self, bool flag);
void fn_71005ab414(UnkHecathonAI_l5aa4b4* self, bool flag);
void fn_71005a9eac(UnkHecathonAI_l5aa4b4* self);
void fn_71005aae70(UnkHecathonAI_l5aa4b4* self, bool flag, f32 dt);
bool fn_71005ab190(UnkHecathonAI_l5aa4b4* self);

struct UnkHecathonFX_l5aa4b4 {
    u8 pad_0x0[0x1284];
    f32 field_0x1284;
    u8 pad_0x1288;
    bool field_0x1289;
    bool field_0x128a;
};

void fn_7100c66c60(const base::math::Vector3* pos, const base::math::Vector3* right, const base::math::Vector3* down, u32 mask, void* shape, int count,
                   f32 a, f32 b, f32 c, f32 d);
void fn_7100808598(UnkHecathonFX_l5aa4b4* fx, void* shape, const base::math::Vector3* from, bool flag, f32 value);

struct UnkHecathonActor_l5aa4b4;
struct UnkHecathonActorVt_l5aa4b4 {
    void* pad_0x0[27];
    void (*SetAngle)(UnkHecathonActor_l5aa4b4* self, const base::math::Vector3* angle, bool flag);  // 0xd8
};

struct UnkHecathonActor_l5aa4b4 {
    UnkHecathonActorVt_l5aa4b4* vt;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkHecathonActor_l5aa4b4, xform) == 0x38, "layout");

struct UnkHecathonState_l5aa4b4 {  // at 0x146cc
    f32 field_0x0;
    u8 pad_0x4[0x98 - 0x4];
    f32 field_0x98;
    f32 field_0x9c;
    f32 field_0xa0;
    f32 field_0xa4;
    f32 field_0xa8;
    f32 field_0xac;
    f32 field_0xb0;
    f32 field_0xb4;
    f32 field_0xb8;
    f32 field_0xbc;
    f32 field_0xc0;
    u8 pad_0xc4[0xd8 - 0xc4];
    f32 field_0xd8;
    f32 field_0xdc;
    f32 field_0xe0;
    f32 field_0xe4;
    f32 field_0xe8;
    f32 field_0xec;
    f32 field_0xf0;
    f32 field_0xf4;
    f32 field_0xf8;
    bool field_0xfc;
    bool field_0xfd;
    bool field_0xfe;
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
    UnkHecathonState_l5aa4b4 st;  // 0x146cc
};
static_assert(__builtin_offsetof(UnkHecathonAI_l5aa4b4, st) == 0x146cc, "layout");

static inline f32 Random_l5aa4b4() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange_l5aa4b4(f32 lo, f32 hi) {
    f32 r = Random_l5aa4b4();
    return lo + (hi - lo) * r;
}

template <class T>
static inline T Tunable_l5aa4b4(u32 offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(&g_tunable_char_class_hecatho_ai_component) + offset);
}

static inline UnkHecathonFX_l5aa4b4* FindFx_l5aa4b4(UnkHecathonAI_l5aa4b4* self) {
    return reinterpret_cast<UnkHecathonFX_l5aa4b4*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71005aad7c>(*reinterpret_cast<void**>(
            reinterpret_cast<char*>(self) + 0x18)));
}

static inline void SetBag_l5aa4b4(UnkAnimationComponent* anim, const char* key, f32 value) {
    fn_710033187c(reinterpret_cast<PropertyBag*>(anim->field_0x80),
                  *reinterpret_cast<const base::global::CStrId*>(key), value);
}

static inline void SetBagFour_l5aa4b4(UnkAnimationComponent* anim, f32 value) {
    SetBag_l5aa4b4(anim, g_unk_71726e91b8, value);
    SetBag_l5aa4b4(anim, g_unk_71726e91b8 + 8, value);
    SetBag_l5aa4b4(anim, g_unk_71726e91b8 + 0x10, value);
    SetBag_l5aa4b4(anim, g_unk_71726e91b8 + 0x18, value);
}

// Ends the current phase: both delays are drawn again from the tunable's ranges.
static inline void Redraw_l5aa4b4(UnkHecathonState_l5aa4b4& st) {
    st.field_0x100 = false;
    st.field_0xa8 = RandomRange_l5aa4b4(Tunable_l5aa4b4<f32>(0x34), Tunable_l5aa4b4<f32>(0x38));
    st.field_0x9c = Tunable_l5aa4b4<f32>(0x28);
    st.field_0xac = RandomRange_l5aa4b4(Tunable_l5aa4b4<f32>(0x3c), Tunable_l5aa4b4<f32>(0x40));
    st.field_0xa4 = Tunable_l5aa4b4<f32>(0x30);
}

void fn_71005aa4b4(UnkHecathonAI_l5aa4b4* self, f32 dt) {
    u8 shape[0x120];
    UnkHecathonState_l5aa4b4& st = self->st;
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    if (st.field_0xfd) {
        st.field_0xb8 += dt;
        if (!(st.field_0xb8 >= st.field_0xb4)) {
            base::math::Vector3 angle = self->owner->xform.GetAngle();
            const base::math::Matrix44& m = self->owner->xform.GetMatrix();
            f32 t = st.field_0xb8 / st.field_0xb4;
            f32 x;
            f32 y;
            if (t >= 1.0f) {
                x = st.field_0xbc;
                y = st.field_0xc0;
            } else {
                f32 u = 1.0f - t;
                y = u * m.m[6] + t * st.field_0xc0;
                x = u * m.m[2] + t * st.field_0xbc;
            }
            f32 keep = angle.y;
            angle.z = 0.0f;
            f32 r = atan2f(y, x);
            f32 flipped = r + 3.14159274f;
            angle.x = keep > 0.0f ? -r : flipped;
            self->owner->vt->SetAngle(self->owner, &angle, true);
            (void)self->owner->xform.GetAngle();
        } else {
            st.field_0xb8 = 0.0f;
            st.field_0xfd = false;
        }
    }

    UnkAnimationComponent* anim = self->owner->animation;
    UnkHecathonFX_l5aa4b4* fx = FindFx_l5aa4b4(self);
    bool* armed = &fx->field_0x1289;
    if (fx && armed[0]) {
        if ((st.field_0xfc || st.field_0x100) && armed[1]) {
            UnkHecathonFX_l5aa4b4* fx2 = FindFx_l5aa4b4(self);
            fx2->field_0x128a = true;
            fn_7100d62b04(shape);
            base::math::Vector3 pos = self->owner->xform.GetTranslation();
            base::math::Vector3 right(1.0f, 0.0f, 0.0f);
            base::math::Vector3 down(-0.0f, -1.0f, -0.0f);
            fn_7100c66c60(&pos, &right, &down, 0x8040b, shape, 20, -2.7f, 0.04363323f, 1600.0f, 200.0f);
            f32 height = self->owner->xform.m[1][3];
            f32 value = fx2->field_0x1284;
            base::math::Vector3 from(self->owner->xform.m[0][3], height + 200.0f, 0.0f);
            fn_7100808598(fx2, shape, &from, true, value);
            fn_7100d62bd8(shape);
        }
    } else {
        armed[1] = false;
        if (st.field_0xfc) {
            if (st.field_0x100) {
                if (fn_710117b348(anim, fn_7100c50d58())) {
                    Redraw_l5aa4b4(st);
                } else {
                    st.field_0xa8 -= dt;
                    if (st.field_0xa8 > 0.0f) {
                        fn_71005aae70(self, false, dt);
                    } else {
                        armed[1] = true;
                        Redraw_l5aa4b4(st);
                        fn_710080c5d4(reinterpret_cast<UnkPlanktonFX_A3_b71*>(FindFx_l5aa4b4(self)),
                                      Tunable_l5aa4b4<f32>(0x28));
                        fn_71005ab080(self, false);
                    }
                }
            } else {
                st.field_0xac -= dt;
                if (!fn_710117b348(anim, fn_7100c50d58()) && !(st.field_0xac > 0.0f) && fn_71005ab190(self) &&
                    !st.field_0x103) {
                    st.field_0x103 = true;
                    fn_71005ab414(self, false);
                }
            }
        } else {
            bool reset = false;
            if (fn_710117b348(anim, fn_7100c50d58())) {
                if (st.field_0x98 > 1.0f)
                    st.field_0x100 = true;
                else {
                    st.field_0x98 = 0.0f;
                    reset = true;
                }
            } else {
                st.field_0x98 -= dt;
                if (st.field_0x98 > 0.0f) {
                    if (st.field_0x100)
                        fn_71005aae70(self, false, dt);
                } else {
                    armed[1] = true;
                    reset = true;
                }
            }
            if (reset) {
                Redraw_l5aa4b4(st);
                fn_710080c5d4(reinterpret_cast<UnkPlanktonFX_A3_b71*>(FindFx_l5aa4b4(self)),
                              Tunable_l5aa4b4<f32>(0x28));
                fn_71005ab080(self, false);
                fn_71005a9eac(self);
            }
        }
        if (st.field_0x103) {
            st.field_0xf4 += dt;
            if (!(st.field_0xf4 < st.field_0xf8)) {
                st.field_0x103 = false;
                st.field_0xf4 = 0.0f;
                st.field_0x100 = true;
                st.field_0xa0 = Tunable_l5aa4b4<f32>(0x2c);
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

    if (st.field_0xdc < st.field_0xd8) {
        st.field_0xe4 += dt;
        f32 v = st.field_0xd8;
        if (st.field_0xe4 < st.field_0xe0)
            v = st.field_0xe4 / st.field_0xe0;
        else
            st.field_0xe4 = st.field_0xe0;
        st.field_0xdc = v;
        SetBag_l5aa4b4(anim, g_unk_71726e91a8, v);
        SetBag_l5aa4b4(anim, g_unk_71726e91b0, st.field_0xdc);
    } else if (st.field_0xdc > st.field_0xd8) {
        st.field_0xe4 -= dt;
        f32 v = st.field_0xd8;
        if (st.field_0xe4 > 0.0f)
            v = st.field_0xe4 / st.field_0xe0;
        else
            st.field_0xe4 = 0.0f;
        st.field_0xdc = v;
        SetBag_l5aa4b4(anim, g_unk_71726e91a8, v);
        SetBag_l5aa4b4(anim, g_unk_71726e91b0, st.field_0xdc);
    }

    if (st.field_0xa4 > 0.0f && !st.field_0x100) {
        st.field_0xa4 -= dt;
        if (st.field_0xa4 > 0.0f)
            SetBagFour_l5aa4b4(anim, st.field_0xa4 / Tunable_l5aa4b4<f32>(0x30));
        else
            st.field_0xa4 = 0.0f;
    }
    if (st.field_0xa0 > 0.0f && st.field_0x100) {
        if (!fn_710117b348(anim, fn_7100c50d58())) {
            st.field_0xa0 -= dt;
            if (st.field_0xa0 > 0.0f)
                SetBagFour_l5aa4b4(anim, 1.0f - st.field_0xa0 / Tunable_l5aa4b4<f32>(0x2c));
            else
                st.field_0xa0 = 0.0f;
        }
    }

    if (st.field_0xec < st.field_0xe8) {
        f32 total = st.field_0xe8;
        f32 end = st.field_0xf0;
        st.field_0xec += dt;
        f32 t = st.field_0xec / total;
        bool up = st.field_0xfe;
        f32 v;
        if (up) {
            if (t >= 1.0f)
                v = 1.0f;
            else if (t < 0.0f)
                v = end;
            else
                v = t + (1.0f - t) * end;
            st.field_0x0 = v;
        } else {
            if (t >= 1.0f)
                v = end;
            else if (t < 0.0f)
                v = 1.0f;
            else
                v = (1.0f - t) + t * end;
            if (st.field_0x0 < end)
                st.field_0x0 = v;
        }
        if (st.field_0xec >= total) {
            st.field_0x0 = up ? 1.0f : end;
            st.field_0xec = total;
        }
    }
}
