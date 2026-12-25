// CSamusAirMovementState::CParams's unit (tools/tu_map.py unit 1455): looks for the top of a wall ahead of the
// falling player, 40 units on along the speed, and checks that nothing keeps the player from hanging there: the
// tiles, the gun, what the wall is part of, and the floor below. Fills `result` with the place when it is free.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU109.h"
#include "game/UnkVec3fOps.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkAirState_l98aa68;
struct UnkHangMovement_l9a2a84;
struct UnkSamusGunComponent;

bool fn_71009eb240(UnkHangMovement_l9a2a84* movement, const Vector3& position, const Vector3& direction,
                   Vector3& out_a, Vector3& out_b, Vector3& out_c, void* extra_a, void* extra_b);
bool fn_710085aab0(UnkSamusGunComponent* self, void* where, char* info);
bool fn_7100301be4(char* abilities, char* tile, char* hit);
bool fn_7100f0e214(char* info);

// The shape that was hit: slot 3 gives its kind; kind 0x10 holds polygons.
struct UnkWallShape_l98afb0 {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    u8 polygons[0x10];  // 0xa8

    s32 Kind() { return reinterpret_cast<s32 (*)(UnkWallShape_l98afb0*)>(vtable[3])(this); }
    UnkWallShape_l98afb0* AsPolygons() { return Kind() == 0x10 ? this : nullptr; }
};

// The collider that was hit, with the component it belongs to.
struct UnkWallCollider_l98afb0 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
    u8 pad_0x18[0x158 - 0x18];
    UnkWallShape_l98afb0* shape;  // 0x158
};

struct UnkWallMovement_l98afb0 {
    u8 pad_0x0[0x244];
    Vector3 velocity;  // 0x244
};

struct UnkWallActor_l98afb0 {
    u8 pad_0x0[0x2f0];
    UnkWallMovement_l98afb0* movement;  // 0x2f0
};

// A collision component, as the wall's one.
struct UnkWallComponent_l98afb0 {
    u8 pad_0x0[0x30];
    UnkWallActor_l98afb0* actor;  // 0x30
};

struct UnkAirOwner_l98afb0 {
    u8 pad_0x0[0x2a8];
    ReflectedObject* gun;  // 0x2a8
    u8 pad_0x2b0[0x2e0 - 0x2b0];
    char* abilities;  // 0x2e0
};

struct UnkAirMovement_l98afb0 {
    u8 pad_0x0[0x3c8];
    u32 mask;  // 0x3c8
};

struct UnkAirState_l98afb0 {
    u8 pad_0x0[0x30];
    UnkAirOwner_l98afb0* owner;        // 0x30
    UnkAirMovement_l98afb0* movement;  // 0x38
};

// Where the player may hang.
struct UnkHangPlace_l98afb0 {
    u8 pad_0x0[0x48];
    Vector3 position;                   // 0x48, the player's
    Vector3 top;                        // 0x54, the wall's
    Vector3 normal;                     // 0x60
    UnkWallCollider_l98afb0* collider;  // 0x70
    Vector3 field_0x78;
    UnkSegment2D edge;  // 0x84
};
static_assert(__builtin_offsetof(UnkHangPlace_l98afb0, edge) == 0x84, "layout");

static const f32 kQuarterTurn = 0.785398185f;  // 45 degrees

typedef const base::reflection::CClass*(*UnkClassGetter_l98afb0)();

template <UnkClassGetter_l98afb0 GetClass>
static inline ReflectedObject* CastTo(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass()) ? object : nullptr;
}

static inline UnkWallCollider_l98afb0* Collider(const UnkHit_ld5b268& hit) {
    const WeakHandle* handle = reinterpret_cast<const WeakHandle*>(hit.object.ptr);
    return handle ? reinterpret_cast<UnkWallCollider_l98afb0*>(handle->target) : nullptr;
}

static inline bool IsZero(const Vector3& v) {
    return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f);
}

static inline f32 AngleTo(const UnkHitVec_ld5b268& v, const base::math::CVector3D& axis) {
    return acosf(v.x * axis.x + v.y * axis.y + v.z * axis.z);
}

// The tile of a breakable group that was hit; the side it was hit from counts when the hit has it.
static inline UnkQueryObj* HitTile(ReflectedObject* group, const UnkHit_ld5b268& hit) {
    Vector3 side;
    if (hit.flags & 0x20) {
        side = reinterpret_cast<const Vector3&>(hit.field_0x20);
        side.y = 0.0f;
        return reinterpret_cast<UnkQueryObj*>(fn_7100ca1ecc(group, &hit.point, &side, true));
    }
    side = Vector3(0.0f, 1.0f, 0.0f);
    return reinterpret_cast<UnkQueryObj*>(fn_7100ca1ecc(group, &hit.point, nullptr, true));
}

static inline UnkSegment2D NoSegment() {
    UnkSegment2D segment;
    segment.start = base::math::CVector2D{0.0f, 0.0f};
    segment.end = base::math::CVector2D{0.0f, 0.0f};
    segment.field_0x10 = -1.0f;
    return segment;
}

static inline UnkSegment2D HitSegment(UnkWallShape_l98afb0* polygons, const UnkHit_ld5b268& hit) {
    if (polygons)
        return fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(polygons->polygons), hit.id);
    return NoSegment();
}

// Whether there is no floor within 250 units below `top`, or only a slope of 45 degrees more than 200 below.
static inline bool IsClearBelow(const Vector3& top, const UnkHit_ld5b268& floor, bool found) {
    if (!found)
        return true;
    f32 angle = AngleTo(floor.normal, base::math::CVector3D{0.0f, 1.0f, 0.0f});
    if (angle - 0.001f <= kQuarterTurn && angle + 0.001f >= kQuarterTurn)
        return top.y - floor.point.y > 200.0f;
    return false;
}

bool fn_710098afb0(UnkAirState_l98aa68* state, void* from, f32* speed, void* result) {
    UnkAirState_l98afb0* self = reinterpret_cast<UnkAirState_l98afb0*>(state);
    Vector3 position = *static_cast<const Vector3*>(from) + Vector3(speed[0] * 40.0f, 63.5f, 0.0f);
    UnkHit_ld5b268 hit;
    UnkHit_ld5b268 second_hit;
    Vector3 top(0.0f, 0.0f, 0.0f);
    Vector3 out_b(0.0f, 0.0f, 0.0f);
    Vector3 out_c(0.0f, 0.0f, 0.0f);
    if (fn_71009eb240(reinterpret_cast<UnkHangMovement_l9a2a84*>(self->movement), position,
                      *reinterpret_cast<const Vector3*>(speed), top, out_b, out_c, &hit, &second_hit) &&
        Collider(hit) && Collider(second_hit)) {
        if (ReflectedObject* group = CastTo<fn_7100ca0484>(Collider(hit)->component)) {
            UnkQueryObj* tile = HitTile(group, hit);
            if (tile && fn_7100c9e960(tile) == 7)
                return false;
            ReflectedObject* gun = CastTo<fn_7100857564>(self->owner->gun);
            if (gun && fn_710085aab0(reinterpret_cast<UnkSamusGunComponent*>(gun), group, reinterpret_cast<char*>(&hit)))
                return false;
            if (fn_7100301be4(self->owner->abilities, reinterpret_cast<char*>(tile), reinterpret_cast<char*>(&hit)))
                return false;
        } else if (ReflectedObject* component = CastTo<fn_710085fc44>(Collider(hit)->component)) {
            UnkWallMovement_l98afb0* movement =
                reinterpret_cast<UnkWallComponent_l98afb0*>(component)->actor->movement;
            if (movement && !IsZero(movement->velocity))
                return false;
        }

        if (fn_7100f0e214(reinterpret_cast<char*>(g_unk_7101d47310->field_0x38))) {
            bool placed = false;
            {
                UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
                UnkHit_ld5b268 floor;
                bool found = fn_7100d5b268(
                    tree, self->movement->mask, reinterpret_cast<const base::math::CVector3D*>(&top),
                    reinterpret_cast<const base::math::CVector3D*>(&static_cast<const Vector3&>(Vector3(top.x, top.y - 250.0f, top.z))),
                    &floor, false, true);
                if (IsClearBelow(top, floor, found)) {
                    UnkHangPlace_l98afb0* place = static_cast<UnkHangPlace_l98afb0*>(result);
                    UnkWallShape_l98afb0* polygons = Collider(hit)->shape->AsPolygons();
                    place->position = Vector3(out_c.x, top.y - 63.5f, out_c.z);
                    place->top = top;
                    place->normal = reinterpret_cast<const Vector3&>(hit.normal);
                    place->collider = Collider(hit);
                    place->field_0x78 = out_b;
                    UnkSegment2D edge = HitSegment(polygons, hit);
                    fn_7100125b44(&place->edge, &edge);
                    placed = true;
                }
            }
            if (placed)
                return true;
        }
    }
    return false;
}
