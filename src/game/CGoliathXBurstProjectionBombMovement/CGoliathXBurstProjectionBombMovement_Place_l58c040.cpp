// CGoliathXBurstProjectionBombMovement's unit (tools/tu_map.py unit 840): where the bomb is placed on an actor: finds
// a surface normal there (a cast along +0x9ec of the object at the actor's +0x1d8, the actor's own contact, or two
// crossed casts the bomb's size wide), lets the base movement place it, pulls it back along the normal and turns it
// to stand on that surface.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkGameManager.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkBombMovement_ovb0078;
struct UnkBombActor_ovb0078;
void CBombMovement_ComputePositionNearActor(UnkBombMovement_ovb0078* self, UnkBombActor_ovb0078* actor, base::math::Vector3* pos,
                   base::math::Vector3* offset);

struct UnkContactSource_l58c040 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

// The actor's contact with the ground.
struct UnkContact_l58c040 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
    u8 pad_0xfa[0x2e];
    UnkContactSource_l58c040* source;  // 0x128
    u8 pad_0x130[0x24];
    base::math::Vector3 normal;  // 0x154
};

struct UnkField_0x1d8_l58c040 {
    u8 pad_0x0[0x9ec];
    f32 field_0x9ec;
    f32 field_0x9f0;
};

struct UnkBombActor_l58c040 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x170];
    UnkField_0x1d8_l58c040* field_0x1d8;
    u8 pad_0x1e0[0x30];
    UnkContact_l58c040* contact;  // 0x210
    u8 pad_0x218[0x164];
    f32 radius;  // 0x37c
};

struct UnkGoliathBombMovement_l58c040 {
    u8 pad_0x0[0xd88];
    f32 size;  // 0xd88
    u8 pad_0xd8c[0x2];
    bool pull_back;  // 0xd8e
    bool align;      // 0xd8f
};

static inline f32 Sign(f32 v) { return (v > 0.0f) - (v < 0.0f); }

// Casts a segment against the ground (masks 1 and 8).
static inline bool CastSegment(UnkTree* tree, const base::math::Vector3& from, const base::math::Vector3& to,
                               UnkHit_ld5b268& hit) {
    return fn_7100d5b268(tree, 9, reinterpret_cast<const base::math::CVector3D*>(&from),
                         reinterpret_cast<const base::math::CVector3D*>(&to), &hit, true, true);
}

static inline base::math::Vector3 Normal(const UnkHit_ld5b268& hit) {
    return base::math::Vector3(hit.normal.x, hit.normal.y, hit.normal.z);
}

// Whether the contact gives the normal of what the actor stands on.
static inline bool HasNormal(const UnkContact_l58c040* contact) {
    return contact && !contact->field_0xf9 && contact->source && contact->source->field_0x10;
}

// The normal of what lies between `pos` and `ahead`, when `has_ahead`, or else the contact's.
static inline bool FindNormal(UnkTree* tree, bool has_ahead, const base::math::Vector3& pos,
                              const base::math::Vector3& ahead, const UnkContact_l58c040* contact,
                              UnkHit_ld5b268& hit, base::math::Vector3& normal) {
    base::math::Vector3 surface;
    if (has_ahead && CastSegment(tree, pos, ahead, hit) && (hit.flags & 0x10))
        surface = Normal(hit);
    else if (HasNormal(contact))
        surface = base::math::Vector3(contact->normal.x, contact->normal.y, contact->normal.z);
    else
        return false;
    normal = surface;
    return true;
}

// Lets the base movement place the bomb, then pulls it back along the surface's normal.
static inline void PlaceOnSurface(const UnkGoliathBombMovement_l58c040* self, const UnkBombActor_l58c040* actor,
                                  base::math::Vector3* pos, base::math::Vector3* rotation,
                                  const base::math::Vector3& normal) {
    CBombMovement_ComputePositionNearActor(
        reinterpret_cast<UnkBombMovement_ovb0078*>(const_cast<UnkGoliathBombMovement_l58c040*>(self)),
        reinterpret_cast<UnkBombActor_ovb0078*>(const_cast<UnkBombActor_l58c040*>(actor)), pos, rotation);
    if (self->pull_back) {
        const f32 distance = actor->radius * 0.33f;
        pos->x -= normal.x * distance;
        pos->y -= normal.y * distance;
        pos->z -= normal.z * distance;
    }
}

void fn_710058c040(UnkGoliathBombMovement_l58c040* self, UnkBombActor_l58c040* actor, base::math::Vector3* pos,
                   base::math::Vector3* rotation) {
    using base::math::Vector3;
    *pos = Vector3(actor->x, actor->y, actor->z);
    UnkContact_l58c040* contact = actor ? actor->contact : nullptr;
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = static_cast<UnkTree*>(sub ? sub->field_0x820 : nullptr);
    const f32 size = self->size;
    UnkField_0x1d8_l58c040* field_0x1d8 = actor ? actor->field_0x1d8 : nullptr;

    UnkHit_ld5b268 hit;  // bit 4 of the flags: the normal is set
    Vector3 normal;
    bool found;
    // Along field_0x9ec and field_0x9f0 first, then the actor's own contact,
    {
        Vector3 ahead;
        bool has_ahead = false;
        if (field_0x1d8 && (field_0x1d8->field_0x9ec != 0.0f || field_0x1d8->field_0x9f0 != 0.0f)) {
            const Vector3 step(size * field_0x1d8->field_0x9ec, size * field_0x1d8->field_0x9f0, size * 0.0f);
            ahead = Vector3(step.x + pos->x, step.y + pos->y, step.z + pos->z);
            has_ahead = true;
        }
        found = FindNormal(tree, has_ahead, *pos, ahead, contact, hit, normal);
    }
    // then a cross of the bomb's size.
    if (!found) {
        static const Vector3 across(size, 0.0f, 0.0f);
        static const Vector3 down(0.0f, size, 0.0f);
        Vector3 from(pos->x - across.x, pos->y - across.y, pos->z - across.z);
        Vector3 to(pos->x + across.x, pos->y + across.y, pos->z + across.z);
        bool cast = CastSegment(tree, from, to, hit);
        if (!cast) {
            from = Vector3(pos->x - down.x, pos->y - down.y, pos->z - down.z);
            to = Vector3(pos->x + down.x, pos->y + down.y, pos->z + down.z);
            cast = CastSegment(tree, from, to, hit);
        }
        if (cast && (hit.flags & 0x10)) {
            normal = Normal(hit);
            found = true;
        }
    }

    if (found) {
        PlaceOnSurface(self, actor, pos, rotation, normal);
    } else {
        CBombMovement_ComputePositionNearActor(reinterpret_cast<UnkBombMovement_ovb0078*>(self),
                                               reinterpret_cast<UnkBombActor_ovb0078*>(actor), pos, rotation);
        normal = Vector3(0.0f, 1.0f, 0.0f);
    }

    if (self->align) {
        const f32 inv =
            1.0f / (sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z) + 0.0001f);
        const Vector3 unit(normal.x * inv, normal.y * inv, normal.z * inv);
        f32 cosine = unit.x * 0.0f + unit.y * 0.9999f + unit.z * 0.0f;
        cosine = !(cosine >= 1.0f) ? cosine : 1.0f;
        cosine = !(cosine < -1.0f) ? cosine : -1.0f;
        const f32 angle = acosf(cosine);
        *rotation = Vector3(0.0f, 0.0f, -(angle * Sign(normal.x)));
    } else {
        *rotation = Vector3(0.0f, 0.0f, 0.0f);
    }
}
