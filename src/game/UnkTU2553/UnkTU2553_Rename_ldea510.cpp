// Unit 2553 (CGameManager::CTunableGameManager): renames an entity: takes it out of the registries, gives it
// a free name made from `name`, then registers it again where it was.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkSList.h"
#include "base/UnkTunableLine.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorDef.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkActorDefFlags345;
struct UnkActor341;
struct UnkEntity_ldec088;

void fn_7100232654(UnkActor341* actor, void* payload);
void fn_7100dea304(UnkGameManager* self, void* entity);
void fn_7100de9c74(UnkGameManager* self, const char* name, base::global::CRntString* out);
void fn_7100de9f78(UnkGameManager* self, UnkEntity_ldec088* object_to_add);
void fn_7100dea774(UnkGameManager* manager, void* object);

struct UnkEntity_ldea510 {
    u8 pad_0x0[0x28];
    ReflectedObject* def;
    CStrId name;  // 0x30
};

using UnkEntityMap_ldea510 = CRntDictionary<CStrId, UnkEntity_ldea510*>;

struct UnkEntityListTag_ldea510;
using UnkEntityList_ldea510 = base::UnkSList<UnkEntityListTag_ldea510>;

struct UnkRegistries_ldea510 {
    u8 pad_0x0[0x25f8];
    UnkEntityMap_ldea510 entities;
    UnkEntityMap_ldea510 flagged;  // 0x2640: those whose definition has the flag
    UnkEntityList_ldea510 listed;  // 0x2688
};
static_assert(__builtin_offsetof(UnkRegistries_ldea510, flagged) == 0x2640, "UnkRegistries_ldea510 layout");
static_assert(__builtin_offsetof(UnkRegistries_ldea510, listed) == 0x2688, "UnkRegistries_ldea510 layout");

static inline ReflectedObject* CastActorDef(ReflectedObject* def) {
    if (!def)
        return nullptr;
    return fn_710009d50c(def->refl_GetDynamicClass(), fn_7100254b14()) ? def : nullptr;
}

// The list's node holding `value`, or null.
static inline UnkEntityList_ldea510::Node* FindNode(const UnkEntityList_ldea510& list, u64 value) {
    UnkEntityList_ldea510::Node* node = list.head;
    for (; node; node = node->next) {
        if (node->value == value)
            break;
    }
    return node;
}

void fn_7100dea510(UnkGameManager* self, UnkEntity_ldea510* entity, const CStrId& name) {
    if (entity->name == name)
        return;

    auto* registries = reinterpret_cast<UnkRegistries_ldea510*>(self);
    UnkEntityList_ldea510::Node* node = FindNode(registries->listed, reinterpret_cast<u64>(entity));
    bool flagged = fn_7100255268(reinterpret_cast<const UnkActorDefFlags345*>(CastActorDef(entity->def)));
    bool listed = node != nullptr;
    bool mapped;
    if (flagged)
        mapped = registries->flagged.FindNode(entity->name) != nullptr;
    else
        mapped = registries->entities.FindNode(entity->name) != nullptr;

    if (mapped || listed)
        fn_7100dea304(self, entity);

    UnkTunableLine unique;
    fn_7100de9c74(self, name.Text(), unique.Str());
    {
        CStrId id(*unique.Str(), true);
        fn_7100232654(reinterpret_cast<UnkActor341*>(entity), &id);
    }

    if (mapped)
        fn_7100de9f78(self, reinterpret_cast<UnkEntity_ldec088*>(entity));
    else if (listed)
        fn_7100dea774(self, entity);
}
