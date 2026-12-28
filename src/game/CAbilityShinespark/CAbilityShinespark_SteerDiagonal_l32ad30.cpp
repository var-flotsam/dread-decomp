// CAbilityShinespark unit: steers a diagonal spark that touched something. A slope is followed through the shared
// steering helper; against a wall or a floor, segments from the body's centre and its two edges are cast towards
// the surface, and the spark stops when one of them hits something solid.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilityLayout.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMovementOwner_b45a3;
bool fn_71010dca80(UnkMovementOwner_b45a3* self, const void* arg);

__attribute__((visibility("hidden"))) extern const u8 g_unk_7101648eb0[];

struct UnkHitRef_l32ad30 {
    base::RefCounted* ptr;

    UnkHitRef_l32ad30() : ptr(nullptr) {}
    ~UnkHitRef_l32ad30() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l32ad30 {
    f32 x, y, z;
    UnkHitVec_l32ad30(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l32ad30 {
    UnkHitRef_l32ad30 object;
    UnkHitRef_l32ad30 field_0x8;
    s32 id;
    UnkHitVec_l32ad30 point;
    UnkHitVec_l32ad30 field_0x20;
    UnkHitVec_l32ad30 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l32ad30()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

// The hit query a segment test fills; it keeps the closest hit to its origin.
struct UnkSegmentHitQuery_l32ad30 {
    void** vtable;
    UnkCollisionHit_l32ad30 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentHitQuery_l32ad30(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentHitQuery_l32ad30() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l32ad30 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l32ad30(const Vector3& s, const Vector3& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkShinesparkContact_l32ad30 {
    u8 pad_0x0[0x14];
    CVector3D velocity;
};

struct UnkShinesparkHit_l32ad30 {
    u8 pad_0x0[0x2c];
    Vector3 normal;
};

struct UnkShinesparkMove_l32ad30 {
    u8 pad_0x0[0x3cc];
    u32 collision_mask;
};

struct UnkShinesparkOwner_l32ad30 {
    u8 pad_0x0[0x1f8];
    UnkShinesparkMove_l32ad30* move;
    UnkMovementOwner_b45a3* field_0x200;
};

struct UnkShinespark_l32ad30 : CAbility {
    u8 pad_0x390[0x3ac - 0x390];
    Vector3 direction;  // 0x3ac
};
static_assert(__builtin_offsetof(UnkShinespark_l32ad30, direction) == 0x3ac, "layout");

static inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vector3 operator-(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline Vector3 operator*(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

static inline f32 Sign(f32 value) {
    return static_cast<f32>(static_cast<s32>(value > 0.0f) - static_cast<s32>(value < 0.0f));
}

// Whether something solid stands in the spark's way along the surface: casts from the body's centre and its two
// edges, moved ahead a little in the spark's direction, towards the surface.
static inline bool IsBlockedAlongSurface(UnkShinespark_l32ad30* self, const Vector3* half, bool along_y, bool along_x,
                                         const Vector3* point, UnkShinesparkHit_l32ad30* hit) {
    Vector3 center = *point;
    Vector3 front;
    Vector3 back;
    Vector3 reach;
    if (along_x) {
        Vector3 edge(0.0f, half->y * 0.5f, 0.0f);
        front = center + edge;
        back = center - edge;
        reach = -hit->normal * (half->x + 1.0f);
        Vector3 ahead = Vector3(0.0f, 1.0f, 0.0f) * half->y * 0.3f;
        if (self->direction.y > 0.0f) {
            center = center + ahead;
            front = front + ahead;
        } else if (self->direction.y < 0.0f) {
            center = center - ahead;
            back = back - ahead;
        }
    } else {
        Vector3 edge(half->x * 0.5f, 0.0f, 0.0f);
        front = center + edge;
        back = center - edge;
        reach = -hit->normal * (half->y + 1.0f);
        Vector3 ahead = Vector3(1.0f, 0.0f, 0.0f) * half->x * 0.3f;
        if (self->direction.x > 0.0f) {
            center = center + ahead;
            front = front + ahead;
        } else if (self->direction.x < 0.0f) {
            center = center - ahead;
            back = back - ahead;
        }
    }

    UnkSegment_l32ad30 center_segment(center, center + reach);
    UnkSegment_l32ad30 front_segment(front, front + reach);
    UnkSegment_l32ad30 back_segment(back, back + reach);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkSegmentHitQuery_l32ad30 center_query(center);
    UnkSegmentHitQuery_l32ad30 front_query(front);
    UnkSegmentHitQuery_l32ad30 back_query(back);
    const u32 mask = OwnerOf<UnkShinesparkOwner_l32ad30>(self->component)->move->collision_mask;
    const bool center_hit =
        fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&center_segment), &center_query, 2);
    const bool front_hit = fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&front_segment), &front_query, 2);
    const bool back_hit = fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&back_segment), &back_query, 2);

    UnkMovementOwner_b45a3* movement = OwnerOf<UnkShinesparkOwner_l32ad30>(self->component)->field_0x200;
    if ((along_x && self->direction.y > 0.0f) || (along_y && self->direction.x > 0.0f))
        return (center_hit && !fn_71010dca80(movement, &center_query.hit)) ||
               (front_hit && !fn_71010dca80(movement, &front_query.hit));
    if ((along_x && self->direction.y < 0.0f) || (along_y && self->direction.x < 0.0f))
        return (center_hit && !fn_71010dca80(movement, &center_query.hit)) ||
               (back_hit && !fn_71010dca80(movement, &back_query.hit));
    return false;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710032ad30(UnkShinespark_l32ad30* self, UnkShinesparkContact_l32ad30* contact, const Vector3* half,
                   bool along_y, bool along_x, const Vector3* point, const void* box, UnkShinesparkHit_l32ad30* hit) {
    if (!along_y && !along_x) {
        if (Sign(hit->normal.x) == Sign(self->direction.x)) {
            const bool left = hit->normal.x < 0.0f;
            const f32 width = half->x;
            const f32 target = point->x + (left ? width : -width);
            const f32 rate = hit->normal.y > 0.0f ? 0.34906585f : 0.5235988f;
            fn_710032e678(self, reinterpret_cast<UnkShinesparkMotion*>(contact),
                          reinterpret_cast<UnkShinesparkInput*>(hit), g_unk_7101648eb0, target, width * 2.0f, rate);
        } else {
            contact->velocity = CVector3D{0.0f, 0.0f, 0.0f};
        }
    } else if (IsBlockedAlongSurface(self, half, along_y, along_x, point, hit)) {
        contact->velocity = CVector3D{0.0f, 0.0f, 0.0f};
    }
}
