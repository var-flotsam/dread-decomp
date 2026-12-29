// In the CTriggerComponent unit (name from reflection): fn_7100a5e240 runs the base step
// (fn_71010c4228), registers the object with the game manager under the id g_unk_717274e4d0
// (fn_7100de9540) and hands the registry map at +0x280 a counted copy of the owner's (+0x18) name id
// at +0x30 (refl_InitPropertyBlackboardIds, fn_7100a5e2f4). Same shape as fn_71009d0184.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "game/CComponent.h"
#include "game/CTriggerComponent.h"
#include "game/UnkActor.h"
#include "game/UnkComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkParent;
extern base::global::CStrId g_unk_717274e4d0 __attribute__((visibility("hidden")));
struct UnkRefl_fn_7100a5e2f4;
extern template bool base::reflection::refl_InitPropertyBlackboardIds<UnkRefl_fn_7100a5e2f4>(
    base::reflection::PropertyBlackboardIds*, const base::global::CStrId&);

void CTriggerComponent_RegisterAndBuildPropertyMap(char* self) {
    fn_71010c4228(reinterpret_cast<UnkParent*>(self));
    fn_7100de9540(g_unk_7101d47310, g_unk_717274e4d0, reinterpret_cast<UnkWeakTarget*>(self));
    char* m = self + 0x280;
    base::global::StringPoolEntry* d =
        *reinterpret_cast<base::global::StringPoolEntry* const*>(
            static_cast<UnkActor*>(reinterpret_cast<UnkBaseComponent*>(self)->field_0x18)->field_0x30);
    {
        union Id {
            base::global::CStrId id;
            Id() {}
            ~Id() { id.~CStrId(); }
        } u;
        u.id.data = d;
        if (&g_string_pool->empty != d)
            ++d->ref_count;
        base::reflection::refl_InitPropertyBlackboardIds<UnkRefl_fn_7100a5e2f4>(
            reinterpret_cast<base::reflection::PropertyBlackboardIds*>(m), u.id);
    }
}

// fn_7100a5eb64: removes the entries of the inline array at +0x64 (0x18 bytes each, count at +0x60)
// from the last one on (fn_7100a5fdcc, given a pointer to the entry), then unregisters the object
// from the game manager under g_unk_717274e4d8 and, when the flag at +0x205 is set, under
// g_unk_717274e4e0 (fn_7100de9730).
struct UnkSpawnGroupKey;
extern UnkSpawnGroupKey g_unk_717274e4d8 __attribute__((visibility("hidden")));
extern UnkSpawnGroupKey g_unk_717274e4e0 __attribute__((visibility("hidden")));

struct UnkTriggerEntry_b50a5 {
    u8 unk_0x0[0x18];
};

struct UnkTrigger_b50a5 {
    u8 unk_0x0[0x60];
    u32 count;                           // 0x60
    UnkTriggerEntry_b50a5 entries[16];   // 0x64
    u8 unk_0x1e4[0x21];
    bool field_0x205;
};

static inline void RemoveLast_b50a5(UnkTrigger_b50a5* self) {
    UnkTriggerEntry_b50a5* e = (self->entries - 1) + self->count;
    fn_7100a5fdcc(self, &e);
}

void CTriggerComponent_RemoveAllEntitiesAndUnregister(UnkTrigger_b50a5* self) {
    while (self->count != 0)
        RemoveLast_b50a5(self);
    fn_7100de9730(g_unk_7101d47310, &g_unk_717274e4d8, self);
    if (self->field_0x205)
        fn_7100de9730(g_unk_7101d47310, &g_unk_717274e4e0, self);
}
