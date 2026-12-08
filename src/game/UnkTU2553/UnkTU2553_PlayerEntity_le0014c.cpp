// Unit 2553 (CGameManager::CTunableGameManager): returns the game manager's main entity, creating it from its
// character class first when the weak reference to it is empty. Names and layouts are placeholders.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkActorParts_b52;
void fn_71002328dc(UnkActorParts_b52* self);

// The creation flags fn_7101193f88 takes.
struct alignas(8) UnkSpawnFlags_le0014c {
    u32 bits;
};

// Creates an entity named `name` from the character class `char_class`.
void* fn_7101193f88(UnkActorDefFactory* factory, const CRntString* name, void* char_class,
                    const UnkSpawnFlags_le0014c& flags, void* extra);

// The entity created: its flags and a byte set before it is placed.
struct UnkMainEntity_le0014c {
    u8 pad_0x0[0x378];
    u32 flags;  // 0x378
    u8 pad_0x37c[0x3a4 - 0x37c];
    bool field_0x3a4;
};

struct UnkMainEntityHolder_le0014c {
    u8 pad_0x0[0x2998];
    WeakHandle* main_entity;  // 0x2998
};

struct UnkReflObject_le0014c {
    virtual const base::reflection::CClass* GetClass();
};

// `obj` when it is of the class `Getter` returns (or derives from it), null otherwise.
template <const base::reflection::CClass* (*Getter)()>
static inline void* CastTo_le0014c(void* obj) {
    if (!obj)
        return nullptr;
    return fn_710009d50c(
               reinterpret_cast<const base::reflection::CType*>(static_cast<UnkReflObject_le0014c*>(obj)->GetClass()),
               reinterpret_cast<const base::reflection::CType*>(Getter()))
               ? obj
               : nullptr;
}

// The id's string, counting the read.
static inline const CRntString& IdString_le0014c(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

void* fn_7100e0014c(void* manager) {
    auto* self = static_cast<UnkMainEntityHolder_le0014c*>(manager);
    UnkWeakTarget* existing = self->main_entity ? self->main_entity->target : nullptr;
    if (existing)
        return existing;

    UnkSpawnDefRef_b52 def = fn_71011938bc(
        g_unk_71726a0220, &base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x3e1], &g_empty_file_path_id);
    auto* entity = static_cast<UnkMainEntity_le0014c*>(CastTo_le0014c<fn_7100d70c20>(
        fn_7101193f88(g_unk_71726a0220, &IdString_le0014c(base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x3e0]),
                      CastTo_le0014c<fn_71011abbd4>(def.ptr), UnkSpawnFlags_le0014c{g_unk_7172a0ba4c}, nullptr)));
    entity->flags |= 8;
    entity->field_0x3a4 = true;
    fn_71002328dc(reinterpret_cast<UnkActorParts_b52*>(entity));
    AssignRef(&self->main_entity, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
    return entity;
}
