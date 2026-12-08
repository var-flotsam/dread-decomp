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

bool fn_7100de8e18(const CStrId* name);

struct UnkSpawnedEntity_2548c0 {
    u8 pad_0x0[0xc8];
    void* field_0xc8;
};

UnkSpawnedEntity_2548c0* fn_7101193f88(UnkActorDefFactory* factory, const CRntString* name,
                                       base::core::CAsset* def, const u32* flags, void* arg);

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

UnkSpawnedEntity_2548c0* fn_71002548c0(CStrId* name, UnkActorDefHolder_2548c0* holder, void* arg) {
    {
        u64 id = name->data->string.key;
        u32 kind = g_unk_71727bebb8;
        if (fn_7100deba8c(g_unk_7101d47310, &id, &kind))
            return nullptr;
    }
    if (fn_7100de8e18(name))
        return nullptr;

    base::core::CAsset* def = nullptr;
    if (ReflectedObject* obj = holder->def) {
        if (base::reflection::refl_CastTo<UnkActorDefCast_2548c0>(obj)) {
            def = reinterpret_cast<base::core::CAsset*>(obj);
            ++def->ref_count;
        }
    }

    const u32 create_flags = g_unk_7172a0ba4c & ~2u;
    UnkActorDefFactory* factory = g_unk_71726a0220;
    UnkSpawnedEntity_2548c0* entity;
    {
        CRntString text(name->Text());
        u32 flags = create_flags;
        entity = fn_7101193f88(factory, &text, def, &flags, nullptr);
    }
    entity->field_0xc8 = arg;
    if (def) {
        if (--def->ref_count == 0)
            fn_710001737c(def);
    }
    return entity;
}
