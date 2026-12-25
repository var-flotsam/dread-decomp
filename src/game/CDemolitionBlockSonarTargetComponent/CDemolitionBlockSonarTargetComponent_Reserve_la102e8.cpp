// CDemolitionBlockSonarTargetComponent's unit: grows the array of 0x20-byte entries (a vtable, two counted
// references and a word) to at least `capacity` entries, copying each over and destroying the old one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "types.h"

extern char g_unk_7101a8b8a0[];

namespace {

struct UnkSonarPair_la102e8;

struct UnkSonarPairVtable_la102e8 {
    void* unk_0x0[6];
    void (*dtor)(UnkSonarPair_la102e8*);  // 0x30
};

struct UnkSonarPair_la102e8 {
    const UnkSonarPairVtable_la102e8* vtable;
    base::CountedRef first;
    base::CountedRef second;
    u64 field_0x18;

    UnkSonarPair_la102e8(const UnkSonarPair_la102e8& other) {
        vtable = reinterpret_cast<const UnkSonarPairVtable_la102e8*>(g_unk_7101a8b8a0 + 0x10);
        first.ptr = nullptr;
        first.Set(other.first.ptr);
        second.ptr = nullptr;
        second.Set(other.second.ptr);
        field_0x18 = other.field_0x18;
    }
    void Destroy() { vtable->dtor(this); }
};
static_assert(sizeof(UnkSonarPair_la102e8) == 0x20, "UnkSonarPair_la102e8 layout");

// The entry `offset` bytes into an array.
// CLEANUP(steering): offset-helper: both arrays are walked by one byte offset
inline UnkSonarPair_la102e8* EntryAt(UnkSonarPair_la102e8* entries, u64 offset) {
    return reinterpret_cast<UnkSonarPair_la102e8*>(reinterpret_cast<char*>(entries) + offset);
}

}  // namespace

// CLEANUP(steering): barrier and offset-helper: keep one byte offset for both arrays, not a pointer into each
void fn_7100a102e8(base::global::CRntVector<u8>* vector, u32 capacity) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkSonarPair_la102e8>*>(vector);
    if (self->capacity >= capacity)
        return;
    auto* p = static_cast<UnkSonarPair_la102e8*>(
        self->allocator->Allocate((u64)capacity * sizeof(UnkSonarPair_la102e8), 8, self->flags));
    if (UnkSonarPair_la102e8* old = self->data) {
        u64 offset = 0;
        for (u32 i = 0; i < self->count; ++i, offset += sizeof(UnkSonarPair_la102e8)) {
            // both arrays are walked by this one offset, not by a pointer into each
            asm("" : "+r"(offset));
            UnkSonarPair_la102e8* to = EntryAt(p, offset);
            UnkSonarPair_la102e8* from = EntryAt(old, offset);
            new (to) UnkSonarPair_la102e8(*from);
            from->Destroy();
        }
        self->allocator->Free(self->data);
    }
    self->data = p;
    self->capacity = capacity;
}
