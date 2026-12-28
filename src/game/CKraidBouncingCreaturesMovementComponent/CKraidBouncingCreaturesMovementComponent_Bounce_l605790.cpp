// CKraidBouncingCreaturesMovementComponent's unit: fn_7100605790 turns the creature on a surface normal
// (right or up; down counts as right): it keeps or flips its velocity, plays a timeline id and sets the
// owner's rotation. Returns false for any other normal.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkLeftoverReg.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/Vector3.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

using base::math::Vector3;

struct UnkBouncing_b59a4;
struct UnkUnused_b59a4 : UnkLeftoverReg {};

extern const u64 g_unk_710164a2a0;  // reached through the GOT
extern const u64 g_unk_710164a298;  // reached through the GOT

struct UnkBounceOwner_l605790;

struct UnkBounceOwnerVtable_l605790 {
    u8 pad_0x0[0xd8];
    void (*setRotation)(UnkBounceOwner_l605790* self, const Vector3* rotation, bool immediate);
};

struct UnkBounceOwner_l605790 {
    UnkBounceOwnerVtable_l605790* vtable;
    u8 pad_0x8[0x2e0];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkBounceMovement_l605790 {
    u8 pad_0x0[0x30];
    UnkBounceOwner_l605790* owner;  // 0x30
    u8 pad_0x38[0x480];
    Vector3 velocity;  // 0x4b8
    u8 pad_0x4c4[0x114];
    f32 field_0x5d8;
    f32 field_0x5dc;
    s32 field_0x5e0;
    u8 pad_0x5e4[0x4];
    Vector3 normal;         // 0x5e8
    Vector3 savedVelocity;  // 0x5f4
};
static_assert(__builtin_offsetof(UnkBounceMovement_l605790, velocity) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkBounceMovement_l605790, field_0x5d8) == 0x5d8, "layout");
static_assert(__builtin_offsetof(UnkBounceMovement_l605790, savedVelocity) == 0x5f4, "layout");

struct UnkBounceContact_l605790 {
    u8 pad_0x0[0x2c];
    Vector3 normal;  // 0x2c
};

// Whether `a` is within 0.001 of `b`.
inline bool IsNear_7100605790(const f32& a, const f32& b) {
    const bool below = a - 0.001f <= b;
    const bool above = a + 0.001f >= b;
    return above & below;
}

inline bool IsNear_7100605790(const Vector3& a, const Vector3& b) {
    return IsNear_7100605790(a.x, b.x) && IsNear_7100605790(a.y, b.y) && IsNear_7100605790(a.z, b.z);
}

static inline void PlayTimeline(UnkTimelineComponent* timeline, const u64* id) {
    u32 value = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &value, false, -1.0f);
}

bool fn_7100605790(UnkBouncing_b59a4* bouncing, UnkUnused_b59a4, UnkUnused_b59a4, void* contact) {
    auto* self = reinterpret_cast<UnkBounceMovement_l605790*>(bouncing);
    // A normal that points down bounces as a wall's does.
    Vector3 normal = reinterpret_cast<UnkBounceContact_l605790*>(contact)->normal;
    if (IsNear_7100605790(normal, Vector3(0.0f, -1.0f, 0.0f)))
        normal = Vector3(1.0f, 0.0f, 0.0f);

    if (IsNear_7100605790(normal, Vector3(1.0f, 0.0f, 0.0f))) {
        if (self->field_0x5dc == 1.0f || !IsNear_7100605790(self->normal, Vector3(1.0f, 0.0f, 0.0f))) {
            if (self->field_0x5e0 < 2) {
                self->velocity.x = self->savedVelocity.x;
                if (self->field_0x5d8 > 0.0f)
                    self->velocity.y = self->field_0x5d8;
                else
                    self->velocity.y = -self->savedVelocity.y;
            }
            self->savedVelocity = self->velocity;
            self->velocity.x = -self->velocity.x;
            if (UnkTimelineComponent* timeline = self->owner->timeline)
                PlayTimeline(timeline, &g_unk_710164a298);
            self->field_0x5dc = 0.0f;
            self->field_0x5e0 = 0;
            self->normal = normal;
            const Vector3 rotation(0.0f, 0.0f, -1.5707964f);
            self->owner->vtable->setRotation(self->owner, &rotation, true);
        }
        return true;
    }
    if (IsNear_7100605790(normal, Vector3(0.0f, 1.0f, 0.0f))) {
        if (self->field_0x5dc == 1.0f || !IsNear_7100605790(self->normal, Vector3(0.0f, 1.0f, 0.0f))) {
            self->savedVelocity = self->velocity;
            self->velocity.y = 0.0f;
            self->velocity.x *= 0.3f;
            if (UnkTimelineComponent* timeline = self->owner->timeline)
                PlayTimeline(timeline, &g_unk_710164a2a0);
            self->field_0x5dc = 0.0f;
            self->field_0x5e0 = 0;
            self->normal = normal;
            const Vector3 rotation(0.0f, 0.0f, 0.0f);
            self->owner->vtable->setRotation(self->owner, &rotation, true);
        }
        return true;
    }
    return false;
}
