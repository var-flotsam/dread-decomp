// CLogicCamera's unit (tools/tu_map.py unit 2655): this unit's copy of fn_7100407018
// (src/game/CCentralUnitAIComponent/CCentralUnitAIComponent_Value_b49.cpp): reads the object behind
// the lazily resolved handle at +0x38 of the holder (source +0x8, state +0x30) as a reflected value of
// the type fn_71010510b4 describes, holding a counted reference to it. The resolver (fn_7101052a30)
// and the handle assignment (fn_7101052314) are this unit's copies of fn_7100353be8 and
// fn_710031d208.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CLogicCamera.h"
#include "game/UnkCameraCallbackBase_ovb0070.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkEnumType;
UnkEnumType* fn_71010510b4();
base::CountedRef* fn_7101052314(base::CountedRef* self, const base::CountedRef* other);

struct UnkCountedCamera_ovb0070 : base::RefCounted {
    void* field_0x10;
};

struct UnkCameraRef_ovb0070 {
    UnkCountedCamera_ovb0070* ptr;
    ~UnkCameraRef_ovb0070() {
        if (ptr && --ptr->ref_count == 0)
            ptr->Delete();
    }
};

UnkCameraRef_ovb0070 fn_7101052a30(void* from);

struct UnkCameraHolder_ovb0070 {
    u8 pad_0x0[0x8];
    u8 source[0x28];
    u32 state;
    u32 pad_0x34;
    base::CountedRef handle;
};

UnkReflValue fn_7101052e7c(UnkCameraHolder_ovb0070* holder) {
    if (holder->state == 1) {
        {
            UnkCameraRef_ovb0070 fresh = fn_7101052a30(holder->source);
            fn_7101052314(&holder->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        holder->state = 2;
    }
    UnkCameraRef_ovb0070 ref;
    ref.ptr = nullptr;
    if (auto* p = static_cast<UnkCountedCamera_ovb0070*>(holder->handle.ptr)) {
        ++p->ref_count;
        ref.ptr = p;
    }
    auto* type = reinterpret_cast<const base::reflection::CType*>(fn_71010510b4());
    UnkReflValue value;
    value.alloc_flags = 2;
    value.data = nullptr;
    value.type = nullptr;
    fn_71000a18d4(&value, type, &ref, 0);
    return value;
}

struct UnkCameraCallbackSet_ovb0070_ovb0070 : UnkCameraCallbackBase_ovb0070 {
    base::CountedRef handle;

    // The copy resolves its own handle from the source.
    UnkCameraCallbackSet_ovb0070_ovb0070(const UnkCameraCallbackSet_ovb0070_ovb0070& other)
        : UnkCameraCallbackBase_ovb0070(other) {
        vtable = &g_unk_7101cac850[2];
        handle.ptr = nullptr;
        if (state == 1) {
            {
                UnkCameraRef_ovb0070 fresh = fn_7101052a30(&callbacks);
                fn_7101052314(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            if (handle.ptr && static_cast<UnkCountedCamera_ovb0070*>(handle.ptr)->field_0x10)
                state = 2;
        }
    }
    ~UnkCameraCallbackSet_ovb0070_ovb0070() {
        vtable = &g_unk_7101cac850[2];
        if (base::RefCounted* p = handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkCameraCallbackSet_ovb0070_ovb0070& operator=(UnkCameraCallbackSet_ovb0070_ovb0070&& other) {
        fn_7101052314(&handle, &other.handle);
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

// The copy assignment: through a resolved copy of `other`, moved in.
UnkCameraCallbackSet_ovb0070_ovb0070* fn_710105312c(UnkCameraCallbackSet_ovb0070_ovb0070* self,
                                            const UnkCameraCallbackSet_ovb0070_ovb0070* other) {
    if (self != other) {
        UnkCameraCallbackSet_ovb0070_ovb0070 copy(*other);
        *self = static_cast<UnkCameraCallbackSet_ovb0070_ovb0070&&>(copy);
    }
    return self;
}
