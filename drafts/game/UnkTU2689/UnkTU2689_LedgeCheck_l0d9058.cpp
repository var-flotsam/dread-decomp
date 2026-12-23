// UnkTU2689 (CPlayerMovement's unit): fn_71010d9058 sweeps the movement's shape a step along its motion and
// walks the contacts: a floor-like one either starts a hold on what fn_71010d9638 finds, or, beside the
// player, is checked for room to stand. Returns whether one did. Names and layouts are placeholders.
#include <float.h>
#include <math.h>
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkBreakableTile;
void fn_7100c9fe00(UnkBreakableTile* self, s32 kind, s32 mode, bool flag, bool force);
extern char g_unk_7101a6ba70[];

static inline void Release(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

// One contact of a sweep (0x48 bytes, packed in its list).
struct __attribute__((packed)) UnkSweepHit_l0d9058 {
    UnkRefObject* field_0x0;
    UnkRefObject* field_0x8;
    u8 pad_0x10[0x4];
    base::math::Vector3 point;  // 0x14
    u8 pad_0x20[0xc];
    f32 normal_x;  // 0x2c
    f32 normal_y;  // 0x30
    u8 pad_0x34[0x14];
};
static_assert(sizeof(UnkSweepHit_l0d9058) == 0x48, "UnkSweepHit_l0d9058 size");

// The sweep's contact list: up to ten contacts.
struct __attribute__((packed)) UnkSweepHits_l0d9058 {
    char* vtable;
    u32 count;
    UnkSweepHit_l0d9058 hits[10];

    UnkSweepHits_l0d9058() {
        vtable = g_unk_7101a6ba70 + 0x10;
        count = 0;
    }
    ~UnkSweepHits_l0d9058() {
        vtable = g_unk_7101a6ba70 + 0x10;
        for (u64 i = 0; i < count; i++) {
            Release(hits[i].field_0x8);
            Release(hits[i].field_0x0);
        }
        count = 0;
    }
    UnkSweepHit_l0d9058* begin() { return &hits[0]; }
    UnkSweepHit_l0d9058* end() { return &hits[count]; }
};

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
};

struct UnkSweepBody_l0d9058 {
    u8 pad_0x0[0x158];
    UnkSweepShape_l0d9058* shape;  // 0x158
};

struct UnkLedgeOwner_l0d9058 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkLedgeHit_l0d9058 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkLedge_l0d9058 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkLedgeOwner_l0d9058* owner;  // 0x30
    u8 pad_0x38[0xc1];
    bool hanging;  // 0xf9
    u8 pad_0xfa[0x12];
    f32 field_0x10c;
    f32 field_0x110;
    u8 pad_0x114[0x64];
    UnkLedgeHit_l0d9058* hit;  // 0x178
    u8 pad_0x180[0xc];
    f32 field_0x18c;
    f32 field_0x190;
    u8 pad_0x194[0x8];
    f32 field_0x19c;
    u8 pad_0x1a0[0x60];
    f32 hold_time;  // 0x200
    u8 pad_0x204[0x1a4];
    bool field_0x3a8;
    u8 pad_0x3a9[0x23];
    u32 collision_mask;  // 0x3cc

    UnkSweepBody_l0d9058* Body() {
        return reinterpret_cast<UnkSweepBody_l0d9058* (*)(UnkLedge_l0d9058*)>(vtable[0x2a8 / 8])(this);
    }
    bool vf_0x3b8() { return reinterpret_cast<bool (*)(UnkLedge_l0d9058*)>(vtable[0x3b8 / 8])(this); }
    void vf_0x2b8() { reinterpret_cast<void (*)(UnkLedge_l0d9058*)>(vtable[0x2b8 / 8])(this); }
    void vf_0x260() { reinterpret_cast<void (*)(UnkLedge_l0d9058*)>(vtable[0x260 / 8])(this); }

    bool FindHold(u64* out) {
        return fn_71010d9638(reinterpret_cast<UnkMove_b152*>(this), reinterpret_cast<UnkHitInfo_b152*>(&hit), out);
    }
    // Whether a hold is in reach, or one is still being kept.
    bool CanHold() {
        u64 found = 0;
        if (FindHold(&found))
            return true;
        return hit && hit->field_0x10 && !(hold_time > 0.1f) && !field_0x3a8;
    }
    void SetHanging(bool value) {
        if (hanging != value) {
            hanging = value;
            vf_0x260();
        }
    }
};
static_assert(__builtin_offsetof(UnkLedge_l0d9058, hit) == 0x178, "UnkLedge_l0d9058 layout");
static_assert(__builtin_offsetof(UnkLedge_l0d9058, hold_time) == 0x200, "UnkLedge_l0d9058 layout");
static_assert(__builtin_offsetof(UnkLedge_l0d9058, collision_mask) == 0x3cc, "UnkLedge_l0d9058 layout");

static inline const UnkMtx44* AsMtx(const UnkMatrix44_7100078c9c& m) {
    return reinterpret_cast<const UnkMtx44*>(&m);
}

// Half the width of the shape's bounds.
static inline f32 HalfWidth_l0d9058(UnkSweepShape_l0d9058* shape) {
    UnkBox_l0d9058 box = shape->Bounds();
    return (box.max_x - box.min_x) * 0.5f;
}

bool fn_71010d9058(UnkLedge_l0d9058* self) {
    if (!self->CanHold())
        return false;
    UnkSweepBody_l0d9058* body = self->Body();
    if (!body)
        return false;

    f32 fall = self->field_0x110 + -10.0f;
    f32 dx = self->field_0x10c * 0.25f;
    f32 dy = fall * 0.25f;
    base::math::CVector2D delta;
    delta.x = dx;
    delta.y = dy;
    f32 length_sq = dx * dx + dy * dy;
    if (!(length_sq > FLT_EPSILON))
        return false;
    f32 inv = 1.0f / sqrtf(length_sq);
    f32 dir_x = inv * dx;
    f32 dir_y = inv * dy;
    f32 back_x = dir_x * 15.0f;
    f32 back_y = dir_y * 15.0f;
    UnkLedgeOwner_l0d9058* owner = self->owner;
    base::math::Vector3 start(owner->x - back_x, owner->y - back_y, owner->z);
    delta.x = dx + back_x;
    delta.y = dy + back_y;

    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    UnkTree* tree = sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
    UnkSweepHits_l0d9058 hits;
    s32 result = 0;
    if (SweepShapeAgainstCollisionTree(tree, self->collision_mask, reinterpret_cast<UnkShape*>(body->shape),
                                       AsMtx(BuildTranslationMatrixFromVec3(start)),
                                       reinterpret_cast<const Vec2*>(&delta), &hits, false)) {
        for (UnkSweepHit_l0d9058* it = hits.begin(); it != hits.end(); ++it) {
            if (!(it->normal_y > -FLT_EPSILON))
                continue;
            f32 side = dir_x < 0.0f ? 1.0f : -1.0f;
            u64 tile;
            if (!self->hanging && self->FindHold(&tile) && self->field_0x19c <= FLT_EPSILON && !self->vf_0x3b8()) {
                if (self->field_0x3a8) {
                    self->field_0x3a8 = false;
                    self->vf_0x2b8();
                }
                self->SetHanging(true);
                self->hold_time = 0.1f + FLT_EPSILON;
                fn_7100c9fe00(reinterpret_cast<UnkBreakableTile*>(tile), 0, 0, false, false);
                result = 1;
                break;
            }
            f32 dist_x = fabsf(self->field_0x18c - it->point.x);
            if (dist_x > 60.0f && dist_x < 140.0f && fabsf(self->field_0x190 - it->point.y) < 5.0f) {
                base::math::Vector3 stand = it->point;
                stand.x += side * (HalfWidth_l0d9058(body->shape) + 5.0f);
                if (!QueryCollisionTreeForTransformedShapeOverlaps(
                        tree, self->collision_mask, reinterpret_cast<UnkShape*>(body->shape),
                        AsMtx(BuildTranslationMatrixFromVec3(stand)), nullptr, 0)) {
                    result = 1;
                    break;
                }
            }
        }
    }
    return result;
}
