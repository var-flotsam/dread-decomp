// Calls of a deferred callback set (base::refl_DeferredInvoke, as in fn_7100566480 for a 4-byte
// argument), each with its own out-of-line slot accessor: a bool argument in fn_71000303c0
// (fn_71000305d8), a 2-byte one in fn_7100280934 (fn_7100280b4c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CRntVector;

struct UnkDeferredInvoke_71000303c0;
struct UnkDeferredInvoke_7100280934;

DeferredCallback<bool>** fn_71000305d8(CRntVector<DeferredCallback<bool>*>* v, u32 i);
DeferredCallback<u16>** fn_7100280b4c(CRntVector<DeferredCallback<u16>*>* v, u32 i);

template <>
struct base::UnkDeferredInvokeTraits<UnkDeferredInvoke_71000303c0> {
    static DeferredCallback<bool>** at(CRntVector<DeferredCallback<bool>*>* v, u32 i) {
        return fn_71000305d8(v, i);
    }
};
template <>
struct base::UnkDeferredInvokeTraits<UnkDeferredInvoke_7100280934> {
    static DeferredCallback<u16>** at(CRntVector<DeferredCallback<u16>*>* v, u32 i) { return fn_7100280b4c(v, i); }
};

__attribute__((flatten)) void fn_71000303c0(DeferredSet<DeferredCallback<bool>>* s, const bool* arg) {
    base::refl_DeferredInvoke<UnkDeferredInvoke_71000303c0, bool>(s, arg);
}

__attribute__((flatten)) void InvokeDeferredCallbacksU16(DeferredSet<DeferredCallback<u16>>* s, const u16* arg) {
    base::refl_DeferredInvoke<UnkDeferredInvoke_7100280934, u16>(s, arg);
}
