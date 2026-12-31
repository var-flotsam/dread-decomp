// Unit 1442: puts the walker on the edge of its path polygon nearest to the ground under it: finds the ground
// point (a collision probe, the movement's last hit or the body's radius under a push track), takes the nearest
// edge with its normal and direction, works out how far along it the walker is and moves the actor there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkPath442.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU108.h"
#include "game/malloc.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkCharacterMovement;
struct UnkCollisionHit;

void fn_710096dfb8(char* self, bool keep_place);

__attribute__((visibility("hidden"))) extern const CVector2D g_unk_710164b314;

// A 2D value the original returns in memory.
struct UnkVec2_l96fe90 {
    f32 x;
    f32 y;
    UnkVec2_l96fe90() {}
    UnkVec2_l96fe90(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_l96fe90(const UnkVec2_l96fe90& o) : x(o.x), y(o.y) {}
};

struct UnkRefObject_l96fe90 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();
    s32 ref_count;  // 0x8
    void* target;   // 0x10
};

struct UnkRef_l96fe90 {
    UnkRefObject_l96fe90* ptr;

    UnkRef_l96fe90() : ptr(nullptr) {}
    ~UnkRef_l96fe90() {
        if (UnkRefObject_l96fe90* p = ptr) {
            if (--p->ref_count == 0)
                p->Release();
        }
    }
};

// The collision hit fn_7100977e50 fills in.
struct UnkHit_l96fe90 {
    UnkRef_l96fe90 object;
    UnkRef_l96fe90 field_0x8;
    s32 id;
    Vector3 point;        // 0x14
    Vector3 field_0x20;
    Vector3 normal;       // 0x2c
    Vector3 field_0x38;

    UnkHit_l96fe90()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f),
          field_0x38(0.0f, 0.0f, 0.0f) {}
};
static_assert(sizeof(UnkHit_l96fe90) == 0x48, "UnkHit_l96fe90 layout");

struct UnkMovement_l96fe90 {
    void** vtable;
    u8 pad_0x8[0xf1];
    u8 stopped;  // 0xf9
    u8 pad_0xfa[0x2e];
    UnkRefObject_l96fe90* ground;  // 0x128: what the last hit was on
    u8 pad_0x130[0xc];
    Vector3 ground_point;  // 0x13c
    u8 pad_0x148[0x288];
    u32 mask;  // 0x3d0

    void vf_0x218(UnkHit_l96fe90* hit) {
        reinterpret_cast<void (*)(UnkMovement_l96fe90*, UnkHit_l96fe90*)>(vtable[0x218 / 8])(this, hit);
    }
    void vf_0x260() { reinterpret_cast<void (*)(UnkMovement_l96fe90*)>(vtable[0x260 / 8])(this); }
    Vector3 GetUp() { return reinterpret_cast<Vector3 (*)(UnkMovement_l96fe90*)>(vtable[0x280 / 8])(this); }
    UnkCharacterMovement* GetProbe() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkMovement_l96fe90*)>(vtable[0x2a8 / 8])(this);
    }
    Vector3 GetFacing() { return reinterpret_cast<Vector3 (*)(UnkMovement_l96fe90*)>(vtable[0x370 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMovement_l96fe90, ground_point) == 0x13c, "UnkMovement_l96fe90 layout");
static_assert(__builtin_offsetof(UnkMovement_l96fe90, mask) == 0x3d0, "UnkMovement_l96fe90 layout");

struct UnkPolygonVertex_l96fe90 {
    CVector2D pos;
    f32 field_0x8;
};

struct UnkPolygon_l96fe90 {
    UnkPolygonVertex_l96fe90* vertices;
    u32 count;

    // Edge `i`: from its vertex to the next one, wrapping to the first.
    UnkSegment2D Edge(u32 i) const {
        const UnkPolygonVertex_l96fe90* v = &vertices[i];
        return UnkSegment2D(v->pos, (i == count - 1 ? vertices : v + 1)->pos);
    }
};

struct UnkAI_l96fe90 {
    u8 pad_0x0[0x68];
    UnkPolygon_l96fe90 polygon;
};

struct UnkOwner_l96fe90 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x18c];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkAI_l96fe90* ai;  // 0x240
    u8 pad_0x248[0x168];
    bool moved;  // 0x3b0

    void SetPosition(const UnkVec2_l96fe90& pos) {
        xform.SetTranslation(Vector3(pos.x, pos.y, 0.0f));
        moved = true;
    }
};
static_assert(__builtin_offsetof(UnkOwner_l96fe90, animation) == 0x220, "UnkOwner_l96fe90 layout");
static_assert(__builtin_offsetof(UnkOwner_l96fe90, moved) == 0x3b0, "UnkOwner_l96fe90 layout");

struct UnkConfig_l96fe90 {
    u8 pad_0x0[0x1b1];
    bool field_0x1b1;
};

static inline bool IsNear_l96fe90(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

// The collision probe down to the ground from `from`.
static inline bool ProbeGround_l96fe90(UnkCharacterMovement* probe, u32 mask, const Vector3& from,
                                       UnkHit_l96fe90* hit, const Vector3& down) {
    return fn_7100977e50(probe, 1.0f, 50.0f, 3.4028235e38f, 0.0f, mask, reinterpret_cast<const CVector3D*>(&from),
                         nullptr, reinterpret_cast<UnkCollisionHit*>(hit), reinterpret_cast<const CVector3D*>(&down));
}

// Which side of the edge the direction points to (0 and 2: along it or straight back).
static inline u32 SideOfEdge_l96fe90(const UnkPolygon_l96fe90* polygon, u32 edge, const CVector2D& direction) {
    return fn_71001186d8(reinterpret_cast<const UnkPolygon108*>(polygon), edge, &direction);
}

// A flag that may be unset.
struct UnkOptionalFlag_l96fe90 {
    u8 value;
    bool set;

    u8 ValueOr(u8 otherwise) const { return set ? value : otherwise; }
};

// A 2D value copied word by word, as base::math::Vector3 is.
struct UnkWordVec2_l96fe90 : CVector2D {
    UnkWordVec2_l96fe90(const CVector2D& o) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&o)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&o)[1];
    }
};

static inline Vector3 ToVector3_l96fe90(UnkWordVec2_l96fe90 v) {
    return Vector3(v.x, v.y, 0.0f);
}

static inline CVector2D Scale_l96fe90(const CVector2D& v, f32 s) {
    CVector2D out;
    out.x = v.x * s;
    out.y = v.y * s;
    return out;
}

struct UnkWalker_l96fe90 {
    u8 pad_0x0[0x30];
    UnkOwner_l96fe90* owner;
    UnkMovement_l96fe90* movement;
    UnkConfig_l96fe90* config;
    u8 pad_0x48[0x41];
    bool reversed;  // 0x89
    u8 pad_0x8a[2];
    CVector2D position;  // 0x8c
    f32 start_offset;    // 0x94
    f32 end_offset;
    s32 edge;  // 0x9c
    u8 pad_0xa0[8];
    bool turning;  // 0xa8
    u8 pad_0xa9[0xf];
    u8 segment[0x14];  // 0xb8: the edge (UnkSegment2D without its last word)
    u8 pad_0xcc[0x28];
    CVector2D direction;  // 0xf4
    CVector2D normal;     // 0xfc
    u8 pad_0x104[0x10];
    CVector2D corner;  // 0x114
    u8 pad_0x11c[0xc];
    f32 behind;            // 0x128: the length left on either side of the walker
    f32 ahead;             // 0x12c
    Vector3 last_direction;  // 0x130
    bool field_0x13c;
    u8 pad_0x13d[0xb84];
    UnkOptionalFlag_l96fe90 probe_override;  // 0xcc1: whether to probe for the ground, when set

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(segment); }

    // The edge's normal, or for an edge without length the actor's up axis.
    UnkVec2_l96fe90 EdgeNormal() {
        UnkVec2_l96fe90 result;
        if (IsNear_l96fe90(fn_7100125fbc(Segment()), 0.0f)) {
            const base::math::Matrix44& m = owner->xform.GetMatrix();
            Vector3 up(m.m[1], m.m[5], m.m[9]);
            fn_710007b430(reinterpret_cast<CVector2D*>(&result), reinterpret_cast<const CVector3D*>(&up));
        } else {
            new (&result) UnkVec2_l96fe90(
                reinterpret_cast<UnkVec2_l96fe90 (*)(const UnkSegment2D*)>(fn_7100125e78)(Segment()));
        }
        return result;
    }

    // Turns the direction along the edge the way the movement faces.
    void UpdateDirection() {
        Vector3 facing = movement->GetFacing();
        f32 x = normal.x;
        direction.x = normal.y;
        direction.y = -x;
        CVector2D facing_2d;
        fn_710007b430(&facing_2d, reinterpret_cast<const CVector3D*>(&facing));
        f32 dot = direction.x * facing_2d.x + direction.y * facing_2d.y;
        if (dot < -0.001f || (dot < 0.001f && dot > -0.001f && !reversed)) {
            direction.x = -direction.x;
            direction.y = -direction.y;
        }
    }

    // Works the position out again; the result is the body's place, off the edge by its size.
    UnkVec2_l96fe90 UpdatePosition() {
        position.x = corner.x;
        position.y = corner.y;
        if (!turning) {
            CVector2D way = Scale_l96fe90(direction, ahead);
            position.x = way.x + position.x;
            position.y = way.y + position.y;
        }
        f32 offset = fn_7100977bec(reinterpret_cast<UnkFlagged*>(movement));
        const CVector2D& up = config->field_0x1b1 ? g_unk_710164b314 : normal;
        return UnkVec2_l96fe90(offset * up.x + position.x, offset * up.y + position.y);
    }

    bool IsPushed() {
        return owner->animation && fn_710117b348(owner->animation, fn_7100d253f8());
    }

    // The ground under the actor: its place moved down by the body's radius.
    Vector3 GroundBelow(const Vector3& up) {
        Vector3 place = owner->xform.GetTranslation();
        f32 radius = fn_7100977b20(movement);
        return Vector3(place.x - radius * up.x, place.y - radius * up.y, place.z - radius * up.z);
    }
};
static_assert(__builtin_offsetof(UnkWalker_l96fe90, segment) == 0xb8, "UnkWalker_l96fe90 layout");
static_assert(__builtin_offsetof(UnkWalker_l96fe90, corner) == 0x114, "UnkWalker_l96fe90 layout");
static_assert(__builtin_offsetof(UnkWalker_l96fe90, behind) == 0x128, "UnkWalker_l96fe90 layout");
static_assert(__builtin_offsetof(UnkWalker_l96fe90, probe_override) == 0xcc1, "UnkWalker_l96fe90 layout");

// CLEANUP(steering): barrier: keeps the stores of position.x and position.y apart that the compiler would pair
void fn_710096fe90(UnkWalker_l96fe90* self) {
    const UnkPolygon_l96fe90* polygon = &self->owner->ai->polygon;
    s32 edge = -1;
    f32 t = 0.0f;
    Vector3 ground = self->owner->xform.GetTranslation();

    const u8 wants_probe = self->probe_override.ValueOr(true);
    UnkCharacterMovement* probe = self->movement->GetProbe();
    if (wants_probe && probe) {
        Vector3 up = self->movement->GetUp();
        UnkHit_l96fe90 hit;
        Vector3 down(-up.x, -up.y, -up.z);
        if (ProbeGround_l96fe90(probe, self->movement->mask, self->owner->xform.GetTranslation(), &hit, down)) {
            up = hit.normal;
            self->movement->vf_0x218(&hit);
            ground = hit.point;
        } else if (self->IsPushed()) {
            ground = self->GroundBelow(up);
        }
    } else if (self->movement->ground && self->movement->ground->target) {
        ground = self->movement->ground_point;
    } else if (self->IsPushed()) {
        ground = self->GroundBelow(self->movement->GetUp());
    }

    {
        CVector2D point;
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&ground));
        fn_7100117f98(reinterpret_cast<const UnkPolygon2D*>(polygon), &point, &edge, &t, &self->position, nullptr,
                      false, UnkPointFilter(), UnkEdgeVisitor());
    }
    if (edge >= 0) {
        self->edge = edge;
        {
            UnkSegment2D segment = polygon->Edge(edge);
            fn_7100125b44(self->Segment(), &segment);
        }
        {
            UnkVec2_l96fe90 normal = self->EdgeNormal();
            self->normal.x = normal.x;
            self->normal.y = normal.y;
        }
        Vector3 facing = self->movement->GetFacing();
        self->UpdateDirection();

        u32 side = SideOfEdge_l96fe90(polygon, self->edge, CVector2D{facing.x, facing.y});
        self->reversed = side == 0 || side == 2;
        self->start_offset = 0.0f;
        f32 length = fn_710035e544(reinterpret_cast<const UnkPath442*>(polygon), self->edge);
        if (!self->reversed) {
            self->behind = 0.0f + length * t;
            self->ahead = length - length * t;
        } else {
            self->behind = length - length * t;
            self->ahead = 0.0f + length * t;
        }
        fn_710096dfb8(reinterpret_cast<char*>(self), false);

        self->last_direction = ToVector3_l96fe90(self->direction);
        self->field_0x13c = false;
        if (!self->movement->stopped) {
            UnkVec2_l96fe90 place = self->UpdatePosition();
            self->owner->SetPosition(place);
            // Counts as one instruction when the compiler decides whether to pair two neighbour stores; emits none.
            asm("");
        }
    } else {
        UnkMovement_l96fe90* movement = self->movement;
        if (movement->stopped != 1) {
            movement->stopped = 1;
            movement->vf_0x260();
        }
    }
}
