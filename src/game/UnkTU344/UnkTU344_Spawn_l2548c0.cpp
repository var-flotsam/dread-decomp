// Unit 344: creates an entity named `name` from the holder's actor definition through the actor-def factory,
// unless the game manager already has one by that name or fn_7100de8e18 refuses the name.
// Names and layouts are placeholders.
#include "base/core/CAsset.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

bool fn_7100de8e18(const CStrId& name);

// The creation flags fn_7101193f88 (game/UnkTU2729.h) takes.
struct alignas(8) UnkSpawnFlags_le0014c {
    u32 bits;

    explicit UnkSpawnFlags_le0014c(u32 bits) : bits(bits) {}
    UnkSpawnFlags_le0014c(const UnkSpawnFlags_le0014c& other) : bits(other.bits) {}
};

struct UnkUnit347Owner_A1b72;

struct UnkSpawnedEntity_2548c0 {
    u8 pad_0x0[0xc8];
    UnkUnit347Owner_A1b72* owner;  // 0xc8
};

struct UnkActorDefHolder_2548c0 {
    u8 pad_0x0[0x10];
    ReflectedObject* def;
};

struct UnkActorDefCast_2548c0;

namespace base::reflection {
template <>
struct UnkCastTraits<UnkActorDefCast_2548c0> {
    static const CType* type() { return reinterpret_cast<const CType*>(fn_7100254b14()); }
};
}  // namespace base::reflection

// The entity of that name the game manager already has, if any.
static inline void* FindEntity_2548c0(UnkGameManager* manager, const CStrId& name, u32 kind_value) {
    u64 id;
    alignas(8) u32 kind;
    u32 k = kind_value;
    u64 key = name.data->string.key;
    id = key;
    kind = k;
    return fn_7100deba8c(manager, &id, &kind);
}

// Creates the entity; the flags are the helper's own copy.
static inline UnkSpawnedEntity_2548c0* Spawn_2548c0(UnkActorDefFactory* factory, const CRntString& name, void* def,
                                                   UnkSpawnFlags_le0014c flags) {
    return static_cast<UnkSpawnedEntity_2548c0*>(fn_7101193f88(factory, &name, def, flags, nullptr));
}

void* fn_71002548c0(const CStrId* name, void* holder, UnkUnit347Owner_A1b72* owner) {
    if (FindEntity_2548c0(g_unk_7101d47310, *name, g_unk_71727bebb8))
        return nullptr;
    if (fn_7100de8e18(*name))
        return nullptr;

    base::core::CAsset* def = nullptr;
    if (ReflectedObject* obj = static_cast<UnkActorDefHolder_2548c0*>(holder)->def) {
        if (base::reflection::refl_CastTo<UnkActorDefCast_2548c0>(obj)) {
            def = reinterpret_cast<base::core::CAsset*>(obj);
            ++def->ref_count;
        }
    }

    const u32 create_flags = g_unk_7172a0ba4c & ~2u;
    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkSpawnedEntity_2548c0* entity =
        Spawn_2548c0(factory, CRntString(name->Text()), def, UnkSpawnFlags_le0014c(create_flags));
    entity->owner = owner;
    if (def) {
        if (--def->ref_count == 0)
            fn_710001737c(def);
    }
    return entity;
}
