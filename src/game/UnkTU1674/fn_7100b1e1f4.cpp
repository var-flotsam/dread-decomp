// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"

struct UnkUnit1674List;

extern void* g_unk_7101a9a900[];

struct UnkList_7100b1e1f4 {
    void** field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
    void* field_0x10;  // 0x10
    void* field_0x18;  // 0x18
    base::IAllocator* field_0x20;  // 0x20
    u32 field_0x28;  // 0x28
};

struct Unk2_7100b1e1f4 {
    u32 field_0x0;  // 0x0
    UnkList_7100b1e1f4* field_0x8;  // 0x8
    Unk2_7100b1e1f4* field_0x10;  // 0x10
    Unk2_7100b1e1f4* field_0x18;  // 0x18
    Unk2_7100b1e1f4* field_0x20;  // 0x20
};

struct UnkMap_7100b1e1f4 {
    base::IAllocator* field_0x0;  // 0x0
    u32 field_0x8;  // 0x8
    u32 field_0xc;  // 0xc
    base::global::CRntVector<Unk2_7100b1e1f4*> field_0x10;  // 0x10
    Unk2_7100b1e1f4* field_0x38;  // 0x38
    Unk2_7100b1e1f4* field_0x40;  // 0x40
};

UnkUnit1674List* fn_7100b1e1f4(void* a, void* b, bool create) {
    UnkMap_7100b1e1f4* self = static_cast<UnkMap_7100b1e1f4*>(a);
    u32* key = static_cast<u32*>(b);
    Unk2_7100b1e1f4* found = nullptr;
    if (self->field_0x10.count) {
        u32 index = *key % self->field_0x10.capacity;
        Unk2_7100b1e1f4** slot = &self->field_0x10.data[index];
        if (slot) {
            found = *slot;
            while (found && found->field_0x0 != *key)
                found = found->field_0x20;
        }
    }
    UnkList_7100b1e1f4* list;
    if (found) {
        list = found->field_0x8;
    } else if (create) {
        list = static_cast<UnkList_7100b1e1f4*>(AllocateObject(0x30, 0xc));
        list->field_0x0 = &g_unk_7101a9a900[2];
        list->field_0x8 = 0;
        list->field_0x10 = nullptr;
        list->field_0x18 = nullptr;
        list->field_0x20 = GetDefaultAllocator();
        list->field_0x28 = 0x13;
        Unk2_7100b1e1f4** slot = nullptr;
        if (self->field_0x10.count) {
            u32 index = *key % self->field_0x10.capacity;
            slot = &self->field_0x10.data[index];
        }
        Unk2_7100b1e1f4* old = *slot;
        Unk2_7100b1e1f4* node = static_cast<Unk2_7100b1e1f4*>(self->field_0x0->Allocate(0x28, 8, self->field_0x8));
        if (node) {
            node->field_0x0 = *key;
            node->field_0x8 = list;
            node->field_0x10 = nullptr;
            node->field_0x18 = nullptr;
            node->field_0x20 = nullptr;
        }
        node->field_0x20 = old;
        *slot = node;
        if (self->field_0x40 == nullptr) {
            self->field_0x40 = node;
        } else if (self->field_0x38 != nullptr) {
            node->field_0x18 = self->field_0x38;
            self->field_0x38->field_0x10 = node;
        }
        u32 n = self->field_0xc;
        self->field_0x38 = node;
        self->field_0xc = n + 1;
    } else {
        list = nullptr;
    }
    return reinterpret_cast<UnkUnit1674List*>(list);
}
