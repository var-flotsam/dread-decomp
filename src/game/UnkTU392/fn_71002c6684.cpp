// Unit 392 (tools/tu_map.py): grows an array of 0x40-byte records (a counted reference, a word,
// an array of words and a count) to `n` elements, moving them over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkCopiedWordArray.h"
#include "game/UnkTU377.h"
#include "types.h"

struct UnkRefVectorHolder_b47;

// A counted reference whose move constructor takes a new reference to the other's object.
struct UnkRecordRef_l2c6684 {
    base::RefCounted* ptr;

    UnkRecordRef_l2c6684(UnkRecordRef_l2c6684&& other) {
        ptr = nullptr;
        if (ptr != other.ptr) {
            base::RefCounted* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::RefCounted* old = ptr;
            if (old && --old->ref_count == 0)
                old->Delete();
            ptr = p;
        }
    }
};

struct UnkRecord_l2c6684 {
    UnkRecordRef_l2c6684 ref;
    u64 field_0x8;
    UnkCopiedWordArray items;
    u32 field_0x38;

    UnkRecord_l2c6684(UnkRecord_l2c6684&& other) = default;
    ~UnkRecord_l2c6684() { fn_71002b67e8(reinterpret_cast<UnkRefVectorHolder_b47*>(this)); }
};
static_assert(sizeof(UnkRecord_l2c6684) == 0x40, "layout");

void fn_71002c6684(base::global::CRntVector<UnkRecord_l2c6684>* records, u32 n) {
    if (records->capacity >= n)
        return;
    auto* p = static_cast<UnkRecord_l2c6684*>(
        records->allocator->Allocate((u64)n * sizeof(UnkRecord_l2c6684), 8, records->flags));
    if (records->data) {
        UnkRecord_l2c6684* src = records->data;
        UnkRecord_l2c6684* dst = p;
        for (u32 i = 0; i < records->count; ++i, ++dst, ++src) {
            new (dst) UnkRecord_l2c6684(static_cast<UnkRecord_l2c6684&&>(*src));
            src->~UnkRecord_l2c6684();
        }
        records->allocator->Free(records->data);
    }
    records->data = p;
    records->capacity = n;
}
