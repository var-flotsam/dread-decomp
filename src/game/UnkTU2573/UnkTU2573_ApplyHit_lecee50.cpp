// Unit 2573 (no reliable name): applies an attack to a hit actor. The actor's life component and its
// "activatable by projectile" object take the hit; the attack then keeps the hit's data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkTU1370.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;

struct UnkAttackData_b0258e;
struct UnkDamageReq_b0258e;
struct UnkDamageActor_b0258e;
struct UnkTU2573Owner;
struct UnkTU2573Actor;
struct UnkTU2573Source;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;

void fn_7100ecdcb0(UnkAttackData_b0258e* a, UnkDamageReq_b0258e* req, UnkDamageActor_b0258e* actor, const u32* pos,
                   const u32* dir, f32 value);
bool fn_7100ecf1ec(UnkTU2573Owner* self, UnkTU2573Actor* actor, UnkTU2573Source* source);

struct UnkHitReq_ecee50 {
    u8 pad_0x0[0xb4];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x48];

    UnkHitReq_ecee50() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkHitReq_ecee50() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkHitReq_ecee50) == 0x100, "layout");

struct UnkHitSource_ecee50 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkHitInfo_ecee50 {
    UnkHitSource_ecee50* source;  // 0x0
    u8 pad_0x8[0xc];
    Vector3 point;  // 0x14
    u8 pad_0x20[0xc];
    Vector3 normal;  // 0x2c
    u8 pad_0x38[4];
    u8 flags;  // 0x3c
};

struct UnkHitData_ecee50 {
    s32 id;
    Vector3 point;
    Vector3 direction;
    Vector3 normal;
    s32 field_0x28;
    s32 field_0x2c;
};

struct UnkHitAttack_ecee50 {
    u8 pad_0x0[0x28];
    WeakHandle* source;     // 0x28
    WeakHandle* other;      // 0x30
    UnkHitData_ecee50 hit;  // 0x38
    u8 pad_0x68[0x50];
    Vector3 direction;  // 0xb8
};

struct UnkHitLife_ecee50 {
    s32 Hit(void* a, UnkHitReq_ecee50* req, UnkHitInfo_ecee50* info) {
        return reinterpret_cast<s32 (*)(UnkHitLife_ecee50*, void*, UnkHitReq_ecee50*, UnkHitInfo_ecee50*)>(
            (*reinterpret_cast<void***>(this))[0x190 / 8])(this, a, req, info);
    }
};

struct UnkHitSecond_ecee50 {
    s32 Hit(void* a, UnkHitReq_ecee50* req, UnkHitInfo_ecee50* info) {
        return reinterpret_cast<s32 (*)(UnkHitSecond_ecee50*, void*, UnkHitReq_ecee50*, UnkHitInfo_ecee50*)>(
            (*reinterpret_cast<void***>(this))[0x168 / 8])(this, a, req, info);
    }
};

struct UnkHitActor_ecee50 {
    u8 pad_0x0[0x1b8];
    UnkHitLife_ecee50* life;  // 0x1b8
};

// The actor's "ACTIVATABLE_BY_PROJECTILE" object (src/reflection_statics/).
struct UnkRefl_fn_710031cbd4;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cbd4>(void*);

// The original's unit defines it, so the compiler knows it doesn't keep `result`'s address; noescape says so here.
void fn_7100ece124(UnkHitAttack_ecee50* self, UnkHitActor_ecee50* actor, const u32* pos, const u32* dir,
                   UnkHitInfo_ecee50* info, __attribute__((noescape)) s32* result);

static inline Vector3 Negate(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

// CLEANUP(steering): noescape on fn_7100ece124's result: keeps `result` in a register across the calls before it
// (goes once fn_7100ece124 matches in this file, which shows the compiler the same)
s32 fn_7100ecee50(UnkHitAttack_ecee50* self, UnkHitActor_ecee50* actor, const u32* pos, const u32* dir,
                  UnkHitInfo_ecee50* info, UnkWeakTarget* other) {
    s32 result = 0;
    UnkHitReq_ecee50 req;
    fn_7100ecdcb0(reinterpret_cast<UnkAttackData_b0258e*>(self), reinterpret_cast<UnkDamageReq_b0258e*>(&req),
                  reinterpret_cast<UnkDamageActor_b0258e*>(actor), reinterpret_cast<const u32*>(&g_unk_710164779c),
                  reinterpret_cast<const u32*>(&g_unk_710164779c), 0.0f);
    if (!fn_7100ed77a0(g_unk_71726af0b0)) {
        UnkHitLife_ecee50* life = nullptr;
        UnkHitSecond_ecee50* second = nullptr;
        if (actor) {
            life = actor->life;
            if (life)
                result = life->Hit(nullptr, &req, info);
            second = reinterpret_cast<UnkHitSecond_ecee50*>(
                base::reflection::refl_FindTyped<UnkRefl_fn_710031cbd4>(actor));
            if (second)
                result = second->Hit(nullptr, &req, info);
        }
        if (!life && !second && (req.flags & 0x1000))
            result = 1;
    }
    if (fn_7100ecf1ec(reinterpret_cast<UnkTU2573Owner*>(self), reinterpret_cast<UnkTU2573Actor*>(actor),
                      reinterpret_cast<UnkTU2573Source*>(info))) {
        if (result == 0)
            result = 2;
    } else if (result != 2) {
        const Vector3 point = info->point;
        const Vector3 direction = self->direction;
        const Vector3 normal = (info->flags & 0x10) ? info->normal : Negate(direction);
        self->hit = UnkHitData_ecee50{-1, point, direction, normal, 0, 0x38};
        AssignRef(&self->source, GetWeakHandle(info->source->target));
        AssignRef(&self->other, GetWeakHandle(other));
        fn_7100ece124(self, actor, pos, dir, info, &result);
    }
    return result;
}
