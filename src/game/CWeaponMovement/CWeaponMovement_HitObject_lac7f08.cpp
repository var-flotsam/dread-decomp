// CWeaponMovement unit (tools/tu_map.py unit 1624): a weapon movement's hit on an object. It tells the
// object's hit components, fills the damage request and hands the hit on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CWeaponMovement.h"
#include "game/DamageRequest.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU437.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The object's "ACTIVATABLE_BY_PROJECTILE" object (src/reflection_statics/).
struct UnkRefl_fn_710031cbd4;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cbd4>(void*);

struct UnkHitActor_lac7f08;
struct UnkHitData_lac7f08;

// A component of the struck object that is told of the hit.
struct UnkHitListener_lac7f08 {
    void** vtable;

    s32 Activate(UnkHitActor_lac7f08* owner, DamageRequest* request, UnkHitData_lac7f08* hit) {
        return reinterpret_cast<s32 (*)(UnkHitListener_lac7f08*, UnkHitActor_lac7f08*, DamageRequest*,
                                        UnkHitData_lac7f08*)>(vtable[0x168 / 8])(this, owner, request, hit);
    }
    s32 Hit(UnkHitActor_lac7f08* owner, DamageRequest* request, UnkHitData_lac7f08* hit) {
        return reinterpret_cast<s32 (*)(UnkHitListener_lac7f08*, UnkHitActor_lac7f08*, DamageRequest*,
                                        UnkHitData_lac7f08*)>(vtable[0x190 / 8])(this, owner, request, hit);
    }
    void Notify(DamageRequest* request) {
        reinterpret_cast<void (*)(UnkHitListener_lac7f08*, DamageRequest*)>(vtable[0x1f0 / 8])(this, request);
    }
};

// What changed in a transform, as flags in an 8-byte slot: bit 0 is its position.
struct alignas(8) UnkTransformChange_lac7f08 {
    u32 bits;

    explicit UnkTransformChange_lac7f08(u32 bits) : bits(bits) {}
};

// The actor that owns the movement, or the one it struck: a transform at 0x38 whose translation is at
// 0x44, 0x54 and 0x64.
struct UnkHitActor_lac7f08 {
    void** vtable;
    u8 pad_0x8[0x30];
    f32 transform[12];  // 0x38
    u8 pad_0x68[0x1b8 - 0x68];
    UnkHitListener_lac7f08* field_0x1b8;
    u8 pad_0x1c0[0x240 - 0x1c0];
    UnkHitListener_lac7f08* field_0x240;
    u8 pad_0x248[0x3b0 - 0x248];
    bool field_0x3b0;

    base::math::Vector3 Position() const { return base::math::Vector3(transform[3], transform[7], transform[11]); }

    void SetPosition(const base::math::Vector3& to) {
        const base::math::Vector3 position = to;
        transform[3] = position.x;
        transform[7] = position.y;
        transform[11] = position.z;
    }

    void SetTransform(const f32* to, const UnkTransformChange_lac7f08& change) {
        reinterpret_cast<void (*)(UnkHitActor_lac7f08*, const f32*, const UnkTransformChange_lac7f08&)>(
            vtable[0x118 / 8])(this, to, change);
    }
};
static_assert(__builtin_offsetof(UnkHitActor_lac7f08, field_0x240) == 0x240, "actor");
static_assert(__builtin_offsetof(UnkHitActor_lac7f08, field_0x3b0) == 0x3b0, "actor");

struct UnkHitRef_lac7f08 {
    u8 pad_0x0[0x10];
    void* object;  // 0x10
};

struct UnkHitData_lac7f08 {
    UnkHitRef_lac7f08* ref;
    u8 pad_0x8[0xc];
    base::math::Vector3 position;  // 0x14
    u8 pad_0x20[0xc];
    base::math::Vector3 normal;  // 0x2c
    u8 pad_0x38[0x4];
    u8 flags;  // 0x3c: bit 3 moves the owner to the hit, bit 4 says `normal` is set
};
static_assert(__builtin_offsetof(UnkHitData_lac7f08, flags) == 0x3c, "hit");

struct UnkMovementConfig_lac7f08 {
    u8 pad_0x0[0xec];
    bool move_owner_to_hit;  // 0xec
    bool allow_multiple_hits;  // 0xed
};

struct UnkMovement_lac7f08 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkHitActor_lac7f08* owner;  // 0x30
    u8 pad_0x38[0x8];
    base::math::Vector3 field_0x40;
    u8 pad_0x4c[0x348 - 0x4c];
    DamageRequest hit_damage;  // 0x348
    u8 pad_0x448[0x478 - 0x448];
    UnkMovementConfig_lac7f08* config;  // 0x478

    s32 ClassifyHit(UnkHitActor_lac7f08* object) {
        return reinterpret_cast<s32 (*)(UnkMovement_lac7f08*, UnkHitActor_lac7f08*)>(vtable[0x298 / 8])(this,
                                                                                                     object);
    }
    void OnHit(UnkHitActor_lac7f08* object, UnkHitData_lac7f08* hit) {
        reinterpret_cast<void (*)(UnkMovement_lac7f08*, UnkHitActor_lac7f08*, UnkHitData_lac7f08*)>(
            vtable[0x2a8 / 8])(this, object, hit);
    }
};
static_assert(__builtin_offsetof(UnkMovement_lac7f08, config) == 0x478, "movement");

static inline UnkHitListener_lac7f08* FindActivatable(UnkHitActor_lac7f08* object) {
    return reinterpret_cast<UnkHitListener_lac7f08*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_710031cbd4>(object));
}

// The request's vectors as the type the movement copies word by word.
static inline base::math::Vector3& AsVector3(base::math::CVector3D& v) {
    return reinterpret_cast<base::math::Vector3&>(v);
}

s32 fn_7100ac7f08(UnkGrappleBeamHit_ovb0047* self_, void* object_, UnkGrappleHitData_ovb0047* hit_, void* extra) {
    UnkMovement_lac7f08* self = reinterpret_cast<UnkMovement_lac7f08*>(self_);
    UnkHitActor_lac7f08* object = static_cast<UnkHitActor_lac7f08*>(object_);
    UnkHitData_lac7f08* hit = reinterpret_cast<UnkHitData_lac7f08*>(hit_);

    s32 result = 0;
    if (fn_7100ac79d8(self, object, hit)) {
        if (object && object->field_0x1b8) {
            result = object->field_0x1b8->Hit(self->owner, &self->hit_damage, hit);
            if (result == 0)
                result = 2;
        }
        if (UnkHitListener_lac7f08* listener = FindActivatable(object)) {
            result = listener->Activate(self->owner, &self->hit_damage, hit);
            if (result == 0)
                result = 2;
        }
        return result;
    }

    if (object) {
        if (object->field_0x1b8)
            result = object->field_0x1b8->Hit(self->owner, &self->hit_damage, hit);
        else if (fn_710034dd54(object))
            result = (self->hit_damage.field_0xb4 >> 12) & 2;
        if (object->field_0x240)
            object->field_0x240->Notify(&self->hit_damage);
    }
    if (UnkHitListener_lac7f08* listener = FindActivatable(object))
        result = listener->Activate(self->owner, &self->hit_damage, hit);
    if (result == 2)
        return result;

    base::math::Vector3 direction;
    if (hit->flags & 0x10)
        direction = hit->normal;
    else
        direction = Normalized(object->Position() - self->owner->Position());

    const base::math::Vector3 position = hit->position;
    const base::math::Vector3 from = self->field_0x40;
    self->hit_damage.field_0x68 = -1;
    AsVector3(self->hit_damage.position) = position;
    AsVector3(self->hit_damage.field_0x78) = from;
    AsVector3(self->hit_damage.direction) = direction;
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
        UnkHitActor_lac7f08* owner = self->owner;
        owner->SetPosition(hit->position);
        owner->SetTransform(owner->transform, UnkTransformChange_lac7f08(1));
        owner->field_0x3b0 = true;
    }
    if (!self->config->allow_multiple_hits)
        self->OnHit(object, hit);
    return result;
}
