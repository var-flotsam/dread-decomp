// CAbilityGhostAura's unit: the dash's part in the owner's motion. While the dash runs, moves it along the
// recorded trail by this frame's share, keeps the step taken and the distances covered and left, and writes the
// step (or a stop) into the motion's two velocities.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;

struct UnkGhostAura_b0040;
struct UnkGhostAuraPos_b0040;
bool fn_7100309204(UnkGhostAura_b0040* self);
void fn_710031410c(UnkGhostAura_b0040* self);
bool fn_71003139c0(UnkGhostAura_b0040* self, UnkGhostAuraPos_b0040* pos, void* a2, void* a3, f32 value);
void fn_7100314288(UnkGhostAura_b0040* self);

struct UnkDriveMovement_l3136a4 {
    void** vtable;

    bool vf_0x178() { return reinterpret_cast<bool (*)(UnkDriveMovement_l3136a4*)>(vtable[0x178 / 8])(this); }
};

struct UnkDriveActor_l3136a4 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x208 - 0x94];
    UnkDriveMovement_l3136a4* movement;  // 0x208
};

struct UnkDriveLink_l3136a4 {
    u8 pad_0x0[0x30];
    UnkDriveActor_l3136a4* actor;
};

struct UnkDriveMotion_l3136a4 {
    u8 pad_0x0[0x60];
    Vector3 velocity;  // 0x60
    Vector3 field_0x6c;

    void SetVelocity(const Vector3& v) {
        velocity = v;
        field_0x6c = velocity;
    }
};

struct UnkDrive_l3136a4 {
    u8 pad_0x0[0xc0];
    UnkDriveLink_l3136a4* link;  // 0xc0
    u8 pad_0xc8[0x3d0 - 0xc8];
    u32 trail_count;  // 0x3d0
    u8 pad_0x3d4[0x414 - 0x3d4];
    Vector3 step;  // 0x414
    u8 pad_0x420[0x448 - 0x420];
    s32 state;       // 0x448
    s32 next_state;  // 0x44c
    u8 pad_0x450[0x10];
    f32 progress;  // 0x460
    u8 pad_0x464[4];
    f32 covered;    // 0x468
    f32 remaining;  // 0x46c
    f32 length;     // 0x470
    f32 rate;       // 0x474
    u8 pad_0x478[4];
    f32 delay;  // 0x47c
    u8 pad_0x480[0x18];
    bool field_0x498;
};
static_assert(__builtin_offsetof(UnkDrive_l3136a4, field_0x498) == 0x498, "layout");

static inline UnkGhostAura_b0040* Aura(UnkDrive_l3136a4* self) {
    return reinterpret_cast<UnkGhostAura_b0040*>(self);
}

// The point of the trail at the dash's progress; false when there is none.
static inline bool TrailPoint(UnkDrive_l3136a4* self, Vector3* pos, bool* passed_mark, Vector3* mark_pos) {
    return fn_71003139c0(Aura(self), reinterpret_cast<UnkGhostAuraPos_b0040*>(pos), passed_mark, mark_pos,
                         self->progress);
}

static inline f32 AtMostOne(f32 v) {
    return !(v >= 1.0f) ? v : 1.0f;
}

static inline bool IsNearZero(f32 v) {
    return v - 1e-5f <= 0.0f && v + 1e-5f >= 0.0f;
}

void fn_71003136a4(UnkDrive_l3136a4* self, UnkDriveMotion_l3136a4* motion) {
    if (self->link->actor->movement->vf_0x178() || self->state == 0)
        return;
    if (self->delay > 0.0f && fn_7100309204(Aura(self))) {
        motion->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));
        return;
    }

    self->step = motion->velocity;
    f32 speed_sq = LengthSq(self->step);
    f32 rate = self->rate;
    if (speed_sq != 0.0f && self->length > 0.1f)
        rate = sqrtf(speed_sq) / self->length;

    if (self->progress < 1.0f && self->trail_count >= 2) {
        if (auto* player = reinterpret_cast<UnkDriveActor_l3136a4*>(fn_7100dec788(g_unk_7101d47310))) {
            const Vector3 from = player->transform.GetTranslation();
            Vector3 start(0.0f, 0.0f, 0.0f);
            if (TrailPoint(self, &start, nullptr, nullptr)) {
                self->progress = AtMostOne(rate + self->progress);
                bool passed_mark = false;
                Vector3 mark_pos(0.0f, 0.0f, 0.0f);
                Vector3 end(0.0f, 0.0f, 0.0f);
                if (TrailPoint(self, &end, &passed_mark, &mark_pos)) {
                    self->step = end - from;
                    const Vector3 to(end.x, end.y, end.z);
                    f32 distance = Distance(to, start);
                    bool at_origin = IsNearZero(LengthSq(to));
                    if (!at_origin && distance < 800.0f) {
                        self->covered = distance + self->covered;
                        self->remaining = self->remaining - distance;
                        fn_710031410c(Aura(self));
                    }
                }
            }
        }
    } else if (self->state == 4 || self->state == 5) {
        fn_710031410c(Aura(self));
        self->next_state = 6;
    }

    s32 state = self->state;
    if (state >= 3 && state <= 5) {
        if (state != 5 || !self->field_0x498)
            motion->SetVelocity(self->step);
    } else if (state == 6) {
        if (self->remaining <= 0.0f)
            motion->SetVelocity(reinterpret_cast<const Vector3&>(g_unk_7101647790));
        else
            fn_7100314288(Aura(self));
    }
    fn_710031410c(Aura(self));
}
