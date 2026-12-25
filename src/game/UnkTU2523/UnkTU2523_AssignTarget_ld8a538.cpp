// Unit 2523 (CEntity hint): assignment of an object, given by a reference to its weak handle, to a
// callback set behind a lazily resolved handle (vtable g_unk_7101a33fa0): builds a set resolved to the
// object and moves it in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/UnkDestructors.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// Destroys the array's values and frees its buffer.
inline void DestroyValues(base::global::CRntVector<ErasedValue>& values) {
    if (values.data) {
        for (u64 i = 0; i < values.count; ++i)
            values.data[i].~ErasedValue();
        values.count = 0;
        values.allocator->Free(values.data);
        values.capacity = 0;
    }
}

struct UnkHandleSetBase_ld8a538 {
    void** vtable;
    base::global::CRntVector<ErasedValue> callbacks;  // 0x8
    u32 state;                                        // 0x30: 2 once resolved

    UnkHandleSetBase_ld8a538() : callbacks(0xf), state(0) {}
    ~UnkHandleSetBase_ld8a538() {
        vtable = &g_unk_7101a20998[2];
        DestroyValues(callbacks);
    }
};

// The counted reference as the set keeps it.
struct UnkSetHandle_ld8a538 {
    base::CountedRef ref;
};

struct UnkHandleSet_ld8a538 : UnkHandleSetBase_ld8a538 {
    UnkSetHandle_ld8a538 handle;  // 0x38

    UnkHandleSet_ld8a538() {
        vtable = &g_unk_7101a33fa0[2];
        handle.ref.ptr = nullptr;
    }
    ~UnkHandleSet_ld8a538() {
        vtable = &g_unk_7101a33fa0[2];
        if (base::RefCounted* p = handle.ref.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHandleSet_ld8a538& operator=(UnkHandleSet_ld8a538&& other) {
        const base::CountedRef* source = reinterpret_cast<const base::CountedRef*>(&other.handle);
        fn_710031d208(reinterpret_cast<base::CountedRef*>(&handle), source);
        state = other.state;
        ErasedValueVector* from = reinterpret_cast<ErasedValueVector*>(&other.callbacks);
        fn_710023b29c(reinterpret_cast<ErasedValueVector*>(&callbacks), from);
        other.state = 0;
        fn_7100ad3588(from);
        if (base::RefCounted* p = other.handle.ref.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            other.handle.ref.ptr = nullptr;
        }
        return *this;
    }
};
static_assert(sizeof(UnkHandleSet_ld8a538) == 0x40, "UnkHandleSet layout");

// Returns self.
UnkHandleSet_ld8a538* fn_7100d8a538(UnkHandleSet_ld8a538* self, WeakHandle* const* other) {
    if (other != static_cast<const void*>(self)) {
        // A set resolved to the object.
        UnkHandleSet_ld8a538 resolved;
        resolved.handle.ref.Set(reinterpret_cast<base::RefCounted*>(GetWeakHandle((*other)->target)));
        resolved.state = 2;
        *self = static_cast<UnkHandleSet_ld8a538&&>(resolved);
    }
    return self;
}
