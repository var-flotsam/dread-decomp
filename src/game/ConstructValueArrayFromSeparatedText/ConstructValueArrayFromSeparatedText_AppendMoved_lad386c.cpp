// Unit 1632: moves a type-erased value to the end of an array of them, growing the array to the next
// multiple of its step first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "types.h"

void fn_7100ad386c(ErasedValueVector* self, ErasedValue* value) {
    auto* values = reinterpret_cast<base::global::CRntVector<ErasedValue>*>(self);
    u32 n = values->count;
    u32 capacity = values->capacity;
    u32 new_capacity = capacity;
    if (capacity <= n && values->step != 0)
        new_capacity = values->GrownCapacity(n);
    // A capacity that does not grow past the count hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    values->Reserve(new_capacity);
    n = values->count;
    ErasedValue* data = values->data;
    const base::reflection::CType* type = value->type;
    data[n].type = type;
    if (type && type->m_moveConstruct)
        type->m_moveConstruct(&data[n].storage, &value->storage);
    value->type = nullptr;
    ++values->count;
}
