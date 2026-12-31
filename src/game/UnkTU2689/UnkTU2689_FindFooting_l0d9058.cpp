// build-flags: debug-info
// CPlayerMovement's unit (tools/tu_map.py unit 2689): sweeps the player's shape a quarter step ahead of its
// movement and walks the contacts. A floor-like one either starts a hold on the tile fn_71010d9638 finds, or,
// when it lies beside the player's foot, is checked for room to stand on. Returns whether either worked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <float.h>
#include <math.h>

#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU1119.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkBreakableTile;
struct UnkMovement_l0d8fcc;
void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);

static inline void Release(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

// One contact of a sweep (0x48 bytes, packed in its list).
struct __attribute__((packed)) UnkSweepHit_l0d9058 {
    UnkRefObject* field_0x0;
    UnkRefObject* field_0x8;
    u8 pad_0x10[0x4];
    Vector3 point;  // 0x14
    u8 pad_0x20[0xc];
    f32 normal_x;  // 0x2c
    f32 normal_y;  // 0x30
    u8 pad_0x34[0x14];
};
static_assert(sizeof(UnkSweepHit_l0d9058) == 0x48, "UnkSweepHit_l0d9058 size");

// The sweep's contact list: up to ten contacts.
struct __attribute__((packed)) UnkSweepHits_l0d9058 {
    void** vtable;
    u32 count;
    u8 storage[10 * sizeof(UnkSweepHit_l0d9058)];  // the contacts, built in place

    UnkSweepHits_l0d9058() {
        vtable = g_unk_7101a6ba70 + 2;
        count = 0;
    }
    ~UnkSweepHits_l0d9058() {
        vtable = g_unk_7101a6ba70 + 2;
        for (u64 i = 0; i < count; i++) {
            Release(begin()[i].field_0x8);
            Release(begin()[i].field_0x0);
        }
        count = 0;
    }
    UnkSweepHit_l0d9058* begin() { return reinterpret_cast<UnkSweepHit_l0d9058*>(storage); }
    UnkSweepHit_l0d9058* end() { return begin() + count; }
};
static_assert(__builtin_offsetof(UnkSweepHits_l0d9058, storage) == 0xc, "layout");

struct UnkBox_l0d9058 {
    f32 min_x, min_y, min_z;
    f32 max_x, max_y, max_z;
};

struct UnkSweepShape_l0d9058 {
    void** vtable;
    u8 field_0x8[0x8];

    UnkBox_l0d9058 Bounds() {
        return reinterpret_cast<UnkBox_l0d9058 (*)(UnkSweepShape_l0d9058*, void*)>(vtable[0x28 / 8])(this, field_0x8);
    }
    f32 HalfWidth() {
        UnkBox_l0d9058 box = Bounds();
        return (box.max_x - box.min_x) * 0.5f;
    }
};

struct UnkSweepBody_l0d9058 {
    u8 pad_0x0[0x158];
    UnkSweepShape_l0d9058* shape;  // 0x158
};

struct UnkFootingOwner_l0d9058 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkHoldObject_l0d9058 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

// The contact the player holds on to (the fields of a sweep's contact, as fn_71010d9638 fills it).
struct UnkHold_l0d9058 {
    UnkHoldObject_l0d9058* object;
    u8 pad_0x8[0xc];
    Vector3 point;  // 0x14
    f32 normal_x;   // 0x20
    f32 normal_y;   // 0x24
};
static_assert(sizeof(UnkHold_l0d9058) == 0x28, "layout");

struct UnkFootingMovement_l0d9058 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkFootingOwner_l0d9058* owner;  // 0x30
    u8 pad_0x38[0xc1];
    bool hanging;  // 0xf9
    u8 pad_0xfa[0x12];
    f32 speed_x;  // 0x10c
    f32 speed_y;  // 0x110
    u8 pad_0x114[0x64];
    UnkHold_l0d9058 hold;  // 0x178
    u8 pad_0x1a0[0x60];
    f32 hold_time;  // 0x200
    u8 pad_0x204[0x1a4];
    bool field_0x3a8;
    u8 pad_0x3a9[0x23];
    u32 collision_mask;  // 0x3cc

    UnkSweepBody_l0d9058* vf_0x2a8() {
        return reinterpret_cast<UnkSweepBody_l0d9058* (*)(UnkFootingMovement_l0d9058*)>(vtable[0x2a8 / 8])(this);
    }
    bool vf_0x3b8() { return reinterpret_cast<bool (*)(UnkFootingMovement_l0d9058*)>(vtable[0x3b8 / 8])(this); }
    void vf_0x2b8() { reinterpret_cast<void (*)(UnkFootingMovement_l0d9058*)>(vtable[0x2b8 / 8])(this); }
    void vf_0x260() { reinterpret_cast<void (*)(UnkFootingMovement_l0d9058*)>(vtable[0x260 / 8])(this); }

    bool FindHold(u64* tile) {
        return fn_71010d9638(reinterpret_cast<UnkMove_b152*>(this), reinterpret_cast<UnkHitInfo_b152*>(&hold), tile);
    }
    // Whether a hold is in reach, or the last one is still being kept.
    bool CanHold() {
        u64 tile = 0;
        if (FindHold(&tile))
            return true;
        return hold.object && hold.object->field_0x10 && !(hold_time > 0.1f) && !field_0x3a8;
    }
    void SetHanging(bool value) {
        if (hanging != value) {
            hanging = value;
            vf_0x260();
        }
    }
    void StartHold(const u64& tile) {
        if (field_0x3a8) {
            field_0x3a8 = false;
            vf_0x2b8();
        }
        SetHanging(true);
        hold_time = 0.1f + FLT_EPSILON;
        fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(tile), 0, 0, false, false);
    }
};
static_assert(__builtin_offsetof(UnkFootingMovement_l0d9058, hold) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkFootingMovement_l0d9058, hold_time) == 0x200, "layout");
static_assert(__builtin_offsetof(UnkFootingMovement_l0d9058, collision_mask) == 0x3cc, "layout");

static inline const UnkMtx44* AsMtx(const UnkMatrix44_7100078c9c& m) {
    return reinterpret_cast<const UnkMtx44*>(&m);
}

bool fn_71010d9058(UnkMovement_l0d8fcc* movement) {
    auto* self = reinterpret_cast<UnkFootingMovement_l0d9058*>(movement);
    if (!self->CanHold())
        return false;
    UnkSweepBody_l0d9058* body = self->vf_0x2a8();
    if (!body)
        return false;

    CVector2D speed;
    speed.x = self->speed_x;
    speed.y = self->speed_y - 10.0f;
    f32 dx = speed.x * 0.25f;
    f32 dy = speed.y * 0.25f;
    CVector2D step;
    step.x = dx;
    step.y = dy;
    f32 length_sq = dx * dx + dy * dy;
    if (!(length_sq > FLT_EPSILON))
        return false;
    f32 inv = 1.0f / sqrtf(length_sq);
    const f32 move[2] = {dx, dy};
    f32 dir[2];
    for (u32 axis = 0; axis < 2; ++axis)
        dir[axis] = inv * move[axis];
    f32 dir_x = dir[0];
    f32 dir_y = dir[1];
    f32 back_x = dir_x * 15.0f;
    f32 back_y = dir_y * 15.0f;
    Vector3 start = self->owner->xform.GetTranslation();
    start.x -= back_x;
    start.y -= back_y;
    step.x = dx + back_x;
    step.y = dy + back_y;

    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    bool found = false;
    {
        UnkSweepHits_l0d9058 hits;
        if (SweepShapeAgainstCollisionTree(tree, self->collision_mask, reinterpret_cast<UnkShape*>(body->shape),
                                           AsMtx(BuildTranslationMatrixFromVec3(start)),
                                           reinterpret_cast<const Vec2*>(&step), &hits, false)) {
            for (UnkSweepHit_l0d9058* hit = hits.begin(); hit != hits.end(); ++hit) {
                if (!(hit->normal_y > -FLT_EPSILON))
                    continue;
                f32 side = dir_x < 0.0f ? 1.0f : -1.0f;
                u64 tile;
                if (!self->hanging && self->FindHold(&tile) && self->hold.normal_y <= FLT_EPSILON &&
                    !self->vf_0x3b8()) {
                    self->StartHold(tile);
                    return true;
                }
                f32 dist_x = fabsf(self->hold.point.x - hit->point.x);
                if (dist_x > 60.0f && dist_x < 140.0f && fabsf(self->hold.point.y - hit->point.y) < 5.0f) {
                    Vector3 stand = hit->point;
                    stand.x += side * (body->shape->HalfWidth() + 5.0f);
                    if (!QueryCollisionTreeForTransformedShapeOverlaps(
                            tree, self->collision_mask, reinterpret_cast<UnkShape*>(body->shape),
                            AsMtx(BuildTranslationMatrixFromVec3(stand)), nullptr, 0)) {
                        found = true;
                        break;
                    }
                }
            }
        }
        if (found)
            return true;
    }
    return false;
}
