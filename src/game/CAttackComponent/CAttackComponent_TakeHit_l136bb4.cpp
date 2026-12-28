// CAttackComponent unit (tools/tu_map.py unit 2706): handles a hit on an actor. Copies the hit's
// data, lets a speed booster or shinespark (or the Samus gun) absorb it, asks the actor's life
// component, then walks the listeners and runs the hit callback.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedDeferredSet.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityShinespark.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAttackComponent.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::ReflectedObject;

// The hit's data block (0x30 bytes), copied member by member.
struct UnkHitData_l136bb4 {
    u32 field_0x0;
    base::math::Vector3 pos;  // 0x4
    base::math::Vector3 dir;  // 0x10
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 flags;  // 0x2c

    UnkHitData_l136bb4& operator=(const UnkHitData_l136bb4& o) {
        field_0x0 = o.field_0x0;
        pos = o.pos;
        dir = o.dir;
        field_0x1c = o.field_0x1c;
        field_0x20 = o.field_0x20;
        field_0x24 = o.field_0x24;
        field_0x28 = o.field_0x28;
        flags = o.flags;
        return *this;
    }
};

struct UnkHitInfo_l136bb4 {
    u8 pad_0x0[0x60];
    UnkWeakTarget* field_0x60;
    UnkHitData_l136bb4 data;  // 0x68
};

struct UnkHitAbility_l136bb4;
s32 fn_710033c500(UnkHitAbility_l136bb4* self, UnkHitInfo_l136bb4* info);
s32 fn_710032d684(UnkHitAbility_l136bb4* self, UnkHitInfo_l136bb4* info);

// A reference-counted object: count at 8, destroyed through vtable slot 2.
struct UnkHitRef_l136bb4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 count;
};

struct UnkHitResult_l136bb4 {
    UnkHitRef_l136bb4* a;
    UnkHitRef_l136bb4* b;
    u8 pad_0x10[0x38];

    static void Release(UnkHitRef_l136bb4* p) {
        if (p && --p->count == 0)
            p->vf_0x10();
    }
    ~UnkHitResult_l136bb4() {
        Release(b);
        Release(a);
    }
};

// The settings of the request the gun gets (UnkTakumakuSettings, twelve words).
struct UnkHitShape_l136bb4 {
    s32 id;
    base::math::Vector3 pos;      // 0x4
    base::math::Vector3 neg_dir;  // 0x10
    base::math::Vector3 dir;      // 0x1c
    u32 field_0x28;
    u32 flags;

    UnkHitShape_l136bb4(s32 id_, base::math::Vector3 pos_, base::math::Vector3 neg_dir_, base::math::Vector3 dir_,
                        u32 field_0x28_, u32 flags_)
        : id(id_), pos(pos_), neg_dir(neg_dir_), dir(dir_), field_0x28(field_0x28_), flags(flags_) {}
};

struct UnkHitGun_l136bb4 {
    virtual const CClass* vf_0x0();
    u8 pad_0x8[0x328];
    bool field_0x330;
    u8 pad_0x331[0xf];
    bool field_0x340;
};
struct UnkSamusGun_l85b110;
struct UnkHit_l85b110;
s32 fn_710085b110(UnkSamusGun_l85b110* gun, UnkHit_l85b110* hit, void* request);

struct UnkHitLife_l136bb4;
struct UnkHitLifeVtable_l136bb4 {
    void* slots[0x31];
    s32 (*vf_0x188)(UnkHitLife_l136bb4* self, UnkHitInfo_l136bb4* info);
};
struct UnkHitLife_l136bb4 {
    UnkHitLifeVtable_l136bb4* vtable;
    u8 pad_0x8[0x4c];
    f32 field_0x54;
    u8 pad_0x58[0x18];
    s32 state;  // 0x70
};

struct UnkHitActor_l136bb4 {
    u8 pad_0x0[0x1b8];
    UnkHitLife_l136bb4* life;  // 0x1b8
    u8 pad_0x1c0[0xe8];
    UnkHitGun_l136bb4* gun;  // 0x2a8
    u8 pad_0x2b0[0x30];
    UnkAbilitySet* abilities;  // 0x2e0
};

struct UnkHitListener_l136bb4 {
    u8 pad_0x0[0x8];
    void* ctx;
    bool (*fn)(void* ctx, bool arg);
};

struct UnkAttackComponent_l136bb4;
struct UnkAttackComponentVtable_l136bb4 {
    void* slots[0x34];
    void (*vf_0x1a0)(UnkAttackComponent_l136bb4* self);
};
struct UnkAttackComponent_l136bb4 {
    UnkAttackComponentVtable_l136bb4* vtable;
    u8 pad_0x8[0x48];
    UnkHitData_l136bb4 hit;  // 0x50
    u8 pad_0x80[0x20];
    base::UnkCountedDeferredSet<void> targets;  // 0xa0
    void* callback_ctx;  // 0x120
    void (*callback)(void* ctx, UnkHitActor_l136bb4* actor, UnkHitInfo_l136bb4* info, f32 delta);  // 0x128
};
static_assert(__builtin_offsetof(UnkAttackComponent_l136bb4, callback) == 0x128, "layout");

template <const CClass* (*Getter)()>
static inline UnkHitAbility_l136bb4* CastAbility(UnkAbility* a) {
    ReflectedObject* obj = reinterpret_cast<ReflectedObject*>(a);
    if (!obj)
        return nullptr;
    return fn_710009d50c(obj->refl_GetDynamicClass(), Getter()) ? reinterpret_cast<UnkHitAbility_l136bb4*>(obj) : nullptr;
}

s32 fn_7101136bb4(UnkAttackComponent_l136bb4* self, UnkHitActor_l136bb4* actor, UnkHitInfo_l136bb4* info,
                  void* unused, UnkWeakTarget* source) {
    self->hit = info->data;
    if (!actor)
        return 0;
    UnkHitLife_l136bb4* life = actor->life;
    if (!life || life->state == 2)
        return 0;
    f32 before = life->field_0x54;

    if (UnkAbilitySet* abilities = actor->abilities) {
        UnkHitAbility_l136bb4* booster =
            CastAbility<fn_710033a31c>(fn_71003012f8(abilities, fn_710033b6a4()));
        UnkHitAbility_l136bb4* spark =
            CastAbility<fn_71003255a4>(fn_71003012f8(abilities, fn_7100327d14()));
        if (booster && fn_710033c4cc(reinterpret_cast<const UnkAbility_2f8da8*>(booster)) &&
            fn_710033c500(booster, info) == 1)
            return 6;
        if (spark && fn_710032d650(reinterpret_cast<const UnkAbility_2f8da8*>(spark)) &&
            fn_710032d684(spark, info) == 1)
            return 6;
    }

    UnkHitGun_l136bb4* gun = actor->gun;
    if (gun && fn_710009d50c(gun->vf_0x0(), fn_7100857564()) && (info->data.flags & 8) &&
        (gun->field_0x330 || gun->field_0x340)) {
        UnkHitShape_l136bb4 shape(-1, info->data.pos, -info->data.dir, info->data.dir, 0, 0x38);
        s32 r;
        {
            UnkHitResult_l136bb4 result;
            fn_71006d4d4c(reinterpret_cast<UnkTakumakuRequest*>(&result), source,
                          reinterpret_cast<const UnkTakumakuSettings*>(&shape), info->field_0x60);
            r = fn_710085b110(reinterpret_cast<UnkSamusGun_l85b110*>(gun), reinterpret_cast<UnkHit_l85b110*>(info), &result);
        }
        if (r == 6)
            return 6;
    }

    s32 r = life->vtable->vf_0x188(life, info);
    if (r != 1)
        return r;
    self->vtable->vf_0x1a0(self);
    base::UnkCountedDeferredWalk<void> walk(&self->targets);
    for (void** it = self->targets.items.data, **end = it + self->targets.items.count; it != end; ++it) {
        UnkHitListener_l136bb4* l = static_cast<UnkHitListener_l136bb4*>(*it);
        if (!l || !l->fn || !l->fn(l->ctx, true))
            fn_7101138188(&self->targets, l);
    }
    fn_710113831c(&walk);
    if (self->callback)
        self->callback(self->callback_ctx, actor, info, before - life->field_0x54);
    return 1;
}
