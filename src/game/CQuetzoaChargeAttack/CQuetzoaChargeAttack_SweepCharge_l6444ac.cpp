// CQuetzoaChargeAttack's unit: sweeps the owner's collision shape from `from` along the charge direction,
// writes the stop point to `out` and tells whether something solid is there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "game/CAbilityShinespark.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

struct UnkQuetzoaPart_l64b884;
UnkTree* fn_710110c498(UnkQuetzoaPart_l64b884* part);

struct UnkChargeVec_l644148 {
    f32 x, y, z;
};

struct UnkChargeAnim_l644148 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkQuetzoaChargeAttack_l644148;

struct UnkChargeVtable_l644148 {
    void* pad_0x0[22];
    UnkChargeAnim_l644148** (*vf_0xb0)(UnkQuetzoaChargeAttack_l644148* self);
};

struct UnkQuetzoaChargeAttack_l644148 {
    const UnkChargeVtable_l644148* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    UnkChargeVec_l644148 origin;  // 0x30
};

struct UnkChargeTunable_l6444ac {
    u8 pad_0x0[0x24];
    f32 speed;  // 0x24
};
extern UnkChargeTunable_l6444ac g_tunable_char_class_quetzoa_charge_attack;

// What the hit object refers to: its flags come from a virtual call (0x10: solid).
struct UnkChargeCollider_l6444ac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 Flags();  // vf_0x58
};

struct UnkChargeHitObject_l6444ac : base::RefCounted {
    UnkChargeCollider_l6444ac* collider;  // 0x10
};

struct UnkChargeHitRef_l6444ac {
    UnkChargeHitObject_l6444ac* ptr;

    UnkChargeHitRef_l6444ac() : ptr(nullptr) {}
    ~UnkChargeHitRef_l6444ac() {
        if (UnkChargeHitObject_l6444ac* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkChargeHitVec_l6444ac {
    f32 x, y, z;
    UnkChargeHitVec_l6444ac(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkChargeHit_l6444ac {
    UnkChargeHitRef_l6444ac object;
    UnkChargeHitRef_l6444ac field_0x8;
    s32 id;
    UnkChargeHitVec_l6444ac point;
    UnkChargeHitVec_l6444ac field_0x20;
    UnkChargeHitVec_l6444ac normal;
    f32 fraction;  // 0x38: how far along the sweep the hit is
    u32 flags;
    u32 field_0x40;

    UnkChargeHit_l6444ac()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), fraction(0),
          flags(0), field_0x40(0) {}
};

// The hit query the sweep fills.
struct UnkChargeSweepQuery_l6444ac {
    void** vtable;
    UnkChargeHit_l6444ac hit;
    bool field_0x50;

    UnkChargeSweepQuery_l6444ac() {
        vtable = g_unk_7101a23590 + 2;
        field_0x50 = false;
    }
    ~UnkChargeSweepQuery_l6444ac() { vtable = g_unk_7101a20ed8 + 2; }
};

// What fn_7100976588 returns: the collider whose shape is at +0x158.
struct UnkChargeBody_l6444ac {
    u8 pad_0x0[0x158];
    UnkShape* shape;
};

struct UnkChargeFlagged_l6444ac {
    u8 pad_0x0[0x3cc];
    u32 mask;
};

// A circle collision shape.
struct UnkChargeCircle_l6444ac {
    u8 raw[0xb0];

    explicit UnkChargeCircle_l6444ac(f32 radius) {
        fn_7100d61664(this);
        fn_7100d618f8(reinterpret_cast<UnkSphereShape_ovb0135*>(this), radius);
    }
    ~UnkChargeCircle_l6444ac() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};

static inline UnkChargeVec_l644148 Add(const UnkChargeVec_l644148& a, const UnkChargeVec_l644148& b) {
    UnkChargeVec_l644148 sum = {a.x + b.x, a.y + b.y, a.z + b.z};
    return sum;
}

static inline UnkChargeVec_l644148 Scale(const UnkChargeVec_l644148& v, f32 s) {
    UnkChargeVec_l644148 scaled = {v.x * s, v.y * s, v.z * s};
    return scaled;
}

// How far the charge moves: the direction's x and y scaled by the tunable's speed.
static inline base::math::CVector2D ChargeDelta(const base::math::CVector3D* dir) {
    f32 speed = g_tunable_char_class_quetzoa_charge_attack.speed;
    base::math::CVector2D flat;
    fn_710007b430(&flat, dir);
    base::math::CVector2D delta;
    delta.x = speed * flat.x;
    delta.y = speed * flat.y;
    return delta;
}

// The matrix's copy is element by element.
static inline void Assign(UnkMatrix44_7100078c9c& out, const UnkMatrix44_7100078c9c& in) {
    for (s32 i = 0; i < 16; ++i)
        out.m[i] = in.m[i];
}

bool fn_71006444ac(UnkQuetzoaChargeAttack_l644148* self, const UnkChargeVec_l644148* from,
                   const UnkChargeVec_l644148* dir, UnkChargeVec_l644148* out) {
    UnkActor* actor = self->owner;
    UnkQuetzoaPart_l64b884* part = static_cast<UnkQuetzoaPart_l64b884*>(actor->field_0x240);
    UnkFlagged* flagged = static_cast<UnkFlagged*>(actor->field_0x218);
    UnkChargeBody_l6444ac* body =
        flagged ? reinterpret_cast<UnkChargeBody_l6444ac*>(fn_7100976588(flagged)) : nullptr;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);
    if (!part || !body || !tree)
        return false;

    u32 mask = reinterpret_cast<UnkChargeFlagged_l6444ac*>(flagged)->mask;
    UnkChargeSweepQuery_l6444ac query;
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(*reinterpret_cast<const base::math::Vector3*>(from));
    base::math::CVector2D delta = ChargeDelta(reinterpret_cast<const base::math::CVector3D*>(dir));

    bool hit = SweepShapeAgainstCollisionTree(tree, mask, body->shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                              reinterpret_cast<const Vec2*>(&delta), &query, false);
    if (fn_710110c498(part))
        hit |= SweepShapeAgainstCollisionTree(fn_710110c498(part), mask, body->shape,
                                              reinterpret_cast<const UnkMtx44*>(&xf),
                                              reinterpret_cast<const Vec2*>(&delta), &query, false);
    if (!hit)
        return false;

    UnkChargeVec_l644148 offset = {delta.x, delta.y, 0.0f};
    reinterpret_cast<base::math::Vector3&>(*out) = reinterpret_cast<const base::math::Vector3&>(*from) + reinterpret_cast<const base::math::Vector3&>(offset) * query.hit.fraction;

    UnkChargeHitObject_l6444ac* object = query.hit.object.ptr;
    if (object && object->collider && (object->collider->Flags() & 0x10))
        return true;

    UnkChargeCircle_l6444ac circle(150.0f);
    Assign(xf, BuildTranslationMatrixFromVec3(*reinterpret_cast<const base::math::Vector3*>(out)));
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x10, reinterpret_cast<UnkShape*>(&circle),
                                                         reinterpret_cast<const UnkMtx44*>(&xf), nullptr, 0);
}
