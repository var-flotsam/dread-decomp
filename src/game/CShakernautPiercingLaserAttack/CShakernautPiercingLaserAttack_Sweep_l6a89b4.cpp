// CShakernautPiercingLaserAttack's unit: sweeps a circle of radius 10 along the laser and, on a hit, sends the
// player's life component a damage request unless the player is speed-boosting or shinesparking.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CCharClassAttackComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU365.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::reflection::CClass;

__attribute__((visibility("hidden"))) extern const u8 g_unk_710164a674[];
__attribute__((visibility("hidden"))) extern CStrId g_unk_7172705cd0;

struct UnkAbility;
struct UnkAbilitySet;
struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;

struct UnkHitRef_l6a89b4 {
    base::RefCounted* ptr;

    UnkHitRef_l6a89b4() : ptr(nullptr) {}
    ~UnkHitRef_l6a89b4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l6a89b4 {
    f32 x, y, z;
    UnkHitVec_l6a89b4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l6a89b4 {
    UnkHitRef_l6a89b4 object;
    UnkHitRef_l6a89b4 field_0x8;
    s32 id;
    UnkHitVec_l6a89b4 point;
    UnkHitVec_l6a89b4 field_0x20;
    UnkHitVec_l6a89b4 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l6a89b4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkSweepQuery_l6a89b4 {
    void** vtable;
    UnkCollisionHit_l6a89b4 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSweepQuery_l6a89b4(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSweepQuery_l6a89b4() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkLaserDamage_l6a89b4 {
    void* vtable;
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x11];
    bool field_0x21;
    u8 pad_0x22[0x8];
    bool field_0x2a;
    u8 pad_0x2b[0x89];
    u32 field_0xb4;
    u8 damage_id[0x8];  // 0xb8: a CStrId, released by the destructor
    u8 pad_0xc0[0x40];

    UnkLaserDamage_l6a89b4() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkLaserDamage_l6a89b4() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
    CStrId& DamageId() { return *reinterpret_cast<CStrId*>(damage_id); }
};
static_assert(sizeof(UnkLaserDamage_l6a89b4) == 0x100, "UnkLaserDamage_l6a89b4 layout");
static_assert(__builtin_offsetof(UnkLaserDamage_l6a89b4, field_0xb4) == 0xb4, "layout");

struct UnkLaserLife_l6a89b4 {
    void** vtable;

    void vf_0x188(UnkLaserDamage_l6a89b4* request) {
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

    s32 GetState() const {
        if (state == 7)
            return sub ? sub->state : 7;
        return state;
    }
};

struct UnkLaserTunables_l6a89b4 {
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

static inline CVector3D Scaled(f32 s, const CVector3D& v) {
    return CVector3D{s * v.x, s * v.y, s * v.z};
}

template <const CClass* (*GetClass)()>
static inline UnkLaserAbility_l6a89b4* FindAbility(UnkAbilitySet* abilities, const base::global::CStrId& id) {
    auto* ability = reinterpret_cast<UnkLaserAbility_l6a89b4*>(fn_71003012f8(abilities, id));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->vf_0x0(), GetClass()) ? ability : nullptr;
}

static inline bool InState6(UnkLaserAbility_l6a89b4* ability) {
    return ability && ability->GetState() == 6;
}

// True while the player is speed-boosting or shinesparking (either ability in state 6).
static inline bool IsBoosting(UnkActor* player) {
    auto* abilities = static_cast<UnkAbilitySet*>(player->field_0x2e0);
    if (!abilities)
        return false;
    UnkLaserAbility_l6a89b4* boost = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
    UnkLaserAbility_l6a89b4* spark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
    return InState6(boost) || InState6(spark);
}

void fn_71006a89b4(UnkPiercingLaserAttack_l6a89b4* self) {
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    UnkLavaDropsShape_A2_b71 shape(g_unk_710164a674, 10.0f);

    CVector2D start;
    CVector2D end;
    {
        const CVector3D pos = self->origin + self->dir;
        fn_710007b430(&start, &pos);
    }
    {
        const CVector3D target = Scaled(self->length, self->dir) + self->origin;
        fn_710007b430(&end, &target);
    }
    const CVector2D delta = end - start;

    Matrix44 xf = {{1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}};
    const CVector3D origin = self->origin;
    xf.m[3] = origin.x;
    xf.m[7] = origin.y;
    xf.m[11] = origin.z;

    UnkSweepQuery_l6a89b4 query(origin);

    if (SweepShapeAgainstCollisionTree(tree, 0x20, reinterpret_cast<UnkShape*>(&shape),
                                       reinterpret_cast<const UnkMtx44*>(&xf), reinterpret_cast<const Vec2*>(&delta),
                                       &query, false)) {
        UnkActor* player = fn_7100d7c990(self->owner);
        if (player && !IsBoosting(player)) {
            UnkLaserDamage_l6a89b4 request;
            request.DamageId() = g_unk_7172705cd0;
            AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
            fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                          reinterpret_cast<const UnkLaserTunables_l6a89b4*>(&g_tunable_char_class_attack_component)->damage);
            request.field_0xb4 = 0x400000;
            request.field_0x21 = false;
            request.field_0x2a = false;
            reinterpret_cast<UnkLaserLife_l6a89b4*>(fn_7100d7c990(self->owner)->field_0x1c0)->vf_0x188(&request);
        }
    }
}
