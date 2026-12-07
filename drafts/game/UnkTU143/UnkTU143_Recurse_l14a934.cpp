// Unit 143: walks a table of entries looked up by key and recurses over each entry's children.
// Names and layouts are placeholders.
#include "types.h"

struct UnkChildB_l14a934 {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkChildA_l14a934 {
    u8 pad_0x0[0x68];
    UnkChildB_l14a934* field_0x68;
};

struct UnkEntry_l14a934 {
    u8 pad_0x0[0x78];
    u32 childCount;  // 0x78
    u8 pad_0x7c[0x1c];
};

struct UnkTable_l14a934 {
    u8 pad_0x0[8];
    UnkEntry_l14a934* entries;  // 0x8
    u64* keys;                  // 0x10
    u32 count;                  // 0x18

    UnkEntry_l14a934* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &entries[i];
        return End();
    }
    UnkEntry_l14a934* End() { return &entries[count]; }
    UnkEntry_l14a934* FindEntry(u64 key) {
        UnkEntry_l14a934* it = Find(key);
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

// Derived object whose second base is what the walker refers to.
struct UnkMid_l14a934 : UnkBase_l14a934, UnkSecond_l14a934 {
    u8 pad_0x10[0x60];
    UnkOwner_l14a934* owner;  // 0x70
};

struct UnkWalker_l14a934 {
    u8 pad_0x0[8];
    UnkSecond_l14a934* mid;  // 0x8
    u8 pad_0x10[0x28];
    u8 field_0x38;
};

void fn_71000152b8(void* obj);
UnkChildA_l14a934* fn_7100195304(UnkEntry_l14a934* entry, u32 index);

void fn_710014a934(UnkWalker_l14a934* self, u64 key);

void fn_710014a934(UnkWalker_l14a934* self, u64 key) {
    UnkMid_l14a934* mid = static_cast<UnkMid_l14a934*>(self->mid);
    UnkTable_l14a934* table = mid->owner->table;
    UnkEntry_l14a934* entry = table->FindEntry(key);
    if (!entry)
        return;
    fn_71000152b8(&self->field_0x38);
    u32 n = entry->childCount;
    for (u32 i = 0; i != n; ++i)
        fn_710014a934(self, fn_7100195304(entry, i)->field_0x68->field_0x30);
}
