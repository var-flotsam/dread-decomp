// Unit 2553 (CGameManager::CTunableGameManager): creates the game manager's two helper entities from their
// character classes when the weak references to them are empty, and returns the first. Names and layouts are
// placeholders.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

// The creation flags fn_7101193f88 takes.
struct alignas(8) UnkSpawnFlags_le0014c {
    u32 bits;
};

// Creates an entity named `name` from the character class `char_class`.
void* fn_7101193f88(UnkActorDefFactory* factory, const CRntString* name, void* char_class,
                    const UnkSpawnFlags_le0014c& flags, void* extra);

// A character class id and the path it is loaded from.
struct UnkCharClassPath_le00640 {
    CStrId id;
    CFilePathStrId path;
};

extern const CStrId g_unk_71727bedd8 __attribute__((visibility("hidden")));
extern const UnkCharClassPath_le00640 g_unk_71727bede0 __attribute__((visibility("hidden")));
extern const CRntString g_unk_71727bef38 __attribute__((visibility("hidden")));
extern const CRntString g_unk_71727bef68 __attribute__((visibility("hidden")));

// The entity created: its flags.
struct UnkHelperEntity_le00640 {
    u8 pad_0x0[0x378];
    u32 flags;  // 0x378
};

struct UnkHelperEntities_le00640 {
    u8 pad_0x0[0x29a8];
    WeakHandle* first;   // 0x29a8
    WeakHandle* second;  // 0x29b0
};

struct UnkReflObject_le00640 {
    virtual const base::reflection::CClass* GetClass();
};

// `obj` when it is of the class `Getter` returns (or derives from it), null otherwise.
template <const base::reflection::CClass* (*Getter)()>
static inline void* CastTo_le00640(void* obj) {
    if (!obj)
        return nullptr;
    return fn_710009d50c(
               reinterpret_cast<const base::reflection::CType*>(static_cast<UnkReflObject_le00640*>(obj)->GetClass()),
               reinterpret_cast<const base::reflection::CType*>(Getter()))
               ? obj
               : nullptr;
}

// The first helper entity, created when the reference to it is empty.
static inline void* FirstEntity_le00640(UnkHelperEntities_le00640* self) {
    void* existing = self->first ? self->first->target : nullptr;
    if (existing)
        return existing;
    UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &g_unk_71727bedd8, &g_empty_file_path_id);
    UnkActorDefFactory* factory = g_unk_71726a0220;
    void* char_class = CastTo_le00640<fn_71011abbd4>(def.ptr);
    UnkSpawnFlags_le0014c flags = {g_unk_7172a0ba4c};
    auto* entity = static_cast<UnkHelperEntity_le00640*>(
        CastTo_le00640<fn_7100d70c20>(fn_7101193f88(factory, &g_unk_71727bef38, char_class, flags, nullptr)));
    entity->flags = 0;
    fn_7100232864(reinterpret_cast<UnkEntityState*>(entity), false);
    AssignRef(&self->first, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
    return entity;
}

// The second helper entity, created when the reference to it is empty.
static inline void SecondEntity_le00640(UnkHelperEntities_le00640* self) {
    if (self->second && self->second->target)
        return;
    UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &g_unk_71727bede0.id, &g_unk_71727bede0.path);
    auto* entity = static_cast<UnkHelperEntity_le00640*>(CastTo_le00640<fn_7100d70c20>(
        fn_7101193f88(g_unk_71726a0220, &g_unk_71727bef68, CastTo_le00640<fn_71011abbd4>(def.ptr),
                      UnkSpawnFlags_le0014c{g_unk_7172a0ba4c}, nullptr)));
    entity->flags = 0;
    fn_7100232864(reinterpret_cast<UnkEntityState*>(entity), false);
    AssignRef(&self->second, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
}

void* fn_7100e00640(void* manager) {
    auto* self = static_cast<UnkHelperEntities_le00640*>(manager);
    void* first = FirstEntity_le00640(self);
    SecondEntity_le00640(self);
    return first;
}
