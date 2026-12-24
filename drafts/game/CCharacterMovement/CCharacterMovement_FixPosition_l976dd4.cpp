// CCharacterMovement unit (1445): pushes `pos` out of whatever the shape (or the owner's own) overlaps in the
// collision tree, in up to `iterations` steps: each moves it by the shortest push along a hit's normal or straight
// back from the hit. True once nothing overlaps, with the last normal used.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharacterMovement/CTunableCharacterMovement.h"
#include "types.h"

using base::math::Vector3;

extern base::reflection::UnkTunable g_tunable_character_movement;

// As src/game/CCharacterMovement/CCharacterMovement_Push_l977338.cpp defines them.
struct UnkBox_l977338 {
    Vector3 field_0x0;  // 0x0
    Vector3 field_0xc;  // 0xc
};
Vector3 fn_7100977338(const Vector3& point, const Vector3& dir, const UnkBox_l977338& box);

struct UnkBox2D_l976dd4 {
    base::math::CVector2D min;
    base::math::CVector2D max;
};

// The shape pushed out: slot 0x10 releases it, 0x28 gives its bounds under its transform (+0x8), 0x30
// scales it and 0x40 makes a copy.
struct UnkPushShape_l976dd4 {
    void** vtable;
    u8 field_0x8[1];

    void Release() { reinterpret_cast<void (*)(UnkPushShape_l976dd4*)>(vtable[0x10 / 8])(this); }
    UnkBox_l977338 GetBounds(const void* xf) {
        return reinterpret_cast<UnkBox_l977338 (*)(UnkPushShape_l976dd4*, const void*)>(vtable[0x28 / 8])(this, xf);
    }
    void Scale(f32 factor) {
        reinterpret_cast<void (*)(UnkPushShape_l976dd4*, f32)>(vtable[0x30 / 8])(this, factor);
    }
    UnkPushShape_l976dd4* Clone() {
        return reinterpret_cast<UnkPushShape_l976dd4* (*)(UnkPushShape_l976dd4*)>(vtable[0x40 / 8])(this);
    }
};

struct UnkShapeOwner_l976dd4 {
    u8 pad_0x0[0x158];
    UnkPushShape_l976dd4* shape;  // 0x158
};

struct UnkMovement_l976dd4 {
    void** vtable;

    UnkShapeOwner_l976dd4* ShapeOwner() {
        return reinterpret_cast<UnkShapeOwner_l976dd4* (*)(UnkMovement_l976dd4*)>(vtable[0x2a8 / 8])(this);
    }
};

static inline void ReleaseRef_l976dd4(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

// The hits of a collision query (vtable g_unk_7101a23478), up to 8.
#pragma pack(push, 4)
struct UnkHitRecord_l976dd4 {
    UnkRefObject* first;
    UnkRefObject* second;
    u8 pad_0x10[0x4];
    Vector3 point;  // 0x14
    u8 pad_0x20[0xc];
    Vector3 normal;  // 0x2c
    u8 pad_0x38[0x10];
};
struct UnkHitList_l976dd4 {
    void** vtable;
    u32 count;
    u8 storage[8 * sizeof(UnkHitRecord_l976dd4)];  // 0xc

    UnkHitList_l976dd4() {
        vtable = g_unk_7101a23478 + 2;
        count = 0;
    }
    ~UnkHitList_l976dd4() {
        vtable = g_unk_7101a23478 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l976dd4(items()[i].second);
            ReleaseRef_l976dd4(items()[i].first);
        }
        count = 0;
    }

    UnkHitRecord_l976dd4* items() { return reinterpret_cast<UnkHitRecord_l976dd4*>(storage); }
    UnkHitRecord_l976dd4* begin() { return items(); }
    UnkHitRecord_l976dd4* end() { return items() + count; }
};
#pragma pack(pop)
static_assert(sizeof(UnkHitRecord_l976dd4) == 0x48, "record");

// Whether a push is a real one and shorter than `best`, by its larger component in the plane; `size` is that.
static inline bool IsShorter(const Vector3& push, f32 best, f32& size) {
    f32 ay = __builtin_fabsf(push.y);
    f32 ax = __builtin_fabsf(push.x);
    f32 sum = ax + ay;
    size = ax > ay ? ax : ay;
    return sum > 0.001f && size < best;
}

bool fn_7100976dd4(UnkMovement_l976dd4* self, Vector3* pos, Vector3* normal_out, u32 mask, UnkPushShape_l976dd4* shape,
                   u32 iterations) {
    Vector3 p = *pos;
    UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
    if (!world)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(world->field_0x820);
    if (!shape) {
        UnkShapeOwner_l976dd4* owner = self->ShapeOwner();
        shape = owner ? owner->shape : nullptr;
    }

    UnkBox_l977338 bounds = shape->GetBounds(shape->field_0x8);
    UnkCollisionShape area;
    {
        UnkBox2D_l976dd4 box;
        fn_710007b430(&box.min, reinterpret_cast<const base::math::CVector3D*>(&bounds.field_0x0));
        fn_710007b430(&box.max, reinterpret_cast<const base::math::CVector3D*>(&bounds.field_0xc));
        fn_7100d5e1f8(&area, reinterpret_cast<const UnkBox2D*>(&box));
    }
    UnkPushShape_l976dd4* probe = shape->Clone();
    probe->Scale(0.999f);
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(p);

    bool free = false;
    Vector3 normal(0.0f, 0.0f, 0.0f);
    if (iterations) {
        u32 step = 0;
        bool moved;
        do {
            xf.m[3] = p.x;
            xf.m[7] = p.y;
            xf.m[11] = p.z;
            free = true;
            if (!QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(probe),
                                                               reinterpret_cast<const UnkMtx44*>(&xf), nullptr, 1))
                break;

            moved = true;
            {
                UnkHitList_l976dd4 hits;
                if (QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(&area),
                                                                  reinterpret_cast<const UnkMtx44*>(&xf), &hits, 1)) {
                    moved = false;
                    if (hits.begin() == hits.end()) {
                        free = true;
                    } else {
                        free = false;
                        Vector3 push(0.0f, 0.0f, 0.0f);
                        f32 best =
                            reinterpret_cast<const CCharacterMovement::CTunableCharacterMovement&>(g_tunable_character_movement)
                                .fFixPositionDefaultTolerance;
                        for (UnkHitRecord_l976dd4* hit = hits.begin(); hit != hits.end(); ++hit) {
                            Vector3 to_hit = hit->point - p;
                            Vector3 offset = to_hit;
                            f32 size;
                            Vector3 along = fn_7100977338(offset, hit->normal, bounds);
                            if (IsShorter(along, best, size)) {
                                push = along;
                                best = size;
                                normal = hit->normal;
                                moved = true;
                            } else {
                                Vector3 away = fn_7100977338(offset, -to_hit, bounds);
                                if (IsShorter(away, best, size)) {
                                    push = away;
                                    best = size;
                                    moved = true;
                                }
                            }
                        }
                        if (moved) {
                            f32 length_sq = LengthSq(push);
                            if (length_sq > 0.0f) {
                                // A push shorter than one is taken at unit length.
                                Vector3 step_dir = push;
                                if (length_sq < 1.0f)
                                    step_dir = push * (1.0f / sqrtf(length_sq));
                                p = step_dir * 1.01f + p;
                            } else {
                                moved = false;
                            }
                        }
                    }
                }
            }
        } while (++step < iterations && moved && !free);
    }
    if (probe)
        probe->Release();
    fn_7100d5e2c8(&area);
    if (free) {
        *pos = p;
        if (normal_out)
            *normal_out = normal;
    }
    return free;
}
