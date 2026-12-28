// CSaveGameLogicAction's unit (tools/tu_map.py): its constructor, on the logic-action base
// (fn_7100a55aa4): the vtable, an empty string id at +0x18, then a callback set at +0x20 built through
// its base (a vtable, an empty array with allocator flags 0xf, a cleared word) before its own vtable
// and a cleared owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CSaveGameLogicAction.h"
#include "game/CTriggerLogicAction.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CStrId;

// The base constructor, as src/game/CChangeSetupLogicAction/CChangeSetupLogicAction_b35.cpp declares it.
struct UnkChangeSetupLogicActionDef;

struct UnkSaveGameCallable_b52;

struct UnkSaveGameCallbackSet_b52 {
    void* vtable;
    base::global::CRntVector<UnkSaveGameCallable_b52*> items;
    u32 field_0x30;
    void* owner;
};

struct UnkSaveGameLogicAction_b52 {
    void* vtable;
    u8 unk_0x8[0x10];
    CStrId id;                            // 0x18
    UnkSaveGameCallbackSet_b52 callbacks;  // 0x20
};

void fn_7100a41410(UnkSaveGameLogicAction_b52* self) {
    fn_7100a55aa4(reinterpret_cast<UnkChangeSetupLogicActionDef*>(self));
    self->vtable = g_unk_7101a8e640 + 0x10;
    self->id.data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    self->id.data = &g_string_pool->empty;
    self->callbacks.vtable = g_unk_7101a20998 + 2;
    new (&self->callbacks.items) base::global::CRntVector<UnkSaveGameCallable_b52*>(0xf);
    self->callbacks.field_0x30 = 0;
    self->callbacks.vtable = g_unk_7101a20950 + 2;
    self->callbacks.owner = nullptr;
}
