// UnkTU2704 (CSpawnPointComponent's unit): copy-constructs the cached (index, callback set) value of an iterator,
// from one that owns its pair or refers to it; the copy owns its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "game/UnkCallbackBase.h"
#include "game/UnkCallbackSetIterValue.h"
#include "types.h"

struct UnkCallbackSet_7101cb2880 : UnkCallbackBase {  // vtable g_unk_7101cb2880
    virtual void vf8();
    UnkRefCounted* owner;

    UnkCallbackSet_7101cb2880(const UnkCallbackSet_7101cb2880& other) : owner(nullptr) {
        UnkRefCounted* p = other.owner;
        if (p != owner) {
            if (p)
                ++p->ref_count;
            if (UnkRefCounted* old = owner) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            owner = p;
        }
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
    }

    UnkCallbackSet_7101cb2880(UnkCallbackSet_7101cb2880&& other);  // address not known yet

    ~UnkCallbackSet_7101cb2880() {
        if (UnkRefCounted* p = owner) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

static_assert(__builtin_offsetof(UnkCallbackSetIterValue<UnkCallbackSet_7101cb2880>, state) == 0x48, "layout");

// CLEANUP(steering): disable_tail_calls: the shared assignment of the callbacks is called, not jumped to
__attribute__((disable_tail_calls)) void fn_71011312cc(
    UnkCallbackSetIterValue<UnkCallbackSet_7101cb2880>* self,
    const UnkCallbackSetIterValue<UnkCallbackSet_7101cb2880>* other) {
    new (self) UnkCallbackSetIterValue<UnkCallbackSet_7101cb2880>(*other);
}
