// UnkTU67: returns the path-id slot at `index` of a growable list, growing it first (rounded up to
// its step) and filling new slots with the empty file-path id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkDestructors.h"
#include "base/UnkResPathVec.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"

using UnkPathIdMember = base::UnkStrIdMemberOf<g_file_path_pool>;  // a file-path id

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
                base::global::EnsureFilePathPool();
            slot->data = &g_file_path_pool->empty;
        }
        list->count = want;
    }
    return &list->data[index];
}
