// Unit 1118 (no name hint): the step of the large AI object. While the followed object is active (and the
// owner's character class does not ignore following a path) it eases its speed, picks a direction from the
// target and the movement limits; then it marks the owner's movement as near its path and, in mode 3, sends
// the owner's effect sink a kind-3 parameter block. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1118.h"
#include "game/UnkTU1124.h"
#include "game/UnkTU53.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

const base::reflection::CClass* fn_7100d0a348();  // CCharClassIgnoreFollowPathSpeedInterpolationTrack::refl_GetClass
bool fn_71006fd70c(struct UnkTU1118_l6fceb4* self);
bool fn_71006fda48(struct UnkTU1118_l6fceb4* self);
void fn_71006fdd9c(struct UnkTU1118_l6fceb4* self);

template <class T>
struct UnkOpt_l6fceb4 {
    T value;
    bool has;
};

// A path segment: the followed object and the segments below it answer the same slots.
struct UnkSeg_l6fceb4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* vf_0x18();
    virtual bool vf_0x20();
    virtual s32 vf_0x28();
    virtual UnkSeg_l6fceb4* vf_0x30(s32 index);
};

struct UnkSinkObject_l6fceb4 {
    void** vtable;
    base::math::CVector3D vf_0x370() { return reinterpret_cast<base::math::CVector3D (*)(UnkSinkObject_l6fceb4*)>(vtable[0x370 / 8])(this); }
};

struct UnkMover_l6fceb4 {
    u8 pad_0x0[0x1f0];
    bool near_path;  // 0x1f0
};

struct UnkMoverLimits_l6fceb4 {
    u8 pad_0x0[0x58];
    s32 mode;  // 0x58
    f32 field_0x5c;
    f32 field_0x60;
};

struct UnkAIFlags_l6fceb4 {
    u8 pad_0x0[0x1794];
    bool fast;  // 0x1794
};

// The block sent to the effect sink (vtable g_unk_7101a2e208, kind 3).
struct UnkSinkParams_l6fceb4 {
    void** vtable;
    UnkOpt_l6fceb4<u32> field_0x8;
    UnkOpt_l6fceb4<u32> field_0x10;
    UnkOpt_l6fceb4<CVector3D> field_0x18;
    UnkOpt_l6fceb4<CVector3D> dir;  // 0x28
    u32 kind;                       // 0x38
    u8 field_0x3c;
    bool field_0x3d;
};

struct UnkTU1118_l6fceb4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;   // 0x30
    CVector3D target;  // 0x38
    CVector3D dir;     // 0x44
    f32 speed;         // 0x50
    u8 pad_0x54[0x14];
    UnkMoverLimits_l6fceb4* limits;  // 0x68
    u8 pad_0x70[0xac - 0x70];
    s32 field_0xac;
    s32 field_0xb0;
    u8 pad_0xb4[0xc0 - 0xb4];
    f32 field_0xc0;
    f32 field_0xc4;
    bool field_0xc8;
    u8 pad_0xc9[0xd4 - 0xc9];
    f32 field_0xd4;
    f32 field_0xd8;
    u8 pad_0xdc[0xec - 0xdc];
    CVector3D field_0xec;
    f32 field_0xf8;
    u8 pad_0xfc[0x108 - 0xfc];
    UnkOpt_l6fceb4<CVector3D> field_0x108;  // 0x108
    UnkOpt_l6fceb4<f32> field_0x118;  // 0x118
    u8 pad_0x120[0x138 - 0x120];
    UnkSeg_l6fceb4* followed;  // 0x138
    bool has_followed;         // 0x140
    u8 pad_0x141[0x15c - 0x141];
    UnkOpt_l6fceb4<f32> field_0x15c;  // 0x15c
    UnkOpt_l6fceb4<s32> mode;    // 0x164
    UnkOpt_l6fceb4<f32> limit_a;  // 0x16c
    UnkOpt_l6fceb4<f32> limit_b;  // 0x174
    u8 pad_0x17c[0x193 - 0x17c];
    bool field_0x193;
    bool field_0x194;
    u8 pad_0x195[0x201 - 0x195];
    bool field_0x201;
    bool field_0x202;
    u8 pad_0x203[2];
    bool field_0x205;
    bool field_0x206;
    u8 pad_0x207[0x210 - 0x207];
    bool field_0x210;
    u8 pad_0x211[0x218 - 0x211];
    UnkSeg_l6fceb4 segment;  // 0x218
    u8 pad_0x220[0x12ca0 - 0x220];
    f32 field_0x12ca0;
};
static_assert(__builtin_offsetof(UnkTU1118_l6fceb4, field_0x118) == 0x118, "layout");
static_assert(__builtin_offsetof(UnkTU1118_l6fceb4, followed) == 0x138, "layout");
static_assert(__builtin_offsetof(UnkTU1118_l6fceb4, mode) == 0x164, "layout");
static_assert(__builtin_offsetof(UnkTU1118_l6fceb4, segment) == 0x218, "layout");
static_assert(__builtin_offsetof(UnkTU1118_l6fceb4, field_0x12ca0) == 0x12ca0, "layout");

static inline CVector3D OwnerPosition(UnkActor* owner) {
    f32 px = owner->field_0x44;
    f32 py = owner->field_0x54;
    f32 pz = owner->field_0x64;
    CVector3D pos = {px, py, pz};
    return pos;
}

void fn_71006fceb4(UnkTU1118_l6fceb4* self, f32 dt) {
    fn_71007038c0(reinterpret_cast<UnkTU1123_b257c*>(self));
    UnkSeg_l6fceb4* followed = self->has_followed ? self->followed : nullptr;
    self->field_0x12ca0 = 3.4028235e38f;
    bool settled = fn_71006fd70c(self);

    bool following = false;
    UnkAnimationComponent* anim = nullptr;
    if (followed) {
        anim = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
        if (followed->vf_0x20() && !(anim && fn_710117b348(anim, fn_7100d0a858())))
            following = true;
    }

    if (!following) {
        CVector3D pos = OwnerPosition(self->owner);
        self->target = pos;
    } else {
        if (self->field_0xac < 0 && !self->field_0x210) {
            UnkSeg_l6fceb4* active = nullptr;
            if (self->has_followed && self->followed)
                active = self->followed->vf_0x20() ? self->followed : nullptr;
            fn_71006fc7c4(reinterpret_cast<UnkAIState_l6fe894*>(self), reinterpret_cast<UnkReadyObject_l6fe894*>(active));
        }
        if (!self->field_0xc8 && fn_71006fda48(self)) {
            self->field_0xf8 = 0;
            fn_71006fdba4(reinterpret_cast<UnkTU1118Resettable*>(self));
        } else {
            if (self->field_0x118.has) {
                f32 cur = self->field_0xf8;
                f32 goal = self->field_0x118.value;
                f32 out = cur;
                if (cur + 0.0009765f < goal || cur - 0.0009765f > goal) {
                    if (anim && fn_710117b348(anim, fn_7100d0a348())) {
                        out = goal;
                        self->field_0xf8 = goal;
                    } else {
                        f32 rate = self->field_0x15c.has ? self->field_0x15c.value : 1.0f;
                        UnkAIFlags_l6fceb4* ai = static_cast<UnkAIFlags_l6fceb4*>(self->owner->field_0x240);
                        if (ai && ai->fast)
                            rate *= 4.0f;
                        f32 sign = cur > goal ? -1.0f : 1.0f;
                        out = cur + rate * (sign * dt);
                        self->field_0xf8 = out;
                        if (sign > 0 ? out > goal : out < goal) {
                            out = goal;
                            self->field_0xf8 = goal;
                        }
                    }
                }
                self->speed = out;
            }
            if (!settled)
                fn_71006fdd9c(self);

            CVector2D pos;
            {
                CVector3D owner_pos = OwnerPosition(self->owner);
                fn_710007b430(&pos, &owner_pos);
            }
            self->target.x = self->field_0xc0;
            self->target.y = self->field_0xc4;
            self->target.z = 0;
            bool flat = self->field_0x202 && self->field_0x201;
            CVector3D want;
            if (self->field_0x108.has) {
                want = self->field_0x108.value;
            } else {
                want.x = 0;
                want.y = 0;
                want.z = 0;
            }
            const f32 eps = 0.0009765f;
            bool given = (want.x + eps < 0 || want.x - eps > 0) || (want.y + eps < 0 || want.y - eps > 0) ||
                         (want.z + eps < 0 || want.z - eps > 0);
            if (given) {
                self->dir = want;
            } else {
                UnkMover_l6fceb4* mover = static_cast<UnkMover_l6fceb4*>(self->owner->field_0x1f0);
                const f32* rest_dir = reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(mover) + 0x58);
                self->dir.x = rest_dir[0];
                self->dir.y = rest_dir[1];
                self->dir.z = rest_dir[2];
                if (flat) {
                    f32 dx = self->field_0xc0 - pos.x;
                    f32 dy = self->field_0xc4 - pos.y;
                    self->dir.z = 0;
                    self->dir.x = dx;
                    self->dir.y = dy;
                    f32 len = sqrtf(dx * dx + dy * dy + 0.0f);
                    f32 inv = 1.0f / (len + 0.0001f);
                    self->dir.x = self->dir.x * inv;
                    self->dir.y = inv * self->dir.y;
                    self->dir.z = self->dir.z * inv;
                } else if (pos.x < self->field_0xc0) {
                    self->dir.x = 1.0f;
                    self->dir.y = 0.0f;
                    self->dir.z = 0.0f;
                } else if (pos.x > self->field_0xc0) {
                    self->dir.x = -1.0f;
                    self->dir.y = 0.0f;
                    self->dir.z = 0.0f;
                }
            }
            if (self->limits) {
                const s32* mode_src = self->mode.has ? &self->mode.value : &self->limits->mode;
                s32 mode = *mode_src;
                if (mode) {
                    f32 d = self->field_0xc4 - pos.y;
                    f32 v = mode != 2 ? d : -d;
                    if (mode == 3)
                        v = fabsf(d);
                    if (mode == 4)
                        v = -fabsf(d);
                    const f32* a_src = self->limit_a.has ? &self->limit_a.value : &self->limits->field_0x5c;
                    f32 a = *a_src;
                    const f32* b_src = self->limit_b.has ? &self->limit_b.value : &self->limits->field_0x60;
                    f32 b = *b_src;
                    f32 clamped = v >= a ? a : v;
                    clamped = clamped > -a ? clamped : -a;
                    self->dir.y = b * (clamped / a);
                    f32 len = sqrtf(self->dir.x * self->dir.x + self->dir.y * self->dir.y + self->dir.z * self->dir.z);
                    f32 inv = 1.0f / (len + 0.0001f);
                    self->dir.x = self->dir.x * inv;
                    self->dir.y = inv * self->dir.y;
                    self->dir.z = inv * self->dir.z;
                }
            }
        }
    }

    UnkMover_l6fceb4* mover = static_cast<UnkMover_l6fceb4*>(self->owner->field_0x1f0);
    if (mover) {
        if (self->field_0x194 && self->field_0x193 && self->field_0xac >= 0 && self->field_0xb0 >= 0) {
            CVector3D owner_pos = OwnerPosition(self->owner);
            UnkSeg_l6fceb4* f = self->followed;
            UnkSeg_l6fceb4* active = f->vf_0x20() ? f : nullptr;
            s32 index = self->field_0xb0;
            UnkSeg_l6fceb4* seg;
            if (index >= 0) {
                active->vf_0x20();
                active->vf_0x28();
                active->vf_0x28();
                seg = active->vf_0x30(0);
                seg->vf_0x28();
                seg = seg->vf_0x30(index);
            } else {
                index += self->segment.vf_0x28();
                self->segment.vf_0x28();
                seg = self->segment.vf_0x30(index);
            }
            const CVector3D* p = seg->vf_0x18();
            CVector3D from = {p->x, p->y, owner_pos.z};
            CVector3D to = {self->field_0xd4, self->field_0xd8, owner_pos.z};
            f32 miss = fn_71000764d0(reinterpret_cast<const UnkPoint3f*>(&from), reinterpret_cast<const UnkPoint3f*>(&to),
                                     reinterpret_cast<const UnkPoint3f*>(&owner_pos), nullptr, nullptr, nullptr);
            mover->near_path = miss < 400.0f;
            goto sink;
        }
        mover->near_path = false;
    }
sink:
    if (self->owner->field_0x218 && fn_71010cc3a4(self->owner->field_0x218) == 3) {
        CVector3D owner_pos = OwnerPosition(self->owner);
        CVector2D from;
        fn_710007b430(&from, &owner_pos);
        CVector2D to;
        fn_710007b430(&to, &self->target);
        f32 x = to.x - from.x;
        f32 y = to.y - from.y;
        f32 length = sqrtf(x * x + y * y);
        if (length != 0.0f) {
            f32 inv = 1.0f / length;
            x *= inv;
            y *= inv;
        }
        CVector3D sent;
        bool fresh = !self->field_0x206 || self->field_0x205;
        if (!fresh) {
            base::math::CVector3D v = reinterpret_cast<UnkSinkObject_l6fceb4*>(self->owner->field_0x218)->vf_0x370();
            fresh = self->dir.x * v.x + self->dir.y * v.y + self->dir.z * v.z > 0.0f;
        }
        if (fresh) {
            self->field_0xec.x = x;
            self->field_0xec.y = y;
            self->field_0xec.z = 0.0f;
        }
        sent = self->field_0xec;
        UnkSinkParams_l6fceb4 params;
        params.field_0x10.has = false;
        params.vtable = g_unk_7101a2e208 + 2;
        params.field_0x3d = false;
        params.dir.value = sent;
        params.kind = 3;
        params.dir.has = true;
        params.field_0x18.value = self->dir;
        params.field_0x18.has = true;
        params.field_0x8.value = *reinterpret_cast<u32*>(&self->speed);
        params.field_0x8.has = true;
        params.field_0x10.value = *reinterpret_cast<u32*>(&self->field_0x12ca0);
        params.field_0x10.has = true;
        fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(self->owner->field_0x218), &params, 1);
    }
}
