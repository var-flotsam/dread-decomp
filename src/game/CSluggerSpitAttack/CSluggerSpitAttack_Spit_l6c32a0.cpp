// CSluggerSpitAttack's unit (unit 1060): spawns the spit projectile the slugger's character class names,
// aims its projectile movement and keeps a weak handle to it, or drops it when it cannot be aimed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct alignas(8) UnkSpitDefType_l6c32a0 {
    u32 id;
};

// An object with a character class at +0x10 (the AI component, the movement component).
struct UnkComponent_l6c32a0 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* charclass;  // +0x10
};

// The slugger AI's character class: vtable slot 0xd8 names the projectile to spawn.
struct UnkSluggerAIClass_l6c32a0 {
    void** vtable;

    const CStrId& ProjectileId() {
        return *reinterpret_cast<const CStrId* (*)(UnkSluggerAIClass_l6c32a0*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkSpitAttack_l6c32a0 {
    void** vtable;
    UnkActor* actor;  // +0x8
};

// A spawned entity: its movement component at +0x1f0.
struct UnkSpitEntity_l6c32a0 {
    void** vtable;
    u8 pad_0x8[0x1e8];
    ReflectedObject* movement;  // +0x1f0

    // vtable slot 0xd0: places the entity at `pos`.
    void SetPosition(const base::math::Vector3& pos, bool flag) {
        reinterpret_cast<void (*)(UnkSpitEntity_l6c32a0*, const base::math::Vector3&, bool)>(vtable[0xd0 / 8])(this, pos, flag);
    }
};

// The projectile movement's character class: the speed scale at +0xd4.
struct UnkProjectileMovementClass_l6c32a0 {
    u8 pad_0x0[0xd4];
    f32 field_0xd4;
};

struct UnkProjectileMovement_l6c32a0 {
    void** vtable;
    u8 pad_0x8[0x38];
    base::math::Vector3 direction;  // +0x40
    u8 pad_0x4c[0x30];
    f32 field_0x7c;
    u8 pad_0x80[0x88];
    f32 field_0x108;
    u8 pad_0x10c[0x464];
    bool field_0x570;

    // vtable slot 0x290: the actor that shot it.
    void SetOwner(UnkActor* owner) {
        reinterpret_cast<void (*)(UnkProjectileMovement_l6c32a0*, UnkActor*)>(vtable[0x290 / 8])(this, owner);
    }
    // vtable slot 0x2c0: starts it.
    void Start() { reinterpret_cast<void (*)(UnkProjectileMovement_l6c32a0*)>(vtable[0x2c0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkProjectileMovement_l6c32a0, field_0x570) == 0x570, "layout");

// Whether `obj` is of the class `Get` returns (the object's class is read first).
template <const base::reflection::CClass* (*Get)()>
inline bool IsA_l6c32a0(ReflectedObject* obj) {
    const base::reflection::CClass* cls = obj->refl_GetDynamicClass();
    return fn_710009d50c(cls, Get());
}

// The id of the projectile the slugger's character class names, or the empty id.
static inline const CStrId& ProjectileId(UnkSpitAttack_l6c32a0* self) {
    if (UnkActor* actor = self->actor) {
        UnkComponent_l6c32a0* ai = static_cast<UnkComponent_l6c32a0*>(actor->field_0x240);
        if (ai && IsA_l6c32a0<fn_71006c577c>(ai)) {
            ReflectedObject* charclass = ai->charclass;
            if (charclass && IsA_l6c32a0<fn_71006c4de4>(charclass))
                return reinterpret_cast<UnkSluggerAIClass_l6c32a0*>(charclass)->ProjectileId();
        }
    }
    return g_empty_str_id;
}

bool fn_71006c32a0(UnkSpitAttack_l6c32a0* self, const base::math::Vector3& position, const base::math::Vector3& direction,
                   WeakHandle** out, f32 speed, f32 height) {
    CStrId id(ProjectileId(self));
    UnkProjectileMovementClass_l6c32a0* movement_class = nullptr;
    // The spawned object as the entity it is and as the factory returned it, when it is an entity.
    bool is_entity = false;
    UnkSpitEntity_l6c32a0* entity = nullptr;
    UnkPowerUpLifeEntry_b52* object = nullptr;
    UnkPowerUpLifeEntry_b52* spawned = nullptr;
    UnkProjectileMovement_l6c32a0* movement = nullptr;
    if (id.data != &g_string_pool->empty) {
        {
            UnkSpitDefType_l6c32a0 type;
            UnkActorDefFactory* factory = g_unk_71726a0220;
            ++id.data->reads;
            const char* path = reinterpret_cast<const char*>(&id.data->String());
            u32 type_id = g_unk_7172a0ba48;
            type.id = type_id;
            spawned =
                fn_710119438c(factory, path, &id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr);
        }
        if (spawned && IsA_l6c32a0<fn_7100d70c20>(reinterpret_cast<ReflectedObject*>(spawned))) {
            object = spawned;
            entity = reinterpret_cast<UnkSpitEntity_l6c32a0*>(spawned);
            is_entity = true;
            ReflectedObject* component = entity->movement;
            if (component && IsA_l6c32a0<fn_7100ac2434>(component)) {
                movement = reinterpret_cast<UnkProjectileMovement_l6c32a0*>(component);
                ReflectedObject* charclass = static_cast<UnkComponent_l6c32a0*>(component)->charclass;
                if (charclass && IsA_l6c32a0<fn_7100ac0730>(charclass))
                    movement_class = reinterpret_cast<UnkProjectileMovementClass_l6c32a0*>(charclass);
            }
        }
    }

    bool aimed = false;
    UnkActor* target = self->actor ? fn_7100d7c990(self->actor) : nullptr;
    if (movement_class && target) {
        movement->SetOwner(self->actor);
        reinterpret_cast<UnkSpitEntity_l6c32a0*>(spawned)->SetPosition(position, true);
        aimed = true;
        movement->direction.x = direction.x;
        movement->direction.y = direction.y;
        movement->direction.z = direction.z;
        const f32 scaled_speed = speed / movement_class->field_0xd4;
        movement->field_0x570 = false;
        movement->field_0x108 = height;
        movement->field_0x7c = scaled_speed;
        movement->Start();
    }

    if (is_entity) {
        if (aimed)
            AssignRef(out, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
        else
            fn_7100232c68(object);
    }
    return aimed;
}
