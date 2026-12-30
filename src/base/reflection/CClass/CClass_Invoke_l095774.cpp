// Unit 72 (base::reflection::CClass): calls a reflected function extended with a bound value, after
// checking it has a target and enough arguments; the arguments are converted first (fn_71000958c8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkReflValueElem_7100095acc.h"
#include "base/global/CRntVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkObject_7100095774.h"
#include "base/reflection/UnkReflArgs_l095774.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::reflection::TypedValueRef;
using base::reflection::UnkReflValue;

// The values the call is made with; freed when done.
struct UnkReflValueList_l095774 : base::global::CRntVector<UnkReflValueElem_7100095acc> {
    ~UnkReflValueList_l095774() { Free(); }
};

struct UnkReflFunctionEx_l095774;
struct UnkTypedRef_l095774;

UnkReflValueList_l095774 fn_71000958c8(UnkReflFunctionEx_l095774* self, const UnkReflArgs_l095774* args);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkReflValue fn_7100095774(UnkReflFunctionEx_l095774* function, const UnkTypedRef_l095774* target,
                           const UnkReflArgs_l095774* args, u32 flags) {
    UnkObject_7100095774* self = reinterpret_cast<UnkObject_7100095774*>(function);
    if (self->field_0xb8 && args->count >= self->field_0x100.count) {
        UnkReflValueList_l095774 values = fn_71000958c8(function, args);
    if (const base::reflection::CType* type = self->field_0xe8.type) {
        TypedValueRef bound;
        bound.type = type;
        bound.value =
            self->field_0xe8.by_reference == 1 || type->m_size > 8 ? self->field_0xe8.data : &self->field_0xe8;
        return self->field_0xb8->vf_0x10(&bound, UnkReflArgs_l095774{values.data, values.count}, flags);
    }
        return self->field_0xb8->vf_0x10(reinterpret_cast<const TypedValueRef*>(target),
                                         UnkReflArgs_l095774{values.data, values.count}, flags);
    }
    return base::reflection::refl_EmptyValue();
}
