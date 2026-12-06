// Unit 364: calls each callback of a deferred set with a 4-byte id-and-kind key (base::refl_DeferredInvoke),
// dropping those that return non-zero, with its own out-of-line slot accessor (fn_7100288c48).
// Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/DeferredSet.h"
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::DeferredCallback;
using base::DeferredSet;
using base::global::CRntVector;

struct UnkDeferredInvoke_7100288a0c;

DeferredCallback<UnkIdKindKey>** fn_7100288c48(CRntVector<DeferredCallback<UnkIdKindKey>*>* v, u32 i);

template <>
struct base::UnkDeferredInvokeTraits<UnkDeferredInvoke_7100288a0c> {
    static DeferredCallback<UnkIdKindKey>** at(CRntVector<DeferredCallback<UnkIdKindKey>*>* v, u32 i) {
        return fn_7100288c48(v, i);
    }
};

// Calls one callback with the key.
inline u32 Call(DeferredCallback<UnkIdKindKey>* cb, UnkIdKindKey key) {
    return cb->fn(cb->context, key);
}

void fn_7100288a0c(DeferredSet<DeferredCallback<UnkIdKindKey>>* s, const UnkIdKindKey* key) {
    base::refl_DeferredInvokeWith<UnkDeferredInvoke_7100288a0c>(
        s, [key](DeferredCallback<UnkIdKindKey>* cb) { return Call(cb, *key); });
}
