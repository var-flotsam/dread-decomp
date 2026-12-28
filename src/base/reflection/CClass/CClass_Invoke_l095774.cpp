// Unit 72 (base::reflection::CClass): calls a reflected function extended with a bound value, after
// checking it has a target and enough arguments; the arguments are converted first (fn_71000958c8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkReflValueElem_7100095acc.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::UnkReflValue;

// An object and its type, as the callee receives it.
struct UnkTypedRef_l095774 {
    const base::reflection::CType* type;
    const void* object;
};

// The call's arguments: an array of values and its length.
struct UnkReflArgs_l095774 {
    UnkReflValueElem_7100095acc* data;
    u64 count;
};

// The values the call is made with; freed when done.
struct UnkReflValueList_l095774 : base::global::CRntVector<UnkReflValueElem_7100095acc> {
    ~UnkReflValueList_l095774() { Free(); }
};

// What the function calls.
struct UnkReflInvoker_l095774 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkReflValue Invoke(const UnkTypedRef_l095774* target, const UnkReflArgs_l095774& args, u32 flags);
};

struct UnkReflFunctionEx_l095774 {
    u8 pad_0x0[0xb8];
    UnkReflInvoker_l095774* invoker;                                  // 0xb8
    base::global::CRntVector<UnkReflValueElem_7100095acc> params;     // 0xc0
    UnkReflValue bound;                                               // 0xe8
    base::global::CRntVector<void*> words;                            // 0x100
};
static_assert(__builtin_offsetof(UnkReflFunctionEx_l095774, words) == 0x100, "");

UnkReflValueList_l095774 fn_71000958c8(UnkReflFunctionEx_l095774* self, const UnkReflArgs_l095774* args);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkReflValue fn_7100095774(UnkReflFunctionEx_l095774* self, const UnkTypedRef_l095774* target,
                           const UnkReflArgs_l095774* args, u32 flags) {
    if (self->invoker && args->count >= self->words.count) {
        UnkReflValueList_l095774 values = fn_71000958c8(self, args);
    if (const base::reflection::CType* type = self->bound.type) {
        UnkTypedRef_l095774 bound;
        bound.type = type;
        bound.object = self->bound.by_reference == 1 || type->m_size > 8 ? self->bound.data : &self->bound;
        return self->invoker->Invoke(&bound, UnkReflArgs_l095774{values.data, values.count}, flags);
    }
        return self->invoker->Invoke(target, UnkReflArgs_l095774{values.data, values.count}, flags);
    }
    return base::reflection::refl_EmptyValue();
}
