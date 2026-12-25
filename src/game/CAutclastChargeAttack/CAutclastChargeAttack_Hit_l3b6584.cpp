// CAutclastChargeAttack's unit: while the charge lasts, counts its timer down, grows a rotated box in front
// of the owner and, when the player's body touches it (and the player is not speed-boosting or
// shinesparking), sends the player's life component a damage request.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "game_s2/WeakHandle.h"
#include "types.h"
#include <math.h>

using base::reflection::CClass;

struct UnkAbility;
struct UnkAbilitySet;
struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;
struct UnkLavaDropsShape_A2_b71;

struct UnkChargeTunable_l3b6584 {
    u8 pad_0x0[0x48];
    f32 duration;  // 0x48
};

struct UnkChargeDamageTunable_l3b6584 {
    u8 pad_0x0[0x30];
    f32 damage;  // 0x30
};

// The rotated box, built on the stack.
struct UnkChargeShape_l3b6584 {
    u64 storage[0xd8 / 8];

    explicit UnkChargeShape_l3b6584(const UnkRotatedShapeDesc_a48fe0& desc) {
        fn_7100d68324(reinterpret_cast<UnkRotatedShape_a48fe0*>(this), &desc);
    }
    ~UnkChargeShape_l3b6584() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
    UnkLavaDropsShape_A2_b71* Shape() { return reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this); }
};

struct UnkHitRef_l3b6584 {
    WeakHandle* ptr;

    UnkHitRef_l3b6584() : ptr(nullptr) {}
    ~UnkHitRef_l3b6584() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

struct UnkHitVec_l3b6584 {
    f32 x, y, z;

    UnkHitVec_l3b6584() {}
    UnkHitVec_l3b6584(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l3b6584& operator=(const UnkHitVec_l3b6584& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// The part of a contact the damage request takes over.
struct UnkHitInfo_l3b6584 {
    s32 id;
    UnkHitVec_l3b6584 point;
    UnkHitVec_l3b6584 field_0x10;
    UnkHitVec_l3b6584 normal;
    u32 field_0x28;
    u32 flags;

    // Left as the damage request's own constructor (fn_71008c0c74) sets it.
    UnkHitInfo_l3b6584() {}
    explicit UnkHitInfo_l3b6584(s32 id_)
        : id(id_), point(0.0f, 0.0f, 0.0f), field_0x10(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x28(0),
          flags(0) {}
    UnkHitInfo_l3b6584& operator=(const UnkHitInfo_l3b6584& o) {
        id = o.id;
        point = o.point;
        field_0x10 = o.field_0x10;
        normal = o.normal;
        field_0x28 = o.field_0x28;
        flags = o.flags;
        return *this;
    }};

struct UnkCollisionHit_l3b6584 {
    UnkHitRef_l3b6584 object;
    UnkHitRef_l3b6584 field_0x8;
    UnkHitInfo_l3b6584 info;  // 0x10
    u32 field_0x40;

    UnkCollisionHit_l3b6584() : info(-1), field_0x40(0) {}
};

// The contact the overlap test fills.
struct UnkHitQuery_l3b6584 {
    void** vtable;
    UnkCollisionHit_l3b6584 hit;

    UnkHitQuery_l3b6584() : vtable(g_unk_7101a20ed8 + 2) {}
    ~UnkHitQuery_l3b6584() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkHitQuery_l3b6584) == 0x50, "UnkHitQuery_l3b6584 layout");

struct UnkChargeDamage_l3b6584 {
    void* vtable;
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x12];
    bool field_0x2a;
    u8 pad_0x2b[0x35];
    void* hit_object;        // 0x60
    UnkHitInfo_l3b6584 hit;  // 0x68
    u8 pad_0x98[0x18];
    u32 field_0xb0;
    u8 pad_0xb4[0x14];
    u32 field_0xc8;
    u8 pad_0xcc[0x34];

    UnkChargeDamage_l3b6584() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkChargeDamage_l3b6584() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkChargeDamage_l3b6584) == 0x100, "UnkChargeDamage_l3b6584 layout");
static_assert(__builtin_offsetof(UnkChargeDamage_l3b6584, field_0xc8) == 0xc8, "layout");

struct UnkChargeLife_l3b6584 {
    void** vtable;

    void vf_0x188(UnkChargeDamage_l3b6584* request) {
        reinterpret_cast<void (*)(UnkChargeLife_l3b6584*, UnkChargeDamage_l3b6584*)>(vtable[0x188 / 8])(this,
                                                                                                    request);
    }
};

struct UnkChargeAbilityState_l3b6584 {
    u8 pad_0x0[0x10];
    s32 state;
};

struct UnkChargeAbility_l3b6584 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x18];
    UnkChargeAbilityState_l3b6584* sub;  // 0x20
    u8 pad_0x28[0x8c];
    s32 state;  // 0xb4

    s32 GetState() const {
        if (state == 7)
            return sub ? sub->state : 7;
        return state;
    }
};

struct UnkChargeOwnerRef_l3b6584 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkAutclastCharge_l3b6584 {
    f32 timer;                         // 0x0
    f32 length;                        // 0x4
    f32 height;                        // 0x8
    base::math::CVector2D center;      // 0xc
    f32 offset_x;                      // 0x14
    f32 offset_y;                      // 0x18
    f32 angle;                         // 0x1c
    UnkChargeOwnerRef_l3b6584* owner;  // 0x20

    UnkActor* Actor() const { return owner ? owner->actor : nullptr; }
};

template <const CClass* (*GetClass)()>
static inline UnkChargeAbility_l3b6584* FindAbility(UnkAbilitySet* abilities, const base::global::CStrId& id) {
    auto* ability = reinterpret_cast<UnkChargeAbility_l3b6584*>(fn_71003012f8(abilities, id));
    if (!ability)
        return nullptr;
    return fn_710009d50c(ability->vf_0x0(), GetClass()) ? ability : nullptr;
}

static inline bool InState6(UnkChargeAbility_l3b6584* ability) {
    return ability && ability->GetState() == 6;
}

// True while the player is speed-boosting or shinesparking (either ability in state 6).
static inline bool IsBoosting(UnkActor* player) {
    auto* abilities = static_cast<UnkAbilitySet*>(player->field_0x2e0);
    if (!abilities)
        return false;
    UnkChargeAbility_l3b6584* boost = FindAbility<fn_710033a31c>(abilities, fn_710033b6a4());
    UnkChargeAbility_l3b6584* spark = FindAbility<fn_71003255a4>(abilities, fn_7100327d14());
    return InState6(boost) || InState6(spark);
}

void fn_71003b6584(UnkAutclastCharge_l3b6584* self, f32 dt) {
    if (self->timer <= 0.0f || !self->Actor())
        return;
    f32 timer = self->timer - dt;
    self->timer = timer;
    const auto* tunable = reinterpret_cast<const UnkChargeTunable_l3b6584*>(&g_tunable_char_class_autclast_ai_component);
    f32 grown = self->length * (1.0f - timer / tunable->duration);
    f32 height = self->height;
    f32 angle = self->angle;

    UnkRotatedShapeDesc_a48fe0 desc;
    desc.center.x = self->center.x;
    desc.center.y = self->center.y;
    f32 length = grown < self->length ? grown : self->length;
    desc.axis_x = {cosf(angle), sinf(angle)};
    desc.axis_y = {-sinf(angle), cosf(angle)};
    desc.size = {length, height};
    desc.angle = angle;
    desc.field_0x24 = 0;
    UnkChargeShape_l3b6584 shape(desc);

    base::math::Vector3 offset(length * self->offset_x * 0.5f, length * self->offset_y * 0.5f, 0.0f);
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(offset);

    UnkActor* actor = self->Actor();
    if (!actor)
        return;
    UnkActor* player = fn_7100d7c990(actor);
    if (!player)
        return;
    void* body = fn_71010d7a6c(player->field_0x200);
    if (!body)
        return;

    UnkHitQuery_l3b6584 query;
    if (fn_7100d57ca0(shape.Shape(), &xf, body, &query, 0) && !IsBoosting(player)) {
        UnkChargeDamage_l3b6584 request;
        request.field_0xc8 = 1;
        request.field_0xb0 = 2;
        AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
        AssignRef(&request.target, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(player)));
        fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                      reinterpret_cast<const UnkChargeDamageTunable_l3b6584*>(&g_tunable_char_class_attack_component)->damage);
        request.hit_object = query.hit.object.ptr ? query.hit.object.ptr->target : nullptr;
        request.hit = query.hit.info;
        request.field_0x2a = false;
        reinterpret_cast<UnkChargeLife_l3b6584*>(fn_7100d7c990(self->Actor())->field_0x1c0)->vf_0x188(&request);
    }
}
