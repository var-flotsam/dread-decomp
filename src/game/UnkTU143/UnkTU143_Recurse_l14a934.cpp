// Unit 143: the bone filter looks a bone up by the key of its name and recurses over its children.
// Names and layouts are placeholders.
#include "game/UnkNamedNode.h"
#include "game/UnkTU143.h"
#include "game/UnkTU212.h"
#include "game/UnkTU23.h"
#include "types.h"

// Named tree nodes by the key (CRC-64) of their names.
struct UnkTable_l14a934 {
    u8 pad_0x0[8];
    UnkNamedNode* entries;  // 0x8
    u64* keys;              // 0x10
    u32 count;              // 0x18

    UnkNamedNode* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &entries[i];
        return End();
    }
    UnkNamedNode* End() { return &entries[count]; }
    UnkNamedNode* FindEntry(u64 key) {
        UnkNamedNode* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

struct UnkOwner_l14a934 {
    u8 pad_0x0[0x80];
    UnkTable_l14a934* table;  // 0x80
};

struct UnkBase_l14a934 {
    u8 pad_0x0[8];
};

struct UnkSecond_l14a934 {
    u8 pad_0x0[8];
};

// Derived object whose second base is what the filter refers to.
struct UnkMid_l14a934 : UnkBase_l14a934, UnkSecond_l14a934 {
    u8 pad_0x10[0x60];
    UnkOwner_l14a934* owner;  // 0x70
};

// The bone filter animtree::CBoneFilterNode hands its excluded bone names to (fn_71002e220c).
struct UnkBoneFilter_ovb0126 {
    u8 pad_0x0[8];
    UnkSecond_l14a934* mid;  // 0x8
    u8 pad_0x10[0x28];
    u8 field_0x38;
};

void fn_710014a934(UnkBoneFilter_ovb0126* self, u64 key) {
    UnkMid_l14a934* mid = static_cast<UnkMid_l14a934*>(self->mid);
    UnkTable_l14a934* table = mid->owner->table;
    UnkNamedNode* entry = table->FindEntry(key);
    if (!entry)
        return;
    fn_71000152b8(&self->field_0x38, key);
    u32 n = entry->children.count;
    for (u32 i = 0; i != n; ++i)
        fn_710014a934(self, fn_7100195304(entry, i)->name.data->Key());
}
