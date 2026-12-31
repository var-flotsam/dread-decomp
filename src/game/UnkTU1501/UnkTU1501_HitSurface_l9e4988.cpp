// UnkTU1501 (CSamusMovement's unit): what happens when the body's step hits a surface: takes the part of the velocity
// that goes into it away (or lets gravity pull past an edge), limits the speed on floors and ceilings, and remembers a
// wall. Returns whether the surface stops the body.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/CSamusGrappleMovementState.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBox3.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2508.h"
#include "game/UnkTU2553.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/UnkCollisionShape_71009e4988.h"
#include "reflected/CCharClassTweakGravityTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct CAbilityComponent;
struct UnkAbility;
struct UnkArg_l0dcab0;
struct UnkCharacterMovementSlots_b45a2;
struct UnkContact_l9778e8;
struct UnkHitObject_l9e4988;
struct UnkMoveState_l9778e8;
struct UnkMovementLinkTarget_b45a2;
struct UnkMovementOwner_b45a3;
struct UnkSizes_b0204;

// A reference to a counted object, assigned out of line.
struct UnkHitRef_l9e4988 {
    UnkHitObject_l9e4988* ptr;

    UnkHitRef_l9e4988& operator=(const UnkHitRef_l9e4988& other) asm("fn_71002a5d1c");
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two normals and flags.
struct UnkHit_l9e4988 {
    UnkHitRef_l9e4988 object;
    UnkHitRef_l9e4988 field_0x8;
    s32 id;               // 0x10
    Vector3 point;        // 0x14
    Vector3 normal;       // 0x20
    Vector3 field_0x2c;   // the surface's own normal
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l9e4988& operator=(const UnkHit_l9e4988& o) {
        if (this == &o)
            return *this;
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        normal = o.normal;
        field_0x2c = o.field_0x2c;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkHit_l9e4988) == 0x48, "");

// The hits of the step.
struct UnkHitGroup_l9e4988 {
    void* field_0x0;
    u64 count;  // 0x8
};

// The step's parameters: its time and how fast the body may go.
struct UnkStep_l9e4988 {
    f32 dt;
    u8 pad_0x4[0x28 - 0x4];
    f32 side_speed;  // 0x28
    u8 pad_0x2c[0x44 - 0x2c];
    f32 field_0x44;
};

struct UnkStart_l9e4988 {
    u8 pad_0x0[0x50];
    CVector3D position;  // 0x50
};

// Where the step has got the body.
struct UnkMoveState_l9e4988 {
    u8 pad_0x0[0x14];
    Vector3 field_0x14;
    Vector3 field_0x20;
    Vector3 velocity;    // 0x2c
    CVector3D position;  // 0x38
};

// What a movement does with a surface.
struct UnkSurface_l9e4988 {
    bool solid : 1;
    bool ignored : 1;
    u8 pad_0x1[3];

    UnkSurface_l9e4988(const UnkSurface_l9e4988& other);
};

struct UnkCollider_l9e4988 {
    u8 pad_0x0[0x158];
    UnkCollisionShape_71009e4988* shape;  // 0x158
};

struct UnkOwner_l9e4988 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2e0 - 0x228];
    CAbilityComponent* abilities;  // 0x2e0
    u8 pad_0x2e8[0x37c - 0x2e8];
    f32 field_0x37c;
};

struct UnkMovement_l9e4988;
struct UnkMovementVtbl_l9e4988 {
    void* slots_0x0[0x290 / 8];
    f32 (*vf_0x290)(UnkMovement_l9e4988* self);
    void* slots_0x298[(0x3d8 - 0x298) / 8];
    UnkSurface_l9e4988 (*vf_0x3d8)(UnkMovement_l9e4988* self, const UnkHit_l9e4988* hit);
};

struct UnkMovement_l9e4988 {
    UnkMovementVtbl_l9e4988* vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkOwner_l9e4988* owner;  // 0x30
    u8 pad_0x38[0xf9 - 0x38];
    bool on_ground;  // 0xf9
    u8 pad_0xfa[0x200 - 0xfa];
    f32 time_on_air;  // 0x200
    u8 pad_0x204[0x3b8 - 0x204];
    UnkCollider_l9e4988* collider;       // 0x3b8
    UnkCollider_l9e4988* used_collider;  // 0x3c0
    u8 pad_0x3c8[0x3f8 - 0x3c8];
    u8 slots[0x2330 - 0x3f8];  // 0x3f8
    f32 field_0x2330;
    f32 field_0x2334;
    u8 pad_0x2338[0x2390 - 0x2338];
    UnkHit_l9e4988 wall;  // 0x2390

    UnkCollisionShape_71009e4988* Shape() const {
        if (used_collider)
            return used_collider->shape;
        if (collider)
            return collider->shape;
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkMovement_l9e4988, wall) == 0x2390, "layout");

struct UnkAbilityState_l9e4988 {
    u8 pad_0x0[0x10];
    s32 mode;  // 0x10
};
struct UnkAbilityOwner_l9e4988 {
    u8 pad_0x0[0x6b0];
    UnkAbilityState_l9e4988* state;  // 0x6b0
};

struct UnkGrappleTunable_l9e4988 {
    u8 pad_0x0[0xa8];
    f32 gravity_scale;  // 0xa8
};

bool fn_71009790e8(UnkCharacterMovementSlots_b45a2* self, UnkMovementLinkTarget_b45a2** link);
u32 fn_71010dcab0(void*, UnkArg_l0dcab0* arg);  // 0 or 1; the callers test bit 0
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);
struct UnkMovement_l9e4f1c;
struct UnkContactList_l9e4f1c;
struct UnkVelocity_l9e4f1c;
struct UnkInput_l9e4f1c;
void fn_71009e4f1c(UnkMovement_l9e4f1c* self, const UnkContactList_l9e4f1c* contacts,
                   const UnkVelocity_l9e4f1c* velocity, const UnkInput_l9e4f1c* input);
UnkAbility* fn_7100df5308(UnkPlayer* self);
void fn_71002fded4(CAbilityComponent* self, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6);
bool fn_71010d87a0(const f32* a, const f32* b, const UnkSizes_b0204* c, f32 t);
// Whether the box (centre and half size) passes the hits' edge on its way from the start.
bool fn_71010d8854(const CVector2D* centre, const CVector2D* half, const CVector2D* start, const void* hit,
                   const void* hits, void* out, f32 margin, f32 limit);

static inline bool HasTrack(const UnkOwner_l9e4988* owner, const base::reflection::CClass* (*cls)()) {
    return owner->animation && fn_710117b348(owner->animation, cls());
}

// The gravity now: the track's or 3700, scaled on the grapple beam.
static inline f32 Gravity(const UnkMovement_l9e4988* self) {
    f32 gravity = 3700.0f;
    f32 min_time = 0.0f;
    UnkTrackQuery found = {fn_7100d30c28(), nullptr, -1.0f};
    if (self->owner->animation)
        fn_710117b08c(self->owner->animation, &found);
    if (found.result) {
        const CCharClassTweakGravityTrack* track = static_cast<const CCharClassTweakGravityTrack*>(found.result);
        gravity = track->fGravity;
        min_time = track->fMinTimeOnAirToApply;
    }
    if (self->time_on_air < min_time)
        gravity = 3700.0f;
    if (HasTrack(self->owner, fn_7100d001f8))
        gravity = reinterpret_cast<const UnkGrappleTunable_l9e4988&>(g_tunable_samus_grapple_movement_state).gravity_scale * 3700.0f;
    return gravity;
}

// The middle of a box placed at a position.
static inline CVector2D Centre(const UnkBox3& box, const CVector3D& at) {
    CVector2D flat;
    fn_710007b430(&flat, &at);
    const CVector2D middle = {(box.min.x + box.max.x) * 0.5f, (box.min.y + box.max.y) * 0.5f};
    return flat + middle;
}

static inline f32 Max0(f32 v) {
    return !(v < 0.0f) ? v : 0.0f;
}

// Whether the box went past the hits' edge on its way from `at`.
static inline bool CrossedEdge(const UnkMovement_l9e4988* self, const CVector2D& centre, const CVector2D& half,
                               const CVector3D& at, const UnkHit_l9e4988* hit, const UnkHitGroup_l9e4988* hits) {
    CVector2D from;
    fn_710007b430(&from, &at);
    return fn_71010d8854(&centre, &half, &from, hit, hits, nullptr, self->owner->field_0x37c, 0.99f);
}

bool fn_71009e4988(UnkMovement_l9e4988* self, UnkHit_l9e4988* hit, UnkHitGroup_l9e4988* hits, void* b,
                   UnkStep_l9e4988* step, UnkStart_l9e4988* start, UnkMoveState_l9e4988* state) {
    if (fn_71009790e8(reinterpret_cast<UnkCharacterMovementSlots_b45a2*>(self),
                      reinterpret_cast<UnkMovementLinkTarget_b45a2**>(hit)))
        return false;
    const UnkSurface_l9e4988 surface = self->vtable->vf_0x3d8(self, hit);
    if (surface.ignored || reinterpret_cast<bool (*)(void*, UnkArg_l0dcab0*)>(fn_71010dcab0)(self, reinterpret_cast<UnkArg_l0dcab0*>(hit)))
        return false;

    fn_71009e4f1c(reinterpret_cast<UnkMovement_l9e4f1c*>(self), reinterpret_cast<const UnkContactList_l9e4f1c*>(hits),
                  reinterpret_cast<const UnkVelocity_l9e4f1c*>(step),
                  reinterpret_cast<const UnkInput_l9e4f1c*>(state));
    bool solid = fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self), hit);
    UnkAbilityState_l9e4988* ability =
        reinterpret_cast<UnkAbilityOwner_l9e4988*>(fn_7100df5308(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))
            ->state;
    bool using_ability = ability && ability->mode == 4;

    fn_710097762c(reinterpret_cast<UnkContact_l9778e8*>(hit), b, step, start,
                  reinterpret_cast<UnkMoveState_l9778e8*>(state), self->slots);
    if (CAbilityComponent* abilities = self->owner->abilities)
        fn_71002fded4(abilities, hit, b, step, start, state, self->slots);

    UnkCollisionShape_71009e4988* shape = self->Shape();
    if (!using_ability) {
        const f32 min_up = self->vtable->vf_0x290(self);
        const f32 up = Dot(hit->normal, -Vector3(0.0f, -1.0f, 0.0f));
        if (!(up <= min_up))
            state->field_0x14 =
                fn_7100d4dce4(state->field_0x14, Vector3(0.0f, 1.0f, 0.0f), step->field_0x44 / step->dt);
    }

    f32 into = Max0(Dot(state->velocity, hit->normal));
    UnkBox3 bounds = shape->GetBounds(shape->transform);
    CVector2D centre = Centre(bounds, state->position);
    CVector2D half = {(bounds.max.x - bounds.min.x) * 0.5f, (bounds.max.y - bounds.min.y) * 0.5f};

    if ((hits->count == 1 &&
         fn_71010d87a0(&centre.x, &half.x, reinterpret_cast<const UnkSizes_b0204*>(hit), 0.5f)) ||
        CrossedEdge(self, centre, half, start->position, hit, hits)) {
        if (!solid && (hit->normal.y < 0.0f || step->side_speed * hit->normal.x > 0.0f)) {
            const f32 rest = Max0(into - Gravity(self) * step->dt);
            state->velocity.y -= hit->normal.y * rest;
        }
    } else {
        if (!solid) {
            const Vector3 push = hit->normal * into;
            state->velocity.x -= push.x;
            state->velocity.y -= push.y;
            state->velocity.z -= push.z;
        }
        if (hit->normal.y > 0.1f) {
            if (!solid) {
                state->field_0x20 = fn_7100d4dce4(state->field_0x20, Vector3(1.0f, 0.0f, 0.0f), step->side_speed);
                state->velocity = fn_7100d4dce4(state->velocity, Vector3(1.0f, 0.0f, 0.0f), step->side_speed);
            }
            if (!using_ability)
                state->field_0x14 = Vector3(0.0f, 0.0f, 0.0f);
        }
    }

    if (self->on_ground && hit->field_0x2c.y > 0.001f && fabsf(hit->field_0x2c.x) > 0.85f) {
        self->field_0x2330 = -hit->field_0x2c.x;
        self->field_0x2334 = 0.05f;
    }
    if (hit->field_0x2c.x > 0.9f || hit->field_0x2c.x < -0.9f)
        self->wall = *hit;
    return true;
}
