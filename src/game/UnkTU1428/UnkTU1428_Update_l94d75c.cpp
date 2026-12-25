// CMorphBallMovement's unit: once a hit is saved (+0x24d0), decides whether a new hit replaces it, by
// the colliders, the platform's pool entry and how far the hits' directions agree, unless fn_7100948b68 finds
// something for the new hit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkHit_l948b68.h"
#include "game/UnkTU109.h"
#include "types.h"

struct UnkMorphBallCollider_d75c {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    u8 pool[0x10];  // 0xa8

    s32 vf_0x18() { return reinterpret_cast<s32 (*)(UnkMorphBallCollider_d75c*)>(vtable[0x18 / 8])(this); }
    UnkPool_0x48* Pool() { return reinterpret_cast<UnkPool_0x48*>(pool); }
};

struct UnkMorphBallActor_d75c {
    void** vtable;
    u8 pad_0x8[0x158 - 0x8];
    UnkMorphBallCollider_d75c* collider;  // 0x158

    u32 vf_0x58() { return reinterpret_cast<u32 (*)(UnkMorphBallActor_d75c*)>(vtable[0x58 / 8])(this); }
};

struct UnkMorphBallEntity_d75c {
    u8 pad_0x0[0x10];
    UnkMorphBallActor_d75c* actor;  // 0x10
};

struct UnkMorphBallHit_d75c {
    UnkAssignedSlot slot;
    UnkAssignedSlot slot_0x8;
    u32 handle;  // 0x10
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    f32 dir_x;  // 0x2c
    f32 dir_y;
    f32 dir_z;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkMorphBallEntity_d75c* Entity() const { return static_cast<UnkMorphBallEntity_d75c*>(slot.ptr); }
    bool HasActor() const { return Entity() != nullptr && Entity()->actor != nullptr; }
    UnkMorphBallCollider_d75c* Collider() const { return Entity()->actor->collider; }

    UnkMorphBallHit_d75c& operator=(const UnkMorphBallHit_d75c& other) {
        if (this != &other) {
            slot = other.slot;
            slot_0x8 = other.slot_0x8;
            handle = other.handle;
            field_0x14 = other.field_0x14;
            field_0x18 = other.field_0x18;
            field_0x1c = other.field_0x1c;
            field_0x20 = other.field_0x20;
            field_0x24 = other.field_0x24;
            field_0x28 = other.field_0x28;
            dir_x = other.dir_x;
            dir_y = other.dir_y;
            dir_z = other.dir_z;
            field_0x38 = other.field_0x38;
            field_0x3c = other.field_0x3c;
            field_0x40 = other.field_0x40;
        }
        return *this;
    }
};

struct UnkMorphBallFound_d75c : base::RefCounted {
    void* field_0x10;
};

// The hit fn_7100948b68 returns, as it is released here: both references read, then the second released first.
struct UnkMorphBallQuery_d75c {
    UnkMorphBallFound_d75c* field_0x0;
    base::RefCounted* field_0x8;
    u8 pad_0x10[0x38];

    static void Release(base::RefCounted* object) {
        if (object && --object->ref_count == 0)
            object->Delete();
    }
    ~UnkMorphBallQuery_d75c() {
        base::RefCounted* first = field_0x0;
        Release(field_0x8);
        Release(first);
    }
};

struct UnkMorphBall_d75c {
    u8 pad_0x0[0x128];
    UnkMorphBallHit_d75c current;  // 0x128
    u8 pad_0x170[0x2428 - 0x170];
    UnkMorphBallCollider_d75c* platform;  // 0x2428
    UnkStruct_0x48* platform_entry;       // 0x2430
    u32 platform_index;                   // 0x2438
    u8 pad_0x243c[0x24d0 - 0x243c];
    UnkMorphBallHit_d75c saved;  // 0x24d0
    bool saved_flag;             // 0x2518
    u32 field_0x251c;

    bool QueryFinds(const UnkMorphBallHit_d75c* hit) {
        if (!(hit->Entity()->actor->vf_0x58() & 0x200))
            return false;
        UnkMorphBallQuery_d75c query =
            reinterpret_cast<UnkMorphBallQuery_d75c (*)(UnkMorphBall_d75c*, const UnkMorphBallHit_d75c*)>(
                fn_7100948b68)(this, hit);
        return query.field_0x0 != nullptr && query.field_0x0->field_0x10 != nullptr;
    }
};
static_assert(__builtin_offsetof(UnkMorphBall_d75c, saved_flag) == 0x2518, "layout");
static_assert(__builtin_offsetof(UnkMorphBall_d75c, field_0x251c) == 0x251c, "layout");

static inline bool Near(f32 a, f32 b) {
    return __builtin_fabsf(a - b) < 0.001f;
}

bool fn_710094d75c(UnkMorphBall_d75c* self, const UnkMorphBallHit_d75c* hit) {
    if (!self->saved_flag) {
        if (self->QueryFinds(hit))
            return false;
        self->saved = *hit;
        return true;
    }

    UnkMorphBallCollider_d75c* collider = self->saved.Entity()->actor->collider;
    UnkMorphBallCollider_d75c* platform = collider->vf_0x18() == 0x10 ? collider : nullptr;
    if (platform == nullptr) {
        if (self->platform_entry != nullptr)
            return true;
    } else if (self->platform_entry == nullptr) {
        return true;
    }

    const UnkMorphBallHit_d75c& cur = self->current;
    if (platform != self->platform) {
        const UnkMorphBallHit_d75c& old = self->saved;
        f32 saved_along = old.dir_x * cur.dir_x + old.dir_y * cur.dir_y + old.dir_z * cur.dir_z;
        f32 hit_along = cur.dir_x * hit->dir_x + cur.dir_y * hit->dir_y + cur.dir_z * hit->dir_z;
        if (saved_along >= hit_along)
            return true;
    }

    UnkMorphBallHit_d75c& saved = self->saved;
    if (cur.HasActor() && hit->Collider() == cur.Collider()) {
        UnkMorphBallCollider_d75c* touched = hit->Collider();
        s32 kind = touched->vf_0x18();
        if (touched == nullptr || kind != 0x10)
            return true;
        if (self->platform_entry == nullptr)
            return true;
        if (ResolveHandleToPoolSlot(touched->Pool(), hit->handle) == self->platform_entry &&
            (u16)hit->handle == self->platform_index)
            return true;
    } else if (cur.HasActor() && saved.Collider() != cur.Collider()) {
        if (!(Near(saved.dir_x, cur.dir_x) && Near(saved.dir_y, cur.dir_y) && Near(saved.dir_z, cur.dir_z)))
            return true;
    }

    if (self->QueryFinds(hit))
        return false;
    saved = *hit;
    self->field_0x251c = 0;
    return true;
}
