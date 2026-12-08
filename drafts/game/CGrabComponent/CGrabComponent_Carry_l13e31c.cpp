// CGrabComponent (unit 2709): carries the grabbed actor towards the grabber's grab point, blending in
// from where it started, adds the animated position offset and probes its collider along the move.
// Names and layouts are placeholders.
#include "base/math/Matrix44.h"
#include "base/reflection/CClass.h"
#include "game/CAnimationComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMatrix4_b0233.h"
#include "game/UnkXformNode.h"
#include "../../../src/game_5821e4/UnkStatics_710113f730.h"
#include "types.h"

struct CGrabComponent;
struct UnkGrabTarget_l13cf3c;
struct UnkMoveState_l9788f4;
struct UnkMoveSource_l9788f4;
struct UnkTimelineEntries_ovb0044;

struct UnkTimelineEntry_ovb0044 {
    void* vtable;
    u64 id;     // 0x8
    f32 start;  // 0x10
    f32 end;    // 0x14
};

struct UnkTimelineRun_ovb0044 {
    UnkTimelineEntry_ovb0044** first;
    s64 count;

    UnkTimelineRun_ovb0044(UnkTimelineEntry_ovb0044** f, s64 n) : first(f), count(n) {}
    UnkTimelineRun_ovb0044(const UnkTimelineRun_ovb0044& o) : first(o.first), count(o.count) {}
};

UnkTimelineRun_ovb0044 fn_710006b990(UnkTimelineEntries_ovb0044* self, u64 id);
void fn_71009788f4(UnkMoveState_l9788f4*, f32, const UnkMoveSource_l9788f4*);
void fn_7100978f18(void* source, void* target);
void CGrabComponent_ProbeTargetColliderPosition(CGrabComponent* self, Transform* out, UnkGrabTarget_l13cf3c* target, const Transform* from,
                   const base::math::Vector3* a, const base::math::Vector3* b, f32 radius);

const base::reflection::CClass* fn_7100c2e5d8();  // CCharClassIgnoreGrabSlavePositionInterpolationTrack::refl_GetClass
const base::reflection::CClass* fn_7100bfded8();  // CCharClassApplyGrabPositionOffsetTrack::refl_GetClass

// The grabbed actor's movement state, as fn_71009788f4 fills it.
struct UnkGrabPose_l13e31c {
    f32 weight;
    Transform from;                // 0x4
    base::math::Vector3 offset;    // 0x60
    base::math::Vector3 velocity;  // 0x6c
    f32 transform[16];             // 0x78
    Transform to;                  // 0xb8
    u8 field_0x114;
    u8 field_0x115;
    u8 valid;
};
static_assert(__builtin_offsetof(UnkGrabPose_l13e31c, to) == 0xb8, "");
static_assert(sizeof(UnkGrabPose_l13e31c) == 0x118, "");

struct UnkGrabTarget_l13e31c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x15c];
    void* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkGrabTarget_l13e31c, movement) == 0x1f0, "");

struct UnkGrabAnimator_l13e31c {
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
    virtual void vf_0x98(f32 dt);
    virtual void vf_0xa0();
    virtual void vf_0xa8(f32 dt);
};

struct UnkGrabber_l13e31c {
    u8 pad_0x0[0x228];
    UnkGrabAnimator_l13e31c* animator;  // 0x228
};

struct UnkGrabComponent_l13e31c {
    u8 pad_0x0[0x180];
    base::math::Vector3 offset;  // 0x180
    u8 pad_0x18c[4];
    u32 phase;                   // 0x190
    f32 time;                    // 0x194
    base::math::Vector3 start;   // 0x198
    f32 duration;                // 0x1a4
};
static_assert(__builtin_offsetof(UnkGrabComponent_l13e31c, duration) == 0x1a4, "");

static const u64 kGrabPositionOffsetTrack = 0xf4061ff25a2163d6;

// Takes the matrix: the angles and the scale are to be derived from it again.
inline void SetMatrix(Transform* x, const base::math::Matrix44& m) {
    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(x->m), m);
    x->flags = (x->flags | 8) & ~g_unk_7172a090e8.ids.field_0x0;
}

inline bool NearZero(f32 v) {
    return v + 0.001f >= 0.0f && v - 0.001f <= 0.0f;
}

void fn_710113e31c(UnkGrabComponent_l13e31c* self, f32 dt, UnkGrabTarget_l13e31c* target, UnkGrabber_l13e31c* grabber) {
    if (!target->movement)
        return;

    UnkGrabPose_l13e31c pose;
    fn_71009788f4(reinterpret_cast<UnkMoveState_l9788f4*>(&pose), dt, reinterpret_cast<const UnkMoveSource_l9788f4*>(target));
    grabber->animator->vf_0x98(dt);
    grabber->animator->vf_0xa8(dt);

    UnkMatrix4_b0233 matrix = {};
    matrix.m[15] = 1.0f;
    matrix.m[10] = 1.0f;
    matrix.m[5] = 1.0f;
    matrix.m[0] = 1.0f;
    fn_710113cb74(self, reinterpret_cast<UnkTeleporterActor_b0233*>(grabber), nullptr, &matrix);

    if (!target->animation) {
        SetMatrix(&pose.to, target->xform.GetMatrix());
    } else {
        SetMatrix(&pose.to, *reinterpret_cast<const base::math::Matrix44*>(&matrix));
        switch (self->phase) {
        case 0:
            self->start = target->xform.GetTranslation();
            pose.to.SetTranslation(self->start);
            self->phase = 1;
            // fall through
        case 1: {
            UnkAnimationComponent* animation = target->animation;
            if (!animation || !fn_710117b348(animation, fn_7100c2e5d8()))
                self->time += dt;
            if (self->time > self->duration) {
                self->time = self->duration;
                self->phase = 2;
            }
            f32 duration = self->duration;
            if (duration > 0.0f) {
                f32 t = self->time / duration;
                base::math::Vector3 end(matrix.m[3], matrix.m[7], matrix.m[11]);
                if (t >= 1.0f) {
                    pose.to.SetTranslation(end);
                } else {
                    f32 s = 1.0f - t;
                    pose.to.SetTranslation(base::math::Vector3(t * end.x + s * self->start.x,
                                                               t * end.y + s * self->start.y,
                                                               t * end.z + s * self->start.z));
                }
            } else {
                pose.to.SetTranslation(base::math::Vector3(matrix.m[3], matrix.m[7], matrix.m[11]));
            }
            break;
        }
        case 2:
            pose.to.SetTranslation(base::math::Vector3(matrix.m[3], matrix.m[7], matrix.m[11]));
            break;
        }
    }

    if (!(NearZero(self->offset.x) && NearZero(self->offset.y) && NearZero(self->offset.z)) && target->animation) {
        void* animation = fn_7101177d2c(target->animation, kGrabPositionOffsetTrack);
        UnkTimelineRun_ovb0044 run = fn_710006b990(
            reinterpret_cast<UnkTimelineEntries_ovb0044*>(static_cast<u8*>(animation) + 0x170),
            reinterpret_cast<u64>(fn_7100bfded8()));
        if (run.count) {
            const UnkTimelineEntry_ovb0044* track = *run.first;
            f32 start = track->start;
            f32 end = track->end;
            f32 length = end - start;
            if (length > 0.0f) {
                f32 frame = fn_7101177f58(target->animation, kGrabPositionOffsetTrack);
                f32 t;
                if (frame >= end)
                    t = 1.0f;
                else if (frame >= start)
                    t = (frame - start) / length;
                else
                    t = 0.0f;
                pose.to.m[0][3] = t * self->offset.x + pose.to.m[0][3];
                pose.to.m[1][3] = t * self->offset.y + pose.to.m[1][3];
                pose.to.m[2][3] = t * self->offset.z + pose.to.m[2][3];
            }
        }
    }

    base::math::Vector3 delta(pose.to.m[0][3] - pose.from.m[0][3], pose.to.m[1][3] - pose.from.m[1][3],
                              pose.to.m[2][3] - pose.from.m[2][3]);
    pose.offset = delta;
    pose.velocity = delta;
    CGrabComponent_ProbeTargetColliderPosition(reinterpret_cast<CGrabComponent*>(self), &pose.to,
                                               reinterpret_cast<UnkGrabTarget_l13cf3c*>(target), &pose.from,
                                               &pose.offset, &pose.velocity, dt);
    fn_7100978f18(&pose, target);
}
