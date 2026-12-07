// CWeaponMovement unit (tools/tu_map.py unit 1624): a weapon movement's hit on an object. It lets the
// object's hit components take the damage request, fills the request (source, target, point, direction)
// and hands it on to the movement's own handlers. Names and layouts are placeholders.
#include <math.h>

#include "game/CWeaponMovement.h"
#include "game/DamageRequest.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkWeaponHitActor;
struct UnkWeaponHitData;

struct UnkWeaponHitPoint {
    f32 x;
    f32 y;
    f32 z;
};

static inline UnkWeaponHitPoint operator-(const UnkWeaponHitPoint& a, const UnkWeaponHitPoint& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

// A component of the struck object that is told of the hit.
struct UnkWeaponHitComponent {
    void** vtable;

    s32 OnHitAt0x168(UnkWeaponHitActor* owner, DamageRequest* request, UnkWeaponHitData* hit) {
        return reinterpret_cast<s32 (*)(UnkWeaponHitComponent*, UnkWeaponHitActor*, DamageRequest*,
                                        UnkWeaponHitData*)>(vtable[0x168 / 8])(this, owner, request, hit);
    }
    s32 OnHitAt0x190(UnkWeaponHitActor* owner, DamageRequest* request, UnkWeaponHitData* hit) {
        return reinterpret_cast<s32 (*)(UnkWeaponHitComponent*, UnkWeaponHitActor*, DamageRequest*,
                                        UnkWeaponHitData*)>(vtable[0x190 / 8])(this, owner, request, hit);
    }
    void NotifyAt0x1f0(DamageRequest* request) {
        reinterpret_cast<void (*)(UnkWeaponHitComponent*, DamageRequest*)>(vtable[0x1f0 / 8])(this, request);
    }
};

UnkWeaponHitComponent* fn_710031cbd4(void* object);

// The actor that owns the movement, or the one it struck: a transform at 0x38 whose translation is at
// 0x44, 0x54 and 0x64.
struct UnkWeaponHitActor {
    void** vtable;
    u8 pad_0x8[0x30];
    f32 transform[12];  // 0x38
    u8 pad_0x68[0x1b8 - 0x68];
    UnkWeaponHitComponent* field_0x1b8;
    u8 pad_0x1c0[0x240 - 0x1c0];
    UnkWeaponHitComponent* field_0x240;
    u8 pad_0x248[0x3b0 - 0x248];
    bool field_0x3b0;

    UnkWeaponHitPoint Position() const { return {transform[3], transform[7], transform[11]}; }

    void SetTransform(const f32* to, const s32* mode) {
        reinterpret_cast<void (*)(UnkWeaponHitActor*, const f32*, const s32*)>(vtable[0x118 / 8])(this, to, mode);
    }
};
static_assert(__builtin_offsetof(UnkWeaponHitActor, field_0x240) == 0x240, "actor");
static_assert(__builtin_offsetof(UnkWeaponHitActor, field_0x3b0) == 0x3b0, "actor");

struct UnkWeaponHitRef {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkWeaponHitData {
    UnkWeaponHitRef* ref;
    u8 pad_0x8[0xc];
    base::math::CVector3D position;  // 0x14
    u8 pad_0x20[0xc];
    base::math::CVector3D normal;  // 0x2c
    u8 pad_0x38[0x4];
    u8 flags;  // 0x3c: bit 3 moves the owner to the hit, bit 4 says `normal` is set
};
static_assert(__builtin_offsetof(UnkWeaponHitData, flags) == 0x3c, "hit");

struct UnkWeaponMovementConfig {
    u8 pad_0x0[0xec];
    bool move_owner_to_hit;  // 0xec
    bool keep_hit_to_self;   // 0xed
};

struct UnkWeaponMovement {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkWeaponHitActor* owner;  // 0x30
    u8 pad_0x38[0x8];
    base::math::CVector3D field_0x40;
    u8 pad_0x4c[0x348 - 0x4c];
    DamageRequest hit_damage;  // 0x348
    u8 pad_0x448[0x478 - 0x448];
    UnkWeaponMovementConfig* config;  // 0x478

    s32 ClassifyHit(UnkWeaponHitActor* object) {
        return reinterpret_cast<s32 (*)(UnkWeaponMovement*, UnkWeaponHitActor*)>(vtable[0x298 / 8])(this, object);
    }
    void OnHit(UnkWeaponHitActor* object, UnkWeaponHitData* hit) {
        reinterpret_cast<void (*)(UnkWeaponMovement*, UnkWeaponHitActor*, UnkWeaponHitData*)>(vtable[0x2a8 / 8])(
            this, object, hit);
    }
};
static_assert(__builtin_offsetof(UnkWeaponMovement, config) == 0x478, "movement");

s32 fn_7100ac7f08(UnkGrappleBeamHit_ovb0047* self_, void* object_, UnkGrappleHitData_ovb0047* hit_, void* extra) {
    UnkWeaponMovement* self = reinterpret_cast<UnkWeaponMovement*>(self_);
    UnkWeaponHitActor* object = static_cast<UnkWeaponHitActor*>(object_);
    UnkWeaponHitData* hit = reinterpret_cast<UnkWeaponHitData*>(hit_);

    s32 result;
    if (fn_7100ac79d8(self, object, hit)) {
        result = 0;
        if (object && object->field_0x1b8) {
            result = object->field_0x1b8->OnHitAt0x190(self->owner, &self->hit_damage, hit);
            if (result == 0)
                result = 2;
        }
        if (UnkWeaponHitComponent* component = fn_710031cbd4(object)) {
            result = component->OnHitAt0x168(self->owner, &self->hit_damage, hit);
            if (result == 0)
                result = 2;
        }
        return result;
    }

    result = 0;
    if (object) {
        if (object->field_0x1b8)
            result = object->field_0x1b8->OnHitAt0x190(self->owner, &self->hit_damage, hit);
        else if (fn_710034dd54(object))
            result = (self->hit_damage.field_0xb4 >> 12) & 2;
        else
            result = 0;
        if (object->field_0x240)
            object->field_0x240->NotifyAt0x1f0(&self->hit_damage);
    }
    if (UnkWeaponHitComponent* component = fn_710031cbd4(object))
        result = component->OnHitAt0x168(self->owner, &self->hit_damage, hit);
    if (result == 2)
        return result;

    base::math::CVector3D direction;
    if (hit->flags & 0x10) {
        direction = hit->normal;
    } else {
        UnkWeaponHitPoint delta = object->Position() - self->owner->Position();
        f32 scale = 1.0f / (sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) + 0.0001f);
        direction = {delta.x * scale, delta.y * scale, delta.z * scale};
    }

    self->hit_damage.field_0x68 = -1;
    self->hit_damage.position = hit->position;
    self->hit_damage.field_0x78 = self->field_0x40;
    self->hit_damage.direction = direction;
    self->hit_damage.field_0x90 = 0.0f;
    self->hit_damage.field_0x94 = 0x38;
    self->hit_damage.field_0x60 = hit->ref ? hit->ref->object : nullptr;
    AssignRef(&self->hit_damage.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
    AssignRef(&self->hit_damage.target, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(object)));
    self->hit_damage.field_0x98 = extra;

    s32 kind = self->ClassifyHit(object);
    if (kind == 11)
        return 1;
    if (kind == 6)
        return 2;

    if (self->config->move_owner_to_hit && (hit->flags & 0x8)) {
        UnkWeaponHitActor* owner = self->owner;
        owner->transform[3] = hit->position.x;
        owner->transform[7] = hit->position.y;
        owner->transform[11] = hit->position.z;
        s32 mode = 1;
        owner->SetTransform(owner->transform, &mode);
        owner->field_0x3b0 = true;
    }
    if (!self->config->keep_hit_to_self)
        self->OnHit(object, hit);
    return result;
}
