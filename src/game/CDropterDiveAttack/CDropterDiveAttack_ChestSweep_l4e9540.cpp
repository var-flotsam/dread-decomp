// CDropterDiveAttack's unit (tools/tu_map.py unit 778): whether a circle swept from the owner to 50 units past the
// target's "Chest001" point, level with the owner, hits a collider that belongs to the target's movement body.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkVec3fR;
void RoundVector3ComponentsHalfAwayFromZero(UnkVec3fR* v);

__attribute__((visibility("hidden"))) extern const u8 g_unk_7101649ca4[];

// The collider as the sweep's answer is checked: the groups it is in, kept in place.
struct UnkChestCollider_l4e9540 {
    u8 pad_0x0[0x164];
    u32 group_count;                            // 0x164
    alignas(8) u8 groups[4 * sizeof(void*)];  // 0x168

    void* const* begin() const { return reinterpret_cast<void* const*>(groups); }
    void* const* end() const { return begin() + group_count; }
};
static_assert(__builtin_offsetof(UnkChestCollider_l4e9540, groups) == 0x168, "layout");

// The object a hit refers to, counted; it holds the collider.
struct UnkChestHitObject_l4e9540 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    s32 ref_count;                       // 0x8
    UnkChestCollider_l4e9540* collider;  // 0x10
};

struct UnkChestHitRef_l4e9540 {
    UnkChestHitObject_l4e9540* ptr;

    UnkChestHitRef_l4e9540() : ptr(nullptr) {}
    ~UnkChestHitRef_l4e9540() {
        if (UnkChestHitObject_l4e9540* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkChestHit_l4e9540 {
    UnkChestHitRef_l4e9540 object;
    UnkChestHitRef_l4e9540 field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkChestHit_l4e9540()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkChestHit_l4e9540) == 0x48, "layout");

// The sweep's callback object: the first hit and where the sweep starts.
struct UnkChestQuery_l4e9540 {
    void** vtable;
    UnkChestHit_l4e9540 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkChestQuery_l4e9540(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkChestQuery_l4e9540() { vtable = g_unk_7101a20ed8 + 2; }
};

// The matrix of a collision object, through its vf_0x70.
static inline const Matrix44* MatrixOf_l4e9540(UnkCollisionObject* object) {
    return (*reinterpret_cast<const Matrix44* (***)(UnkCollisionObject*)>(object))[0x70 / 8](object);
}

static inline Vector3 Translation_l4e9540(const Matrix44* matrix) {
    return Vector3(matrix->m[3], matrix->m[7], matrix->m[11]);
}

static inline Vector3 Pos_l4e9540(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline Vector3 Scaled_l4e9540(f32 s, const Vector3& v) {
    return Vector3(s * v.x, s * v.y, s * v.z);
}

static inline void Flatten_l4e9540(CVector2D* out, const Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

static inline bool BelongsTo_l4e9540(const UnkChestCollider_l4e9540* collider, void* body) {
    if (collider->group_count == 0)
        return false;
    return std::find(collider->begin(), collider->end(), body) != collider->end();
}

bool fn_71004e9540(UnkDropterDive_ovb0132* self) {
    if (UnkActor* target = fn_7100d7c990(self->owner)) {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        CStrId name("Chest001", true);
        UnkCollisionObject* chest = fn_71008640a4(target->field_0x2a0, &name);
        bool at_target = target->field_0x210 || fn_71009e12d0(target->field_0x208);
        Vector3 aim = at_target ? Pos_l4e9540(target) : Translation_l4e9540(MatrixOf_l4e9540(chest));
        RoundVector3ComponentsHalfAwayFromZero(reinterpret_cast<UnkVec3fR*>(&aim));

        Vector3 from;
        from = Pos_l4e9540(self->owner);
        Vector3 delta = aim;
        delta.x -= from.x;
        delta.y -= from.y;
        delta.z -= from.z;
        f32 distance = Length(delta);
        delta.z = 0.0f;
        Vector3 dir = Normalized(delta);
        void* body = fn_71010d7a6c(target->field_0x200);
        if (body) {
            distance += 50.0f;
            CVector2D start;
            Flatten_l4e9540(&start, from);
            CVector2D end;
            Flatten_l4e9540(&end, Scaled_l4e9540(distance, dir) + from);
            CVector2D sweep = {end.x - start.x, end.y - start.y};

            UnkLavaDropsShape_A2_b71 circle(g_unk_7101649ca4, 40.0f);
            Matrix44 xf = {};
            xf.m[15] = 1.0f;
            xf.m[10] = 1.0f;
            xf.m[5] = 1.0f;
            xf.m[0] = 1.0f;
            xf.m[3] = from.x;
            xf.m[7] = from.y;
            xf.m[11] = from.z;
            UnkChestQuery_l4e9540 query(CVector3D{start.x, start.y, 0.0f});
            if (SweepShapeAgainstCollisionTree(tree, 0x80429, reinterpret_cast<UnkShape*>(&circle),
                                               reinterpret_cast<const UnkMtx44*>(&xf),
                                               reinterpret_cast<const Vec2*>(&sweep), &query, false)) {
                const UnkChestCollider_l4e9540* collider = query.hit.object.ptr->collider;
                if (BelongsTo_l4e9540(collider, body))
                    return true;
            }
        }
    }
    return false;
}
