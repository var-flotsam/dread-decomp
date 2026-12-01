// UnkTU67: returns the path-id slot at `index` of a growable list, growing it first (rounded up to
// its step) and filling new slots with the empty file-path id. Names and layouts are placeholders.

#include "base/UnkDestructors.h"
#include "base/UnkResPathVec.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"

using UnkPathIdMember = base::UnkStrIdMemberOf<g_file_path_pool>;  // a file-path id

// The same holder as EnsureFilePathPool, as the original's own copy of that static.
inline void UnkEnsureFilePathPool_l08c174() {
    static base::global::StringPoolStorage s_holder asm("g_unk_7101d47208")(
        FilePathPool_Capacity(), &g_file_path_pool);
    StringPool_InitHeap();
}

UnkPathIdMember* fn_710008c174(base::global::CRntVector<UnkPathIdMember>* list, u32 index) {
    // The grower is declared on the same layout under another name.
    UnkResPathVec* vec = reinterpret_cast<UnkResPathVec*>(list);
    if (list->grow_on_access && list->count <= index) {
        u32 capacity = list->capacity;
        if (capacity <= index && list->step != 0)
            capacity = list->GrownCapacity(index);
        fn_7100018450(vec, capacity);
        u32 want = index + 1;
        fn_7100018450(vec, want);
        for (u32 i = list->count; i < want; ++i) {
            UnkPathIdMember* slot = &list->data[i];
            slot->data = nullptr;
            if (!g_file_path_pool)
                UnkEnsureFilePathPool_l08c174();
            slot->data = &g_file_path_pool->empty;
        }
        list->count = want;
    }
    return &list->data[index];
}
