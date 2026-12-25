// Unit 83 (base::reflection): returns the string-id slot at `index` of a growable list, growing it first
// (rounded up to its step) and filling new slots with the empty string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"

base::UnkStrIdMember* fn_71000ce740(base::global::CRntVector<base::UnkStrIdMember>* list, u32 index) {
    // The grower is declared on the same layout under another name.
    base::UnkStrIdVec* vec = reinterpret_cast<base::UnkStrIdVec*>(list);
    if (list->grow_on_access && list->count <= index) {
        u32 capacity = list->capacity;
        if (capacity <= index && list->step != 0)
            capacity = list->GrownCapacity(index);
        fn_710000542c(vec, capacity);
        u32 want = index + 1;
        fn_710000542c(vec, want);
        for (u32 i = list->count; i < want; ++i) {
            base::UnkStrIdMember* slot = &list->data[i];
            slot->data = nullptr;
            if (!g_string_pool)
                base::global::EnsureStringPool();
            slot->data = &g_string_pool->empty;
        }
        list->count = want;
    }
    return &list->data[index];
}
