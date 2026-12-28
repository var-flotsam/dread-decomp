// navmesh::CNavMesh: sends a 16-bit value to the deferred callback set at +0x90 or +0x110 by flag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;

struct UnkNavMesh_l27da54 {
    u8 pad_0x0[0x90];
    DeferredSet<DeferredCallback<u16>> field_0x90;
    u8 pad_0x90_end[0x110 - 0x90 - sizeof(DeferredSet<DeferredCallback<u16>>)];
    DeferredSet<DeferredCallback<u16>> field_0x110;
};

void InvokeDeferredCallbacksU16(DeferredSet<DeferredCallback<u16>>* s, const u16* arg);

void CNavMesh_NotifyCellFlagChanged(UnkNavMesh_l27da54* self, const u16* value, bool first) {
    if (first) {
        u16 arg = *value;
        InvokeDeferredCallbacksU16(&self->field_0x90, &arg);
    } else {
        u16 arg = *value;
        InvokeDeferredCallbacksU16(&self->field_0x110, &arg);
    }
}
