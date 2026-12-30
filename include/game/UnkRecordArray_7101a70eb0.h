#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CDroppableComponent.h"
#include "game/UnkRecord.h"
#include "types.h"

// The hits of a collision query: up to 32 records of 0x48 bytes after the count, each starting
// with two reference-counted pointers, which the destructor (vtable g_unk_7101a70eb0) releases.
// UnkHitRecordList (game/UnkHitRecordList.h) is another view of such a list.
struct __attribute__((packed)) UnkRecordArray_7101a70eb0 {
    void** vtable;
    u32 count;
    u8 storage[32 * sizeof(UnkRecord)];

    UnkRecord* records() { return reinterpret_cast<UnkRecord*>(storage); }

    UnkRecordArray_7101a70eb0() {
        vtable = g_unk_7101a70eb0 + 2;
        count = 0;
    }
    ~UnkRecordArray_7101a70eb0() {
        vtable = g_unk_7101a70eb0 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef(records()[i].field_0x8);
            ReleaseRef(records()[i].field_0x0);
        }
        count = 0;
    }

private:
    static void ReleaseRef(UnkRefObject* p) {
        if (p && --p->ref_count == 0)
            p->vf_0x10();
    }
};
