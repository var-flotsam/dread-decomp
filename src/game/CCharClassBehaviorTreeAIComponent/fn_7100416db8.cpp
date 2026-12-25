// Constructor: runs the base constructor, stores the class's vtable, clears a 16-bit field and
// sets the file-path string id at +0x500 to the empty path (creating the pool if needed).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassBehaviorTreeAIComponent.h"
#include "game/UnkPathRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkObject_7100416db8 {
    char* vtable;
    u8 pad_0x8[0x4fc - 0x8];
    u16 field_0x4fc;
    u8 pad_0x4fe[0x2];
    base::global::CFilePathStrId sBehaviorTreePath;  // constructed in place
};

void fn_7100413084(UnkObject_7100416db8* self);  // base constructor

void fn_7100416db8(UnkObject_7100416db8* self) {
    fn_7100413084(self);
    self->vtable = g_unk_7101a34218 + 0x10;
    self->field_0x4fc = 0;
    // The empty path: the id is cleared, the pool created if needed, then the empty string set.
    self->sBehaviorTreePath.data = nullptr;
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    self->sBehaviorTreePath.data = &g_file_path_pool->empty;
}
