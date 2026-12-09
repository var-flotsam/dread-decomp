// CKraidBouncingCreaturesMovementComponent's unit: fn_7100605790 turns the creature on a surface normal
// (right or up; down counts as right): it keeps or flips its velocity, plays a timeline id and sets the
// owner's rotation. Returns false for any other normal. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "UnkLeftoverReg.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

struct UnkBouncing_b59a4;
struct UnkUnused_b59a4 : UnkLeftoverReg {};

extern const u64 g_unk_710164a2a0;  // reached through the GOT
extern const u64 g_unk_710164a298;  // reached through the GOT

struct UnkVec3_l605790 {
    f32 x;
    f32 y;
    f32 z;
};

static inline bool IsNear(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

static inline bool IsNear(const UnkVec3_l605790& v, f32 x, f32 y, f32 z) {
    return IsNear(v.x, x) && IsNear(v.y, y) && IsNear(v.z, z);
}

struct UnkBounceOwner_l605790;

struct UnkBounceOwnerVtable_l605790 {
    u8 pad_0x0[0xd8];
    void (*setRotation)(UnkBounceOwner_l605790* self, const UnkVec3_l605790* rotation, bool immediate);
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
    UnkVec3_l605790 velocity;  // 0x4b8
    u8 pad_0x4c4[0x114];
    f32 field_0x5d8;
    f32 field_0x5dc;
    s32 field_0x5e0;
    u8 pad_0x5e4[0x4];
    UnkVec3_l605790 normal;  // 0x5e8
    UnkVec3_l605790 savedVelocity;  // 0x5f4
};
static_assert(__builtin_offsetof(UnkBounceMovement_l605790, velocity) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkBounceMovement_l605790, field_0x5d8) == 0x5d8, "layout");
static_assert(__builtin_offsetof(UnkBounceMovement_l605790, savedVelocity) == 0x5f4, "layout");

struct UnkBounceContact_l605790 {
    u8 pad_0x0[0x2c];
    UnkVec3_l605790 normal;  // 0x2c
};

static inline void PlayTimeline(UnkTimelineComponent* timeline, const u64* id) {
    u32 value = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &value, false, -1.0f);
}

bool fn_7100605790(UnkBouncing_b59a4* bouncing, UnkUnused_b59a4, UnkUnused_b59a4, void* contact) {
    auto* self = reinterpret_cast<UnkBounceMovement_l605790*>(bouncing);
    const UnkVec3_l605790& contactNormal = reinterpret_cast<UnkBounceContact_l605790*>(contact)->normal;
    // A floor normal (pointing down) bounces as a wall does.
    UnkVec3_l605790 normal =
        IsNear(contactNormal, 0.0f, -1.0f, 0.0f) ? UnkVec3_l605790{1.0f, 0.0f, 0.0f} : contactNormal;

    UnkVec3_l605790 rotation;
    if (IsNear(normal, 1.0f, 0.0f, 0.0f)) {
        if (self->field_0x5dc != 1.0f && IsNear(self->normal, 1.0f, 0.0f, 0.0f))
            return true;
        if (self->field_0x5e0 < 2) {
            self->velocity.x = self->savedVelocity.x;
            self->velocity.y = self->field_0x5d8 > 0.0f ? self->field_0x5d8 : -self->savedVelocity.y;
        }
        self->savedVelocity = self->velocity;
        self->velocity.x = -self->velocity.x;
        if (UnkTimelineComponent* timeline = self->owner->timeline)
            PlayTimeline(timeline, &g_unk_710164a298);
        self->field_0x5dc = 0.0f;
        self->field_0x5e0 = 0;
        self->normal = normal;
        rotation = {0.0f, 0.0f, -1.5707964f};
    } else if (IsNear(normal, 0.0f, 1.0f, 0.0f)) {
        if (self->field_0x5dc != 1.0f && IsNear(self->normal, 0.0f, 1.0f, 0.0f))
            return true;
        self->savedVelocity = self->velocity;
        self->velocity.y = 0.0f;
        self->velocity.x *= 0.3f;
        if (UnkTimelineComponent* timeline = self->owner->timeline)
            PlayTimeline(timeline, &g_unk_710164a2a0);
        self->field_0x5dc = 0.0f;
        self->field_0x5e0 = 0;
        self->normal = normal;
        rotation = {0.0f, 0.0f, 0.0f};
    } else {
        return false;
    }
    UnkBounceOwner_l605790* owner = self->owner;
    owner->vtable->setRotation(owner, &rotation, true);
    return true;
}
