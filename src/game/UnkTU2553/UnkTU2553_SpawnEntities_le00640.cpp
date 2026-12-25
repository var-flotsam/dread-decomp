// Unit 2553 (CGameManager::CTunableGameManager): creates the game manager's two helper entities from their
// character classes when the weak references to them are empty, and returns the first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

// `obj`, which is not null, when it is of the class `Getter` returns (or derives from it), null otherwise.
template <const base::reflection::CClass* (*Getter)()>
static inline void* CastObject_le00640(void* obj) {
    return fn_710009d50c(
               reinterpret_cast<const base::reflection::CType*>(static_cast<UnkReflObject_le00640*>(obj)->GetClass()),
               reinterpret_cast<const base::reflection::CType*>(Getter()))
               ? obj
               : nullptr;
}

// The same for an object that may be null.
template <const base::reflection::CClass* (*Getter)()>
static inline void* CastTo_le00640(void* obj) {
    if (!obj)
        return nullptr;
    return CastObject_le00640<Getter>(obj);
}

// Creates the entity named `name` from the character class `char_class`.
static inline void* Create_le00640(UnkActorDefFactory* factory, const CRntString* name, void* char_class,
                                   UnkSpawnFlags_le0014c flags) {
    return fn_7101193f88(factory, name, char_class, flags, nullptr);
}

// The same, as a helper entity.
inline UnkHelperEntity_le00640* CreateHelper_le00640(UnkActorDefFactory* factory, const CRntString* name,
                                                     void* char_class, UnkSpawnFlags_le0014c flags) {
    return static_cast<UnkHelperEntity_le00640*>(
        CastTo_le00640<fn_7100d70c20>(fn_7101193f88(factory, name, char_class, flags, nullptr)));
}

static inline UnkWeakTarget* TargetOf_le00640(const WeakHandle* handle) { return handle ? handle->target : nullptr; }

void* fn_7100e00640(void* manager) {
    auto* self = static_cast<UnkHelperEntities_le00640*>(manager);
    void* first = TargetOf_le00640(self->first);
    if (!first) {
        UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &g_unk_71727bedd8, &g_empty_file_path_id);
        void* created = Create_le00640(g_unk_71726a0220, &g_unk_71727bef38, CastTo_le00640<fn_71011abbd4>(def.ptr),
                                       UnkSpawnFlags_le0014c(g_unk_7172a0ba4c));
        auto* entity = static_cast<UnkHelperEntity_le00640*>(CastObject_le00640<fn_7100d70c20>(created));
        entity->flags = 0;
        fn_7100232864(reinterpret_cast<UnkEntityState*>(entity), false);
        AssignRef(&self->first, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
        first = entity;
    }
    if (!TargetOf_le00640(self->second)) {
        UnkSpawnDefRef_b52 def = fn_71011938bc(g_unk_71726a0220, &g_unk_71727bede0.id, &g_unk_71727bede0.path);
        UnkHelperEntity_le00640* entity =
            CreateHelper_le00640(g_unk_71726a0220, &g_unk_71727bef68, CastTo_le00640<fn_71011abbd4>(def.ptr),
                                 UnkSpawnFlags_le0014c(g_unk_7172a0ba4c));
        entity->flags = 0;
        fn_7100232864(reinterpret_cast<UnkEntityState*>(entity), false);
        AssignRef(&self->second, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
    }
    return first;
}
