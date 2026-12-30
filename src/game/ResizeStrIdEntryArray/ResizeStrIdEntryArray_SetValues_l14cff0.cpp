// Unit 151 (tools/tu_map.py): sets the values of the entry with a string id (and a kind, unless any kind will do) in
// the array at +0x7cc; false when there is none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "game/ResizeStrIdEntryArray.h"
#include "game/UnkElementArray_710014d930.h"
#include "types.h"

void ResizeStrIdEntryArray(void* block, u32 arg);

// The array as its owner holds it: the count and raw storage for the entries.
struct __attribute__((packed)) UnkEntryStorage_l14cff0 {
    u32 count;
    u8 storage[sizeof(UnkElement_710014d930)];

    UnkElement_710014d930* Entries() { return reinterpret_cast<UnkElement_710014d930*>(storage); }
};

struct UnkSetupData_l14cff0 {
    u8 pad_0x0[0x7cc];
    UnkEntryStorage_l14cff0 entries;  // 0x7cc
};

// The same data as far as the entries' count.
struct UnkSetupCount_l14cff0 {
    u8 pad_0x0[0x7cc];
    u32 entry_count;  // 0x7cc
};

static inline u32 EntryCount(const UnkSetupSub_b0237* sub) {
    return reinterpret_cast<const UnkSetupCount_l14cff0*>(sub)->entry_count;
}

// The kind that matches any entry.
static const s32 kAnyKind = 0x7fffffff;

// Grows the array to hold an entry at `index`.
static inline void Reach(UnkElementArray_710014d930* entries, u64 index) {
    if (index >= entries->count)
        ResizeStrIdEntryArray(entries, index + 1);
}

// The index of the entry with `key` (and `kind`, unless it is kAnyKind), or -1.
static inline u32 FindEntry(UnkEntryStorage_l14cff0* storage, const base::UnkStrIdMember& key, s32 kind) {
    auto* entries = reinterpret_cast<UnkElementArray_710014d930*>(storage);
    u64 count = entries->count;
    if (count == 0)
        return -1;
    const UnkElement_710014d930* items = storage->Entries();
    if (kind == kAnyKind) {
        for (u64 i = 0; i < count; ++i) {
            Reach(entries, i);
            if (items[i].id == key)
                return i;
        }
    } else {
        for (u64 i = 0; i < count; ++i) {
            Reach(entries, i);
            if (items[i].id == key && items[i].field_0x14 == kind)
                return i;
        }
    }
    return -1;
}

bool fn_710014cff0(UnkSetupSub_b0237* sub, void* a, void* b, u32 c) {
    auto* self = reinterpret_cast<UnkSetupData_l14cff0*>(sub);
    u32 i = FindEntry(&self->entries, *static_cast<const base::UnkStrIdMember*>(a), c);
    if (i >= EntryCount(sub))
        return false;

    const UnkElement_710014d930& entry = self->entries.Entries()[i];
    __builtin_memcpy(entry.field_0x8, b, (u64)entry.count * sizeof(f32));
    return true;
}
