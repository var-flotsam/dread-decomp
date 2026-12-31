// CSamusGunComponent's unit (tools/tu_map.py unit 1315): handles a shot reaching an actor. While holding, a hit on
// another actor's collision is refused (6), and so is a hit repeated within 0.2 seconds; otherwise it is listed. The
// actor's damage target may then stop it before it receives a damage request built from the hit, whose answer is
// returned.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/CSamusGunComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2523.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CSamusGunComponent.h"
#include "reflected/CSamusGunComponent/CTunableSamusGunComponent.h"
#include "types.h"

#include <new>

using base::reflection::ReflectedObject;

extern u64 g_unk_710164ad70;
extern u64 g_unk_710164ad78;

extern CSamusGunComponent::CTunableSamusGunComponent g_tunable_samus_gun_component;

struct UnkVec3_l85ab64 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkHitRequest_l85ab64 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    u8 pad_0x10[0x50];
    void* collider;  // 0x60
    s32 field_0x68;
    UnkVec3_l85ab64 point;  // 0x6c
    f32 field_0x78;
    f32 field_0x7c;
    u32 field_0x80;
    UnkVec3_l85ab64 normal;  // 0x84
    u32 field_0x90;
    u32 field_0x94;
    void* other;  // 0x98
    u8 pad_0xa0[0x14];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x48];

    UnkHitRequest_l85ab64() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkHitRequest_l85ab64() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }

    void SetContact(UnkVec3_l85ab64 at, UnkVec3_l85ab64 along) {
        field_0x68 = -1;
        point = at;
        field_0x78 = 0.0f;
        field_0x7c = 1.0f;
        field_0x80 = 0;
        normal = along;
        field_0x90 = 0;
        field_0x94 = 0x38;
    }
};
static_assert(sizeof(UnkHitRequest_l85ab64) == 0x100, "request layout");

struct UnkShotPart_l85ab64 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkCollider_l85ab64 {
    void** vtable;
    u8 pad_0x8[0x8];
    ReflectedObject* component;  // 0x10

    u32 GetFlags() { return reinterpret_cast<u32 (*)(UnkCollider_l85ab64*)>(vtable[0x58 / 8])(this); }
};

struct UnkShotRef_l85ab64 {
    u8 pad_0x0[0x10];
    UnkCollider_l85ab64* collider;  // 0x10
};

struct UnkShotHit_l85ab64 {
    UnkShotRef_l85ab64* ref;    // 0x0
    UnkShotPart_l85ab64* part;  // 0x8
    u8 pad_0x10[0x4];
    UnkVec3_l85ab64 point;  // 0x14
    u8 pad_0x20[0xc];
    UnkVec3_l85ab64 normal;  // 0x2c
};

struct UnkShotActor_l85ab64;

struct UnkDamageTarget_l85ab64 {
    void** vtable;

    s32 Damage(UnkHitRequest_l85ab64* request) {
        return reinterpret_cast<s32 (*)(UnkDamageTarget_l85ab64*, UnkHitRequest_l85ab64*)>(vtable[0x188 / 8])(this,
                                                                                                            request);
    }
    s32 Preview(UnkShotActor_l85ab64* by, UnkHitRequest_l85ab64* request, UnkShotHit_l85ab64* hit) {
        return reinterpret_cast<s32 (*)(UnkDamageTarget_l85ab64*, UnkShotActor_l85ab64*, UnkHitRequest_l85ab64*,
                                        UnkShotHit_l85ab64*)>(vtable[0x190 / 8])(this, by, request, hit);
    }
};

struct UnkShotActor_l85ab64 {
    u8 pad_0x0[0x1b8];
    UnkDamageTarget_l85ab64* damage_target;  // 0x1b8
    u8 pad_0x1c0[0x2a0 - 0x1c0];
    ReflectedObject* collision;  // 0x2a0
};

struct UnkCollisionComponent_l85ab64 : ReflectedObject {
    u8 pad_0x8[0x28];
    UnkShotActor_l85ab64* owner;  // 0x30
};

struct UnkGun_l85ab64 {
    void** vtable;

    f32 GetDamage() { return reinterpret_cast<f32 (*)(UnkGun_l85ab64*)>(vtable[0x180 / 8])(this); }
    f32 GetMultiplier() { return reinterpret_cast<f32 (*)(UnkGun_l85ab64*)>(vtable[0x188 / 8])(this); }
    u32 GetFlags() { return reinterpret_cast<u32 (*)(UnkGun_l85ab64*)>(vtable[0x198 / 8])(this); }
};

// One listed hit: whom it reached, an unset cell and when.
struct UnkShotRecord_l85ab64 {
    WeakHandle* handle;
    s32 cell_x;
    s32 cell_y;
    f32 time;

    UnkShotRecord_l85ab64(WeakHandle* target, f32 now) : handle(nullptr) {
        AssignRef(&handle, target);
        cell_x = kNoCell;
        cell_y = kNoCell;
        time = now;
    }

    static constexpr s32 kNoCell = -0x7fffffff - 1;
};

struct UnkSamusGun_l85ab64 {
    u8 pad_0x0[0x30];
    UnkShotActor_l85ab64* owner;  // 0x30
    u8 pad_0x38[0x174 - 0x38];
    f32 charge_needed;  // 0x174
    bool charging;      // 0x178
    u8 pad_0x179[3];
    f32 charge;  // 0x17c
    u8 pad_0x180[0x330 - 0x180];
    bool field_0x330;
    u8 pad_0x331[0xf];
    bool holding;  // 0x340
    u8 pad_0x341[7];
    base::global::CRntVector<UnkShotRecord_l85ab64> records;  // 0x348
};
static_assert(__builtin_offsetof(UnkSamusGun_l85ab64, records) == 0x348, "layout");

// A counted reference held for a scope.
struct UnkHandleRef_l85ab64 {
    WeakHandle* handle;

    UnkHandleRef_l85ab64() : handle(nullptr) {}
    void Set(WeakHandle* h) { AssignRef(&handle, h); }
    ~UnkHandleRef_l85ab64() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

static inline UnkGun_l85ab64* Gun(UnkSamusGun_l85ab64* self) {
    return static_cast<UnkGun_l85ab64*>(fn_710083cd30(reinterpret_cast<UnkComponent_710035131c*>(self)));
}

// The object as a collision component, or null when it is not one.
static inline UnkCollisionComponent_l85ab64* AsCollision(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_710085fc44())
               ? static_cast<UnkCollisionComponent_l85ab64*>(object)
               : nullptr;
}

static inline bool IsCharged(UnkSamusGun_l85ab64* self) {
    return self->charging && self->charge >= self->charge_needed;
}

static inline UnkWeakTarget* TargetOf(WeakHandle* handle) { return handle ? handle->target : nullptr; }

static inline void AddRecord(UnkSamusGun_l85ab64* self, WeakHandle* handle, f32 now) {
    base::global::CRntVector<UnkShotRecord_l85ab64>& records = self->records;
    u32 n = records.count;
    u32 capacity = records.capacity;
    if (capacity <= n && records.step != 0)
        capacity = records.GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_710085c338(reinterpret_cast<base::global::CRntVector<UnkGunShot_ovb0070>*>(&records), capacity);
    new (&records.data[records.count]) UnkShotRecord_l85ab64(handle, now);
    ++records.count;
}

// The damage target's first look at the hit; 2 stops it.
static inline s32 PreviewHit(UnkSamusGun_l85ab64* self, UnkDamageTarget_l85ab64* target, UnkShotHit_l85ab64* hit) {
    UnkHitRequest_l85ab64 request;
    request.flags = Gun(self)->GetFlags();
    return target->Preview(self->owner, &request, hit);
}

struct UnkSamusGun_l85b110;
s32 fn_710085ab64(UnkSamusGun_l85b110* gun, UnkActor* reached, void* contact) {
    UnkSamusGun_l85ab64* self = reinterpret_cast<UnkSamusGun_l85ab64*>(gun);
    UnkShotActor_l85ab64* actor = reinterpret_cast<UnkShotActor_l85ab64*>(reached);
    UnkShotHit_l85ab64* hit = static_cast<UnkShotHit_l85ab64*>(contact);
    UnkCollider_l85ab64* collider = hit->ref ? hit->ref->collider : nullptr;
    bool on_collision = false;
    if (collider && (collider->GetFlags() & 0x80))
        on_collision = true;
    s32 result = 0;
    if (collider && !on_collision) {
        if (collider->GetFlags() & 0x100)
            return 2;
    } else {
        if (self->holding) {
            UnkShotActor_l85ab64* hit_actor = on_collision ? AsCollision(collider->component)->owner : nullptr;
            result = 6;
            if (hit_actor == actor) {
                UnkHandleRef_l85ab64 handle;
                if (actor)
                    handle.Set(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
                f32 now = g_unk_7101d47310->field_0x2444;
                result = 0;
                if (!actor || !actor->collision ||
                    !fn_710009d50c(actor->collision->refl_GetDynamicClass(), fn_7100723914())) {
                    for (const UnkShotRecord_l85ab64& record : self->records) {
                        const UnkWeakTarget* listed = TargetOf(record.handle);
                        if (TargetOf(handle.handle) != listed)
                            continue;
                        if (record.cell_x != UnkShotRecord_l85ab64::kNoCell ||
                            record.cell_y != UnkShotRecord_l85ab64::kNoCell)
                            continue;
                        if (!self->holding || now - record.time < 0.2f) {
                            result = 6;
                            break;
                        }
                    }
                    if (result != 6)
                        AddRecord(self, handle.handle, now);
                }
            }
        }
        if (result != 6) {
            if (actor && actor->damage_target && PreviewHit(self, actor->damage_target, hit) == 2)
                return result;

            UnkHitRequest_l85ab64 request;
            request.SetContact(hit->point, hit->normal);
            request.collider = hit->ref ? hit->ref->collider : nullptr;
            request.other = hit->part ? hit->part->object : nullptr;
            AssignRef(&request.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
            if (self->holding) {
                fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), g_tunable_samus_gun_component.fScrewAttackDamage);
                request.flags = 0x40;
            } else {
                f32 damage = Gun(self)->GetDamage();
                damage *= Gun(self)->GetMultiplier();
                fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), damage);
                request.flags = Gun(self)->GetFlags();
                if (IsCharged(self))
                    request.flags |= 0x400;
                if (self->field_0x330)
                    request.flags |= 0x800000;
            }

            if (actor && actor->damage_target) {
                result = actor->damage_target->Damage(&request);
                if (result == 1 && (self->holding || IsCharged(self)))
                    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner),
                                  self->holding ? &g_unk_710164ad70 : &g_unk_710164ad78, false);
            }
            return result;
        }
    }
    return 6;
}
