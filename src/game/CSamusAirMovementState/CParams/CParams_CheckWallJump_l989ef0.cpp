// CSamusAirMovementState::CParams's unit (tools/tu_map.py unit 1455): looks for a wall beside the player in the
// air, with a box of three quarters of the player's size put on the side the player faces. Keeps the lowest
// hit, a magnetic surface's hit, and the direction the player faced when the wall was found; `keep` leaves that
// state as it is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CBreakableTileGroup.h"
#include "game/CCharacterMovement.h"
#include "game/CollisionHit.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkGameManager.h"
#include "game/UnkHitArray_l9ebbd8.h"
#include "game/UnkShape.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU367.h"
#include "game/UnkTU372.h"
#include "game/UnkVec3Bits.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

struct UnkAirParams_l98d5a0;
struct UnkAirState_l989278;


bool fn_710098d5a0(UnkAirParams_l98d5a0* self);
extern void* g_unk_7101a85cd8[];  // the hit list's base vtable
extern void* g_unk_7101a864a0[];  // and its own

// Up to four hits, collected by the query.
struct UnkHitList_l989ef0 {
    void** vtable;
    u32 count;
    u8 storage[4 * sizeof(UnkHitEntry_l9ebbd8)];  // 0xc

    UnkHitList_l989ef0() : count(0) { vtable = g_unk_7101a864a0 + 2; }
    ~UnkHitList_l989ef0() {
        vtable = g_unk_7101a85cd8 + 2;
        for (u64 i = 0; i < count; ++i)
            begin()[i].~UnkHitEntry_l9ebbd8();
    }
    UnkHitEntry_l9ebbd8* begin() { return reinterpret_cast<UnkHitEntry_l9ebbd8*>(storage); }
    UnkHitEntry_l9ebbd8& operator[](u32 i) { return begin()[i]; }
};

struct UnkBounds_l989ef0 {
    base::math::CVector3D min;
    base::math::CVector3D max;
};

// The player's shape: slot 5 gives its bounds under a transform.
struct UnkQueryShape_l989ef0 {
    void** vtable;
    u8 xform[1];  // 0x8

    UnkBounds_l989ef0 GetBounds(const void* xf) {
        return reinterpret_cast<UnkBounds_l989ef0 (*)(UnkQueryShape_l989ef0*, const void*)>(vtable[5])(this, xf);
    }
};

struct UnkAirOwner_l989ef0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

// A navigation mesh cell, with the tile it stands for.
struct UnkCell_l989ef0 {
    u8 pad_0x0[0x68];
    void* tile;
};

struct UnkAirMovement_l989ef0 {
    void** vtable;
    u8 pad_0x8[0x3cc - 0x8];
    u32 mask;  // 0x3cc

    UnkNavMeshCell* CurrentCell() {
        return reinterpret_cast<UnkNavMeshCell* (*)(UnkAirMovement_l989ef0*)>(vtable[0x2d0 / 8])(this);
    }
};

struct UnkMovementOwner_b45a3;
// Whether the hit is one that does not count.
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);

struct UnkAirState_l989ef0 {
    u8 pad_0x0[0x30];
    UnkAirOwner_l989ef0* owner;        // 0x30
    UnkAirMovement_l989ef0* movement;  // 0x38
    u8 pad_0x40[0x1a0 - 0x40];
    bool has_wall;                     // 0x1a0
    base::math::Vector3 facing;        // 0x1a4, when the wall was found
    base::math::Vector3 lowest_point;  // 0x1b0
    UnkHitEntry_l9ebbd8 magnet_hit;    // 0x1c0
    bool has_magnet_hit;               // 0x208

    void ForgetWall() {
        has_wall = false;
        facing = base::math::Vector3(0.0f, 0.0f, 0.0f);
    }
};
static_assert(__builtin_offsetof(UnkAirState_l989ef0, has_magnet_hit) == 0x208, "layout");

static inline base::math::Vector3 Forward(const base::math::Matrix44& xf) {
    UnkVec3Bits column = UnkVec3Bits::CopyBits(xf.m[2], xf.m[6], xf.m[10]);
    return reinterpret_cast<const base::math::Vector3&>(column);
}

static inline f32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

inline f32 Dot_l989ef0(const UnkHitVec_ld5b268& a, const base::math::CVector3D& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline bool IsPerpendicular_l989ef0(const UnkHitVec_ld5b268& normal, const base::math::CVector3D& axis) {
    f32 dot = Dot_l989ef0(normal, axis);
    return dot - 0.1f <= 0.0f && dot + 0.1f >= 0.0f;
}

static inline bool IsSame(base::math::Vector3 a, const base::math::Vector3& b) {
    return IsNear(a.x, b.x) && IsNear(a.y, b.y) && IsNear(a.z, b.z);
}

static inline base::math::Matrix44 Identity() {
    base::math::Matrix44 xf = {};
    xf.m[15] = 1.0f;
    xf.m[10] = 1.0f;
    xf.m[5] = 1.0f;
    xf.m[0] = 1.0f;
    return xf;
}

static inline base::math::CVector2D Size(UnkShape* body) {
    UnkQueryShape_l989ef0* shape = reinterpret_cast<UnkQueryShape_l989ef0*>(body->field_0x158);
    UnkBounds_l989ef0 bounds = shape->GetBounds(shape->xform);
    return {bounds.max.x - bounds.min.x, bounds.max.y - bounds.min.y};
}

// The centre of a box `scale` times the body's size that stands on the side that `facing` points to.
static inline base::math::CVector2D WallCenter(UnkShape* body, const base::math::CVector2D& size, f32 scale,
                                               base::math::Vector3 facing) {
    base::math::Matrix44 xf = fn_7100d36a2c(body);
    return {size.x * scale * Sign(facing.x) * 0.5f + xf.m[3], xf.m[7]};
}

static inline UnkBox2D BoxAround(const base::math::CVector2D& center, const base::math::CVector2D& size) {
    UnkBox2D box;
    box.x0 = center.x - size.x * 0.5f;
    box.y0 = center.y - size.y * 0.5f;
    box.x1 = size.x * 0.5f + center.x;
    box.y1 = size.y * 0.5f + center.y;
    return box;
}

// The kind of the surface hit: 14 is a magnetic one.
static inline u32 SurfaceKind(const CollisionHit& hit) {
    return hit.field_0x40;
}

// Whether the player is in a cell of a type 7 tile.
static inline bool InTypeSevenTile(UnkAirMovement_l989ef0* movement) {
    UnkNavMeshCell* cell = movement->CurrentCell();
    if (!cell || !fn_71002b007c(cell))
        return false;
    void* tile = reinterpret_cast<UnkCell_l989ef0*>(cell)->tile;
    if (!tile)
        return false;
    UnkQueryObj* obj = fn_71002b37d8(tile);
    return obj && fn_7100c9e960(obj) == 7;
}

void fn_7100989ef0(UnkAirState_l989278* state, bool keep) {
    UnkAirState_l989ef0* self = reinterpret_cast<UnkAirState_l989ef0*>(state);
    if (!keep)
        self->has_magnet_hit = false;
    if (!fn_710098d5a0(reinterpret_cast<UnkAirParams_l98d5a0*>(self))) {
        if (!keep)
            self->ForgetWall();
        return;
    }

    base::math::Vector3 facing;
    facing = Forward(self->owner->xform.GetMatrix());
    bool turned = false;
    if (self->has_wall) {
        turned = !IsSame(facing, self->facing);
        facing = self->facing;
    }

    UnkShape* body = fn_7100976588(reinterpret_cast<UnkFlagged*>(self->movement));
    if (!body)
        return;

    base::math::CVector2D size = Size(body);
    base::math::CVector2D center = WallCenter(body, size, 0.75f, facing);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkBox2D box = BoxAround(center, base::math::CVector2D{size.x * 0.75f, size.y * 0.75f});
    UnkCollisionShape area;
    fn_7100d5e1f8(&area, &box);
    {
        UnkHitList_l989ef0 hits;
        if (QueryCollisionTreeForTransformedShapeOverlaps(tree, self->movement->mask,
                                                          reinterpret_cast<UnkShape*>(&area),
                                                          reinterpret_cast<const UnkMtx44*>(&(const base::math::Matrix44&)Identity()),
                                                          &hits, 1)) {
            bool blocked = false;
            u32 walls = 0;
            for (u32 i = 0; i < hits.count; ++i) {
                // The call below takes the entry untyped, from the same pointer the hit is read through.
                const void* entry = &hits[i];
                const UnkHitEntry_l9ebbd8& hit = *static_cast<const UnkHitEntry_l9ebbd8*>(entry);
                if (i == 0 || hit.point.y < self->lowest_point.y)
                    self->lowest_point = reinterpret_cast<const base::math::Vector3&>(hit.point);
                if ((hit.flags & 0x10) &&
                    !fn_71010dca80(reinterpret_cast<UnkMovementOwner_b45a3*>(self->movement), entry)) {
                    if (IsPerpendicular_l989ef0(hit.normal, base::math::CVector3D{0.0f, 1.0f, 0.0f})) {
                        ++walls;
                        blocked |= fabsf(hit.point.x - self->owner->xform.m[0][3]) + 1.0f < size.x * 0.5f;
                    } else if (turned) {
                        blocked |= !IsPerpendicular_l989ef0(hit.normal, base::math::CVector3D{1.0f, 0.0f, 0.0f});
                    }
                }
                if ((hit.flags & 0x40) && SurfaceKind(reinterpret_cast<const CollisionHit&>(hit)) == 14) {
                    if (!keep) {
                        self->ForgetWall();
                        self->has_magnet_hit = true;
                        if (&hit != &self->magnet_hit)
                            self->magnet_hit = hit;
                    }
                    break;
                }
            }
            blocked = blocked || InTypeSevenTile(self->movement);
            bool has_wall = self->has_wall;
            bool has_magnet_hit = self->has_magnet_hit;
            if (has_wall) {
                if (blocked || walls == 0 || has_magnet_hit) {
                    if (!keep)
                        self->ForgetWall();
                }
            } else if (!(walls < 2 || has_magnet_hit || blocked)) {
                if (!keep) {
                    self->facing = facing;
                    self->has_wall = true;
                }
            }
        } else if (!keep) {
            self->ForgetWall();
        }
    }
    fn_7100d5e2c8(&area);
}
