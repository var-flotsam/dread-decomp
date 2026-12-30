// Free (slot 0x48) of a sub-allocator held at 8 in a larger object: runs the object's free hook
// (a callback at 0x60 called with the user pointer at 0x68 and the object), then frees through
// the sub-allocator (fn_7100081420). fn_71001012f0 is the same for an object that is itself the
// sub-allocator. Called only through a vtable.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkDefaultAllocator.h"
#include "game/UnkAtkHeapHooks_l102a40.h"
#include "game/UnkTU58.h"
#include "types.h"

void fn_71001039b4(base::UnkSubAllocator* sub, void* ptr) {
    auto* self = reinterpret_cast<UnkAtkHeapHooks_l102a40*>(reinterpret_cast<char*>(sub) - 8);
    if (self->on_free)
        self->on_free(self->on_free_arg, self);
    fn_7100081420(&self->allocator, ptr);
}
