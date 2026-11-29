#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "base/UnkPooledStrId.h"

// A file-path id (CFilePathStrId's pool) paired with a word.
struct UnkFXPathRecord_710104fe30 {
    base::UnkPooledStrId<g_unk_7101d47200> path;  // 0x0
    u64 field_0x8;                                // 0x8
};

struct UnkFXPathRecordArray_710104fe30 {
    UnkFXPathRecord_710104fe30* data;  // 0x0
    u32 count;                         // 0x8
    u32 capacity;                      // 0xc
    u32 step;                          // 0x10
    bool autoGrow;                     // 0x14
};

// The reserved placement form (this file cannot include <new>).
void* operator new(unsigned long, void*) noexcept;

// Removes the entry at `index`, moving the later entries down.
void fn_710104fe30(UnkFXPathRecordArray_710104fe30* self, u32 index) {
    if (index < self->count) {
        self->data[index].~UnkFXPathRecord_710104fe30();
        for (u32 i = index; i < self->count - 1; ++i) {
            new (&self->data[i]) UnkFXPathRecord_710104fe30(static_cast<UnkFXPathRecord_710104fe30&&>(self->data[i + 1]));
            self->data[i + 1].~UnkFXPathRecord_710104fe30();
        }
        --self->count;
    }
}
