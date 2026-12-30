// CDemolitionBlockSonarTargetComponent unit (tools/tu_map.py unit 1520): a deleting destructor. The
// vtable, the array of 0x20-byte polymorphic entries at +0x48 (each destroyed through its vtable slot
// at +0x30, then the array freed), the counted reference at +0x40 dropped, then the base destructor
// fn_7100a1082c and operator delete.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CDemolitionBlockSonarTargetComponent.h"
#include "game/CSonarTargetComponent.h"
#include "game/UnkDemolitionBlockSonarTarget_7100a0f7b4.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSonarTarget_b52;

// By reference: the object is known to exist, so the delete has no null check.
void CDemolitionBlockSonarTargetComponent_DestroyAndDelete(UnkSonarTarget_b52& self_) {
    auto& self = reinterpret_cast<UnkDemolitionBlockSonarTarget_7100a0f7b4&>(self_);
    self.vtable = reinterpret_cast<void**>(g_unk_7101a8b8f0 + 0x10);
    self.field_0x48.Free();
    if (UnkRefObject* p = self.field_0x40) {
        if (--p->ref_count == 0)
            p->vf_0x10();
    }
    fn_7100a1082c(reinterpret_cast<char*>(&self));
    operator delete(&self);
}
