// UnkTU1632: appends a type-erased value to a growable array of them, growing it to the next
// multiple of its step first. Names and layouts are placeholders.
#include "base/ErasedValueVector.h"

void fn_7100ad386c(base::global::CRntVector<ErasedValue>* self, ErasedValue* value) {
    self->EmplaceBack(static_cast<ErasedValue&&>(*value));
}
