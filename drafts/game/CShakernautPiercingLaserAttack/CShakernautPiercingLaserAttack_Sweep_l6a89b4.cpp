// CShakernautPiercingLaserAttack's unit: sweeps a circle along the laser (from one step out to `length` out)
// and, on a hit, sends the owner's life component a damage request unless the player is speed boosting or
// shinesparking. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CCharClassAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CClass;

extern const u8 g_unk_710164a674[] __attribute__((visibility("hidden")));
extern CStrId g_unk_7172705cd0 __attribute__((visibility("hidden")));

struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;
struct UnkLavaDropsShape_A2_b71;
struct UnkAbility;
struct UnkAbilitySet;

// The swept circle.
struct UnkLaserShape_l6a89b4 {
    u8 raw[0xe0];

    UnkLaserShape_l6a89b4(const void* source, f32 size) {
        fn_7100d6169c(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this), source, size);
    }
    ~UnkLaserShape_l6a89b4() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
};

// Where the circle starts: an identity matrix moved to `t`.
struct UnkLaserTransform_l6a89b4 {
    f32 m[16];

    explicit UnkLaserTransform_l6a89b4(const CVector3D& t)
        : m{1.0f, 0.0f, 0.0f, t.x, 0.0f, 1.0f, 0.0f, t.y, 0.0f, 0.0f, 1.0f, t.z, 0.0f, 0.0f, 0.0f, 1.0f} {}
};

struct UnkLaserVec_l6a89b4 {
    f32 x, y, z;

    UnkLaserVec_l6a89b4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// The closest hit so far (0x48 bytes).
struct UnkLaserHit_l6a89b4 {
    UnkRefPtr object;
    UnkRefPtr field_0x8;
    s32 id;
    UnkLaserVec_l6a89b4 point;
    UnkLaserVec_l6a89b4 field_0x20;
    UnkLaserVec_l6a89b4 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkLaserHit_l6a89b4()
        : object{nullptr}, field_0x8{nullptr}, id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f), field_0x38(0), flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkLaserHit_l6a89b4) == 0x48, "UnkLaserHit_l6a89b4 layout");

// The sweep's callback object: the closest hit and the sweep's origin.
struct UnkLaserQuery_l6a89b4 {
    void** vtable;
    UnkLaserHit_l6a89b4 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkLaserQuery_l6a89b4(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkLaserQuery_l6a89b4() { vtable = g_unk_7101a20ed8 + 2; }
};

// The damage request (0x100 bytes).
struct UnkLaserDamage_l6a89b4 {
    void** vtable;
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x11];
    bool field_0x21;
    u8 pad_0x22[0x8];
    bool field_0x2a;
    u8 pad_0x2b[0x89];
    u32 field_0xb4;
    CStrId damage_id;  // 0xb8
    u8 pad_0xc0[0x40];

    UnkLaserDamage_l6a89b4() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkLaserDamage_l6a89b4() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
    void SetAmount(f32 amount) { fn_71008c1538(reinterpret_cast<UnkRequest*>(this), amount); }
};
static_assert(__builtin_offsetof(UnkLaserDamage_l6a89b4, field_0xb4) == 0xb4, "UnkLaserDamage_l6a89b4 layout");
static_assert(sizeof(UnkLaserDamage_l6a89b4) == 0x100, "UnkLaserDamage_l6a89b4 layout");

struct UnkLaserLife_l6a89b4 {
    void** vtable;

    void Receive(UnkLaserDamage_l6a89b4* request) {
        reinterpret_cast<void (*)(UnkLaserLife_l6a89b4*, UnkLaserDamage_l6a89b4*)>(vtable[0x188 / 8])(this, request);
    }
};

struct UnkLaserAbilityState_l6a89b4 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkLaserAbility_l6a89b4 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x18];
    UnkLaserAbilityState_l6a89b4* sub;  // 0x20
    u8 pad_0x28[0x8c];
    s32 state;  // 0xb4

    bool IsActive() const {
        s32 s = state;
        if (s == 7) {
            if (!sub)
                return false;
            s = sub->state;
        }
        return s == 6;
    }
};

struct UnkAttackTunables_l6a89b4 {
    u8 pad_0x0[0x3c8];
    f32 damage;
};

struct UnkPiercingLaserAttack_l6a89b4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x64];
    CVector3D origin;  // 0x74
    u8 pad_0x80[0xc];
    CVector3D dir;  // 0x8c
    f32 length;     // 0x98
};

static inline CVector3D Add(const CVector3D& a, const CVector3D& b) {
    CVector3D r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline CVector3D Scale(const CVector3D& v, f32 s) {
    CVector3D r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    return r;
}

static inline CVector2D Sub(const CVector2D& a, const CVector2D& b) {
    CVector2D r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    return r;
}

// The point `v` seen in the plane the collision works in.
static inline void Project(CVector2D* out, const CVector3D& v) {
    fn_710007b430(out, &v);
}

template <const CClass* (*GetClass)()>
static inline UnkLaserAbility_l6a89b4* FindAbility(UnkAbilitySet* abilities, const base::global::CStrId& id) {
    UnkLaserAbility_l6a89b4* a = reinterpret_cast<UnkLaserAbility_l6a89b4*>(fn_71003012f8(abilities, id));
    if (!a)
        return nullptr;
    return fn_710009d50c(a->vf_0x0(), GetClass()) ? a : nullptr;
}

static inline bool IsCharging(UnkActor* actor) {
    UnkAbilitySet* abilities = static_cast<UnkAbilitySet*>(actor->field_0x2e0);
    if (!abilities)
        return false;
    UnkLaserAbility_l6a89b4* boost = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
    UnkLaserAbility_l6a89b4* spark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
    if (boost && boost->IsActive())
        return true;
    return spark && spark->IsActive();
}

void fn_71006a89b4(UnkPiercingLaserAttack_l6a89b4* self) {
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkLaserShape_l6a89b4 shape(g_unk_710164a674, 10.0f);
    CVector2D from;
    Project(&from, Add(self->origin, self->dir));
    CVector2D to;
    Project(&to, Add(Scale(self->dir, self->length), self->origin));
    CVector2D delta = Sub(to, from);
    UnkLaserTransform_l6a89b4 xf(self->origin);
    UnkLaserQuery_l6a89b4 query(self->origin);
    if (SweepShapeAgainstCollisionTree(tree, 0x20, reinterpret_cast<UnkShape*>(&shape),
                                       reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta),
                                       &query, false)) {
        UnkActor* actor = fn_7100d7c990(self->owner);
        if (actor && !IsCharging(actor)) {
            UnkLaserDamage_l6a89b4 request;
            request.damage_id = g_unk_7172705cd0;
            AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
            request.SetAmount(reinterpret_cast<const UnkAttackTunables_l6a89b4&>(g_unk_7172716160).damage);
            request.field_0xb4 = 0x400000;
            request.field_0x21 = false;
            request.field_0x2a = false;
            reinterpret_cast<UnkLaserLife_l6a89b4*>(fn_7100d7c990(self->owner)->field_0x1c0)->Receive(&request);
        }
    }
}
