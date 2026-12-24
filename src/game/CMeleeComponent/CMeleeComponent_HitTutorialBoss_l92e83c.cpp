// CMeleeComponent unit (tools/tu_map.py unit 1421): the tutorial's melee against the big fist boss. Records the
// boss as what the melee met, plays the hit effect between the two and sends the boss its reaction, then points the
// melee camera at the hit. Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CName.h"
#include "base/global/CStrId.h"
#include "base/UnkMatrix44Words.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCameraComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CFXComponent.h"
#include "game/CMeleeComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMat4f.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkWeakRefAt.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CName;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMelee;
struct UnkGun_ovb0091;
struct UnkCommanderAI_l450950;
struct UnkBigFistAI_l3e84bc;
bool fn_710083e250(UnkGun_ovb0091* self, f32 value, bool flag);
void fn_71003e84bc(UnkBigFistAI_l3e84bc* self);

// The least and the greatest corner of a collision shape.
struct UnkBounds_l92e83c {
    f32 min_x, min_y;
    f32 max_x, max_y;
};

// A collision shape as this function reads it: its bounds, brought up to date when they are old.
struct UnkCollider_l92e83c {
    void** vtable;
    u8 pad_0x8[0x38];
    UnkBounds_l92e83c bounds;  // 0x40
    u8 pad_0x50[0x10];
    bool outdated;  // 0x60

    const UnkBounds_l92e83c& Bounds() {
        if (outdated)
            reinterpret_cast<void (*)(UnkCollider_l92e83c*)>(vtable[0x98 / 8])(this);
        return bounds;
    }
};

// The player's aim state.
struct UnkAim_l92e83c {
    u8 pad_0x0[0x570];
    bool field_0x570;
    u8 pad_0x571[0x120];
    bool field_0x691;
};

// The boss's AI component.
struct UnkBossAI_l92e83c {
    void** vtable;
    u8 pad_0x8[0x1795];
    bool field_0x179d;
    u8 pad_0x179e[0x146ac - 0x179e];
    f32 field_0x146ac;

    const base::reflection::CType* Class() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkBossAI_l92e83c*)>(vtable[0])(this);
    }
};
static_assert(__builtin_offsetof(UnkBossAI_l92e83c, field_0x146ac) == 0x146ac, "layout");

struct UnkActor_l92e83c {
    u8 pad_0x0[0x38];
    f32 transform[16];  // 0x38
    u8 pad_0x78[0x1c8];
    UnkBossAI_l92e83c* ai;  // 0x240
    u8 pad_0x248[0x38];
    void* effects;  // 0x280
    u8 pad_0x288[0x18];
    UnkCollisionContainer* collision;  // 0x2a0
    UnkGun_ovb0091* gun;               // 0x2a8
    UnkAim_l92e83c* aim;               // 0x2b0

    Vector3 Position() const { return Vector3(transform[3], transform[7], transform[11]); }
};
static_assert(__builtin_offsetof(UnkActor_l92e83c, aim) == 0x2b0, "layout");

// What a melee met: a kind, and for kind 1 the actor.
struct __attribute__((packed)) UnkMeleeTarget_l92e83c {
    u32 kind;
    UnkActor_l92e83c* actor;
};

struct UnkMelee_l92e83c {
    u8 pad_0x0[0x30];
    UnkActor_l92e83c* owner;  // 0x30
    u8 pad_0x38[0x60];
    bool second;  // 0x98
    u8 pad_0x99[0x47];
    UnkMeleeTarget_l92e83c target;  // 0xe0
};
static_assert(__builtin_offsetof(UnkMelee_l92e83c, target) == 0xe0, "layout");

// A reference-counted object a hit holds.
struct UnkHitRef_l92e83c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();
    u32 ref_count;
};

struct UnkHitSlot_l92e83c {
    UnkHitRef_l92e83c* ptr;
    UnkHitSlot_l92e83c() : ptr(nullptr) {}
    ~UnkHitSlot_l92e83c() {
        UnkHitRef_l92e83c* held = ptr;
        if (held && --held->ref_count == 0)
            held->Release();
    }
};

// A melee hit: the two colliders, an id, the point with its directions, and three values.
struct UnkHit_l92e83c {
    UnkHitSlot_l92e83c collider;
    UnkHitSlot_l92e83c attacker;
    u32 id;
    Vector3 point;
    Vector3 normal;
    Vector3 direction;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkHit_l92e83c()
        : id(0xffffffff), point(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f),
          field_0x38(0), field_0x3c(0), field_0x40(0) {}
};
static_assert(sizeof(UnkHit_l92e83c) == 0x48, "layout");

struct UnkCameraTarget_l92e83c {
    u8 pad_0x0[0xb4];
    Vector3 position;  // 0xb4
};

struct UnkCameraEntity_l92e83c {
    u8 pad_0x0[0x20];
    UnkXformNode node;  // 0x20
};

struct UnkCameraLink_l92e83c {
    u8 pad_0x0[0x130];
    UnkCameraTarget_l92e83c* target;  // 0x130
};

struct UnkCameraHolder_l92e83c {
    u8 pad_0x0[0x40];
    void* entity;  // 0x40

    const UnkXformNode* Node() const { return &static_cast<UnkCameraEntity_l92e83c*>(entity)->node; }
    const Vector3& Target() const { return static_cast<UnkCameraLink_l92e83c*>(entity)->target->position; }
};

struct UnkMeleeCamera_l92e83c {
    void** vtable;
    u8 pad_0x8[0x3c];
    Vector3 position;  // 0x44
    u8 pad_0x50[0x23f];
    bool field_0x28f;
    u8 pad_0x290[0x78];
    f32 distance;  // 0x308
    f32 field_0x30c;
    f32 field_0x310;

    void vf_0x138(f32 value, bool flag) {
        reinterpret_cast<void (*)(UnkMeleeCamera_l92e83c*, f32, bool)>(vtable[0x138 / 8])(this, value, flag);
    }
};
static_assert(__builtin_offsetof(UnkMeleeCamera_l92e83c, distance) == 0x308, "layout");

inline UnkActor_l92e83c* FindActor_710092e83c(UnkGameManager* manager, const CStrId& name) {
    u32 kind_value = g_unk_71727bebb8;  // read before the key, stored after it
    u64 key = name.data->Key();
    alignas(8) u32 kind = kind_value;
    return reinterpret_cast<UnkActor_l92e83c*>(fn_7100debbc8(manager, &key, &kind));
}

static inline UnkModelManager* ModelManager_710092e83c() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// Creates the effect of the path and places it.
static inline UnkFxObject_ovb0041* SpawnEffect_710092e83c(UnkModelManager* manager, const void* path, Vector3 position,
                                                          Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, 0, 1);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

// Hangs the effect on an actor.
static inline void AttachEffect_710092e83c(void* effects, UnkFxObject_ovb0041* fx, Vector3 offset, Vector3 rotation) {
    fn_710115217c(effects, fx, 0, 4, &CStrId::Empty(), reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), nullptr);
}

// The current camera when it is the melee camera.
static inline UnkMeleeCamera_l92e83c* MeleeCamera_710092e83c(UnkCameraHolder_l92e83c* holder) {
    UnkCameraCtrl* camera = fn_71010e2080(holder);
    if (camera && fn_710009d50c(camera->vf_0x0(), fn_7100927674()))
        return reinterpret_cast<UnkMeleeCamera_l92e83c*>(camera);
    return nullptr;
}

static inline void SendEvent_710092e83c(UnkActor_l92e83c* actor, const CName& event) {
    fn_7100d7c828(reinterpret_cast<UnkActor*>(actor), &event.hash, false);
}

void fn_710092e83c(void* component) {
    auto* self = static_cast<UnkMelee_l92e83c*>(component);
    self->second = false;
    UnkGameManager* manager = g_unk_7101d47310;
    UnkActor_l92e83c* boss = FindActor_710092e83c(manager, CStrId("SP_Bigfist_TutoMelee_bigfist", true));
    if (!boss)
        return;
    self->target.actor = boss;
    self->target.kind = 1;

    UnkHit_l92e83c hit;
    SetWeakRefAt0ToObjectHandle(
        reinterpret_cast<UnkWeakRefAt<0>*>(&hit),
        reinterpret_cast<UnkWeakTarget*>(
            fn_71008640a4(boss->collision, &static_cast<const CStrId&>(CStrId("R01_Forearm", true)))));
    fn_710092f0b4(reinterpret_cast<UnkWeakTargetSlot_A5_b63*>(&hit),
                  reinterpret_cast<UnkWeakTarget*>(
                      fn_71008640a4(self->owner->collision, &GameManagerIdTable().field_0x1778)));
    hit.id = 0xffffffff;
    hit.point = Vector3(11586.0f, -8048.0f, 51.0f);
    hit.normal = Vector3(-0.004f, 0.9999f, 0.0f);
    hit.direction = Vector3(0.78f, 0.62f, 0.0f);
    hit.field_0x38 = 0;
    hit.field_0x3c = 120;
    hit.field_0x40 = 0;

    const UnkBounds_l92e83c& bounds =
        reinterpret_cast<UnkCollider_l92e83c*>(fn_71008640a4(self->owner->collision, fn_710092dfd4(self->second)))
            ->Bounds();
    SendEvent_710092e83c(self->owner, CName("onmeleeattackcrazymetal"));

    // The effect plays at the edge of the melee's collider, on the side of the boss.
    Vector3 to_boss = boss->Position() - self->owner->Position();
    Vector3 direction = to_boss * (1.0f / (Length(to_boss) + 0.0001f));
    f32 width = bounds.max_x - bounds.min_x;
    f32 height = bounds.max_y - bounds.min_y;
    f32 radius = (width > height ? width : height) * 0.5f;
    Vector3 place = self->owner->Position() + direction * radius;
    f32 angle = atan2f(direction.y, direction.x);
    UnkModelManager* models = ModelManager_710092e83c();
    UnkFxObject_ovb0041* fx =
        SpawnEffect_710092e83c(models, &fn_710092f204(reinterpret_cast<UnkMelee*>(self), 2), place,
                               Vector3(0.0f, 0.0f, angle), Vector3(1.0f, 1.0f, 1.0f));

    // The hit point in the boss's own space.
    Vector3 offset = hit.point - boss->Position();
    UnkMatrix44Words inverse = CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(
        &fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(boss->transform))));
    fn_710007839c(reinterpret_cast<base::math::Matrix44*>(&inverse));
    offset = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&inverse), &offset);
    AttachEffect_710092e83c(boss->effects, fx, offset, Vector3(0.0f, 0.0f, angle));

    UnkAim_l92e83c* aim = self->owner->aim;
    aim->field_0x570 = true;
    fn_7100352b14(aim, reinterpret_cast<UnkActor*>(boss), true);
    aim->field_0x691 = true;
    fn_710083e250(self->owner->gun, 1.5f, true);

    UnkCameraHolder_l92e83c* holder = static_cast<UnkCameraHolder_l92e83c*>(fn_7100defcec(manager));
    Vector3 view = fn_7100206154(const_cast<UnkXformNode*>(holder->Node()));
    fn_7100450950(reinterpret_cast<UnkCommanderAI_l450950*>(holder));
    UnkMeleeCamera_l92e83c* camera = MeleeCamera_710092e83c(holder);
    if (!camera) {
        fn_71010e4168(holder, &GameManagerIdTable().field_0x1780, false);
        camera = MeleeCamera_710092e83c(holder);
    }
    if (camera) {
        camera->field_0x28f = true;
        camera->position = holder->Target();
        camera->distance = view.z + 80.0f;
        camera->field_0x30c = 53.0f;
        camera->field_0x310 = 0.96f;
        camera->vf_0x138(1.0f, false);
    }
    fn_7100df6cd0(manager, 0.01f, 0.13f);

    UnkBossAI_l92e83c* ai = boss->ai;
    if (ai && fn_710009d50c(ai->Class(), fn_71003e70dc())) {
        ai->field_0x179d = true;
        ai->field_0x146ac = 1.5f;
        fn_71003e84bc(reinterpret_cast<UnkBigFistAI_l3e84bc*>(ai));
    }
}
