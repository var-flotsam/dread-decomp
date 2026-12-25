// Unit 83 (base::reflection): fn_71000ce49c and fn_71000d0c58 move a string id in at `index` of
// an id vector, shifting the later ids up: base::global::CRntVector's Insert written out over the out-of-line Reserve. fn_71000ce49c works on
// a CStrId vector (base::UnkStrIdVec, Reserve fn_710000542c), fn_71000d0c58 on a file-path id
// vector (UnkResPathVec, Reserve fn_7100018450). Each shifted id is taken bitwise and its slot
// released in two steps (decrement, then reload and test).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/UnkPooledStrId.h"
#include "base/UnkResPathVec.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace {

using base::global::StringPoolEntry;
using base::global::StringPool;

template <class Vec, StringPool** Pool, void (*ReserveFn)(Vec*, u32)>
inline void Insert(Vec* self, base::UnkPooledString* value, u32 index) {
    auto** data = reinterpret_cast<StringPoolEntry***>(&self->data);
    u32 n = self->count;
    u32 cap = self->capacity;
    if (n == index) {
        if (cap <= n && self->step != 0)
            cap = (index / self->step + 1) * self->step;
        if ((s32)cap <= (s32)index)
            for (;;) {
            }
        ReserveFn(self, cap);
        index = self->count;
    } else {
        if (cap <= n && self->step != 0)
            cap = (n / self->step + 1) * self->step;
        ReserveFn(self, cap);
        for (u32 i = self->count - 1; i >= index; --i) {
            StringPoolEntry** q = &(*data)[i];
            q[1] = q[0];
            q[0] = &(*Pool)->empty;
            if (StringPool* pool = *Pool) {
                StringPoolEntry** slot = &(*data)[i];
                if (*slot && *slot != &pool->empty) {
                    --(*slot)->ref_count;
                    if ((*slot)->ref_count == 0) {
                        StringPool_Release(pool, *slot);
                        pool = *Pool;
                    }
                }
                *slot = &pool->empty;
            }
            if (i == 0)
                break;
        }
    }
    // Copied bitwise: the original reloads the count after storing the id.
    __builtin_memcpy(&(*data)[index], &value->data, sizeof(StringPoolEntry*));
    value->data = &(*Pool)->empty;
    ++self->count;
}

}  // namespace

void fn_71000ce49c(base::UnkStrIdVec* self, base::global::CStrId* value, u32 index) {
    Insert<base::UnkStrIdVec, &g_string_pool, fn_710000542c>(
        self, reinterpret_cast<base::UnkPooledString*>(value), index);
}

void fn_71000d0c58(UnkResPathVec* self, base::global::CFilePathStrId* value, u32 index) {
    Insert<base::global::CRntVector<base::global::CFilePathStrId>, &g_file_path_pool, fn_7100018450>(
        self, reinterpret_cast<base::UnkPooledString*>(value), index);
}

