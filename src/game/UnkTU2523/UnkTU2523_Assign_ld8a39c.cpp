// Unit 2523 (CEntity hint): copy assignment of a callback set behind a lazily resolved handle
// (vtable g_unk_7101a33fa0): builds a resolved copy of the source and moves it in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/UnkDestructors.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkCameraCallbackBase_ovb0070.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkResolvedTarget_ld8a39c : base::RefCounted {
    void* field_0x10;
};

struct UnkHandleSet_ld8a39c : UnkCameraCallbackBase_ovb0070 {
    base::CountedRef handle;

    // The copy resolves its own handle from the source.
    UnkHandleSet_ld8a39c(const UnkHandleSet_ld8a39c& other) : UnkCameraCallbackBase_ovb0070(other) {
        vtable = &g_unk_7101a33fa0[2];
        handle.ptr = nullptr;
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(&callbacks);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            if (handle.ptr && static_cast<UnkResolvedTarget_ld8a39c*>(handle.ptr)->field_0x10)
                state = 2;
        }
    }
    ~UnkHandleSet_ld8a39c() {
        vtable = &g_unk_7101a33fa0[2];
        if (base::RefCounted* p = handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHandleSet_ld8a39c& operator=(UnkHandleSet_ld8a39c&& other) {
        fn_710031d208(&handle, &other.handle);
        state = other.state;
        ErasedValueVector* from = &other.callbacks;
        fn_710023b29c(&callbacks, from);
        other.state = 0;
        fn_7100ad3588(from);
        if (base::RefCounted* p = other.handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            other.handle.ptr = nullptr;
        }
        return *this;
    }
};

// The copy assignment: through a resolved copy of `other`, moved in. Returns self.
UnkHandleSet_ld8a39c* fn_7100d8a39c(UnkHandleSet_ld8a39c* self, const UnkHandleSet_ld8a39c* other) {
    if (self != other) {
        UnkHandleSet_ld8a39c copy(*other);
        *self = static_cast<UnkHandleSet_ld8a39c&&>(copy);
    }
    return self;
}
