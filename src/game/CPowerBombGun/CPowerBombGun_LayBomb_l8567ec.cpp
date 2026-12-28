// CPowerBombGun's unit (tools/tu_map.py unit 1313): lays a power bomb. The actor the owner's tweak track names
// (the id table's at +0x1c68 without one) is loaded; the bomb is taken from the inventory, placed and set up from
// the gun's tunables, the player gets the "powerbombcharged" key, the owner's script is told, and the gun keeps a
// weak handle to the bomb.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CInventoryComponent.h"
#include "game/UnkBombLaying.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassTweakPowerBombCharClassTrack.h"
#include "types.h"

using base::global::CStrId;

struct UnkRefl_fn_7100856b98;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_7100856b98>(void*);

extern const u64 g_unk_710164ad38;

struct UnkPowerBombGun_l8567ec : UnkBombLayingGun {
    u8 pad_0x20[0x70 - 0x20];
    CStrId script_name;  // 0x70
    u8 pad_0x78[0x1880 - 0x78];
    CGameBBPropID ammo;  // 0x1880
    u8 pad_0x1890[0x18a0 - 0x1890];
    WeakHandle* bomb;  // 0x18a0
};
static_assert(__builtin_offsetof(UnkPowerBombGun_l8567ec, bomb) == 0x18a0, "layout");

// Has the actordef factory load what the id names, counting the read of its text.
static inline UnkBombEntity* LoadBomb(UnkActorDefFactory* factory, CStrId& id) {
    u32 type_id = g_unk_7172a0ba48;
    ++id.data->reads;
    const char* path = reinterpret_cast<const char*>(&id.data->String());
    UnkBombDefType type;
    type.id = type_id;
    return reinterpret_cast<UnkBombEntity*>(
        fn_710119438c(factory, path, &id, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
}

static inline bool IsEntity(UnkBombEntity* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20());
}

bool fn_71008567ec(UnkPowerBombGun_l8567ec* self) {
    if (!self->vf_0x48())
        return false;

    UnkAnimationComponent* animation = self->owner ? self->owner->animation : nullptr;
    UnkTrackQuery query;
    query.cls = CCharClassTweakPowerBombCharClassTrack::refl_GetClass();
    query.result = nullptr;
    query.value = -1.0f;
    if (animation)
        fn_710117b08c(animation, &query);
    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkBombEntity* entity;
    if (query.result) {
        entity = LoadBomb(factory, static_cast<CCharClassTweakPowerBombCharClassTrack*>(query.result)->sCharClass);
        if (!entity)
            return false;
        if (!IsEntity(entity))
            return false;
    } else {
        entity = LoadBomb(factory, GameManagerIdTable().field_0x1c68);
        if (!entity)
            return false;
        if (!IsEntity(entity))
            return false;
    }

    if (self->owner && self->owner->inventory) {
        f32 left = fn_7101142928(self->owner->inventory, self->ammo) - 1.0f;
        fn_7101142a28(self->owner->inventory, self->ammo, left, true, true, true, 0.0f);
    }

    auto* movement =
        reinterpret_cast<UnkLaidBombMovement*>(base::reflection::refl_FindTyped<UnkRefl_fn_7100856b98>(entity));
    if (movement) {
        base::math::Vector3 position(0.0f, 0.0f, 0.0f);
        base::math::Vector3 rotation(0.0f, 0.0f, 0.0f);
        movement->vf_0x2c8(self->owner, &position, &rotation);
        entity->vf_0xd0(&position, true);
        entity->vf_0xd8(&rotation, true);
        fn_7100d7c828(reinterpret_cast<UnkActor*>(entity), &g_unk_710164ad38, false);
        if (fn_7100dec788(g_unk_7101d47310)) {
            UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
            u64 key = StringCrc64("powerbombcharged", 16);
            fn_7100d7c94c(reinterpret_cast<UnkActor*>(player), &key);
        }
        fn_7100ac7db4(movement, "PowerBomb", false);
        movement->vf_0x290(self->owner);
        f32 damage = self->vf_0x180();
        fn_71008c1538(reinterpret_cast<UnkRequest*>(movement->request), damage);
        movement->field_0x3fc = self->vf_0x198();
        movement->field_0x408 = self->vf_0x1a0();
        movement->field_0x40c = self->vf_0x1a8();
    }

    if (self->owner) {
        if (UnkScriptCaller* script = self->owner->script) {
            ++self->script_name.data->reads;
            fn_7100305088(script, self->script_name.data->String().data, g_empty_text);
        }
    }

    AssignRef(&self->bomb, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
    return true;
}
