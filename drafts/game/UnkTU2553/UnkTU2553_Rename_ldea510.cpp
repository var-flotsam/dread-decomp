// Unit 2553 (CGameManager::CTunableGameManager): renames an entity: unregisters it, gives it a name made
// from `name` that is free, then registers it again as before. Names and layouts are placeholders.
#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkActorDefFlags345;
struct UnkActor341;

bool fn_7100255268(const UnkActorDefFlags345* self);
void fn_7100232654(UnkActor341* actor, void* payload);
void fn_7100dea304(UnkGameManager* self, void* entity);
void fn_7100de9c74(UnkGameManager* self, const char* name, CRntString* out);
void fn_7100de9f78(UnkGameManager* self, void* entity);
void fn_7100dea774(UnkGameManager* self, void* entity);

struct UnkRenamedEntity_ldea510 {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* def;
    CStrId name;  // 0x30
};

static inline base::reflection::ReflectedObject* CastActorDef(base::reflection::ReflectedObject* def) {
    if (!def)
        return nullptr;
    return fn_710009d50c(def->refl_GetDynamicClass(), fn_7100254b14()) ? def : nullptr;
}

// The node a map (given by its members) holds under `id`, or null.
static inline UnkGameManagerNode* MapFind(UnkGameManagerNode** const& buckets, const u32& count, const u32& capacity,
                                          const CStrId& id) {
    if (count == 0)
        return nullptr;
    u32 index = id.Hash() % capacity;
    UnkGameManagerNode** bucket = buckets + index;
    if (!bucket)
        return nullptr;
    for (UnkGameManagerNode* node = *bucket; node; node = node->next)
        if (node->key == reinterpret_cast<const UnkGameManagerKey*>(id.data))
            return node;
    return nullptr;
}

// CLEANUP(steering): barrier: keeps the list node pointer instead of a found flag made inside the loop
void fn_7100dea510(UnkGameManager* self, UnkRenamedEntity_ldea510* entity, const CStrId& name) {
    if (entity->name == name)
        return;

    UnkGameManagerListNode* listed = self->field_0x2698;
    while (listed && listed->object != entity)
        listed = listed->next;
    // Keeps the node pointer itself for the two later tests.
    asm("" : "+r"(listed));

    bool mapped;
    if (fn_7100255268(reinterpret_cast<const UnkActorDefFlags345*>(CastActorDef(entity->def))))
        mapped = MapFind(self->field_0x2650.buckets, self->field_0x2650.count, self->field_0x2650.capacity,
                         entity->name) != nullptr;
    else
        mapped = MapFind(self->field_0x2608.buckets, self->field_0x2608.count, self->field_0x2608.capacity,
                         entity->name) != nullptr;

    if (mapped || listed)
        fn_7100dea304(self, entity);

    UnkTunableLine unique;
    fn_7100de9c74(self, name.Text(), unique.Str());
    {
        CStrId id(*unique.Str(), true);
        fn_7100232654(reinterpret_cast<UnkActor341*>(entity), &id);
    }

    if (mapped)
        fn_7100de9f78(self, entity);
    else if (listed)
        fn_7100dea774(self, entity);
}
