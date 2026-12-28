// CCharClassFXCreateTrailEvent's unit (tools/tu_map.py): the destructor (fn_7100bb1740: the vtable, the string
// ids at +0x28, +0x18 (a file path) and +0x10 released, then the base destructor fn_7100067ed4) and the copy
// assignment (fn_7100bb1abc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/global/timeline/CEvent.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;


extern void* g_unk_7101aa0f28[];

struct UnkTrailEvent_ovb0121 {
    void** vtable;
    u8 unk_0x8[0x8];
    UnkStrIdTwoStep a;      // 0x10
    UnkPathIdTwoStep path;  // 0x18
    u8 unk_0x20[0x8];
    UnkStrIdTwoStep b;      // 0x28

    __attribute__((always_inline)) ~UnkTrailEvent_ovb0121() { vtable = g_unk_7101aa0f28 + 2; }
};

void fn_7100bb1740(UnkTrailEvent_ovb0121* self) {
    self->~UnkTrailEvent_ovb0121();
    fn_7100067ed4(self);
}


template <StringPool** Pool>
struct UnkCopiedId_ovb0121 {
    StringPoolEntry* data;

    UnkCopiedId_ovb0121& operator=(const UnkCopiedId_ovb0121& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = *Pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
};

struct UnkTrailBlock_ovb0121 {
    u64 words[8];
};

struct UnkTrailEventData_ovb0121 {
    void* vtable;
    u32 field_0x8;
    UnkCopiedId_ovb0121<&g_string_pool> a;     // 0x10
    UnkCopiedId_ovb0121<&g_file_path_pool> path;  // 0x18
    u32 eLinkType;
    UnkCopiedId_ovb0121<&g_string_pool> b;     // 0x28
    UnkTrailBlock_ovb0121 block;                  // 0x30
};

UnkTrailEventData_ovb0121* fn_7100bb1abc(UnkTrailEventData_ovb0121* self, const UnkTrailEventData_ovb0121* other) {
    self->field_0x8 = other->field_0x8;
    self->a = other->a;
    self->path = other->path;
    self->eLinkType = other->eLinkType;
    self->b = other->b;
    self->block = other->block;
    return self;
}
