#pragma once

// The entry pool of unit 270 (fn_71001ebce4, fn_71001ebb78): entries kept by value, a table of the used ones and
// one table for each kind; an entry leaves a table by the last entry moving into its place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntryPoolItem270 {
    void* object;  // 0x0: the object the entry stands for
    u8 pad_0x8[0xc8];
    s32 slot;      // 0xd0: index in the slot table, or -1
    s32 kindSlot;  // 0xd4: index in its kind's table, or -1
    s32 kind;      // 0xd8
    u32 field_0xdc;
};
static_assert(sizeof(UnkEntryPoolItem270) == 0xe0, "entry layout");

struct UnkEntryPool270 {
    static constexpr u32 kSize = 25000;

    void* vtable;
    UnkEntryPoolItem270* slots[kSize];
    UnkEntryPoolItem270 entries[kSize];  // 0x30d48
    UnkEntryPoolItem270* tableA[kSize];  // 0x588048: the entries of kind 0
    UnkEntryPoolItem270* tableB[kSize];  // 0x5b8d88
    u8 pad_0x5e9ac8[0xac];
    u32 slotCount;  // 0x5e9b74
    u32 seenCount;  // 0x5e9b78
    u32 countA;     // 0x5e9b7c
    u32 countB;
    u8 disabled;  // 0x5e9b84
    bool field_0x5e9b85;
    bool field_0x5e9b86;
    u8 changed;  // 0x5e9b87

    UnkEntryPoolItem270** Table(s32 kind) { return kind == 0 ? tableA : tableB; }
    u32* Count(s32 kind) { return kind == 0 ? &countA : &countB; }

    // Whether the entry is one of the pool's own.
    bool Owns(const UnkEntryPoolItem270* entry) const { return entry >= entries && entry < entries + kSize; }

    // Takes the entry out of its kind's table: the last entry moves into its place.
    void RemoveFromKind(UnkEntryPoolItem270* entry) {
        s32 kind = entry->kind;
        UnkEntryPoolItem270** table = Table(kind);
        u32* count = Count(kind);
        s32 kindSlot = entry->kindSlot;
        if (kindSlot >= 0 && kindSlot < (s32)*count) {
            changed = (kind == 0) | (changed != 0);
            u32 last = *count - 1;
            *count = last;
            s32 index = entry->kindSlot;
            UnkEntryPoolItem270* moved = table[last];
            table[index] = moved;
            moved->kindSlot = index;
            table[*count] = entry;
            entry->kindSlot = -1;
        }
    }

    // Takes the entry out of the slot table the same way.
    void RemoveFromSlots(UnkEntryPoolItem270* entry) {
        s32 index = entry->slot;
        u32 last = slotCount - 1;
        slotCount = last;
        UnkEntryPoolItem270* moved = slots[last];
        slots[index] = moved;
        moved->slot = index;
        slots[slotCount] = entry;
        entry->slot = -1;
    }

    // Takes the entry out of the pool. Returns false when there is nothing to remove.
    bool Remove(UnkEntryPoolItem270* entry) {
        if ((entry == nullptr) | (disabled != 0))
            return false;
        if (entry < entries || entry >= entries + kSize)
            return false;
        if (slotCount == 0)
            return false;
        RemoveFromKind(entry);
        RemoveFromSlots(entry);
        return true;
    }
};
static_assert(__builtin_offsetof(UnkEntryPool270, tableA) == 0x588048, "pool layout");
static_assert(__builtin_offsetof(UnkEntryPool270, slotCount) == 0x5e9b74, "pool layout");
static_assert(__builtin_offsetof(UnkEntryPool270, changed) == 0x5e9b87, "pool layout");
