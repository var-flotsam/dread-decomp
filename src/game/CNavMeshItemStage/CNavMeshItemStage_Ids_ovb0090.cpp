// CNavMeshItemStage's unit (tools/tu_map.py unit 1483): appends an id to the stage's entries (fn_71009c5ab8:
// the id, taken through a copy of the empty id, goes into the next 16-byte entry at +0x50 with its flag
// cleared, and the count at +0x4c grows; the flag is cleared through a char store, which makes the
// string pool reload as the original does).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/CNavMeshItemStage.h"
#include "game/NavMeshItemStage.h"
#include "types.h"

using base::global::CStrId;

struct UnkNavMeshItemStageIds_ovb0090 {
    u8 pad_0x0[0x4c];
    u32 count;  // 0x4c
    u8 entries[0x10];  // 0x50, NavMeshStageCollider elements
};

void CNavMeshItemStage_AppendIdEntry(UnkNavMeshItemStageIds_ovb0090* self, const CStrId* name) {
    CStrId id(base::global::CStrId::Empty());
    id = *name;
    NavMeshStageCollider* entry = reinterpret_cast<NavMeshStageCollider*>(self->entries) + self->count;
    new (&entry->name) CStrId(id);
    *reinterpret_cast<char*>(&entry->field_0x8) = 0;
    ++self->count;
}
