// CAIComponent's unit (tools/tu_map.py): a pool-backed list's destructor and its deleting destructor
// (shaped like fn_71003f9ee8 and fn_71003fab14 in src/clones/, but with a word at 0x20 before the
// allocator, nodes linked at +0x18, and their own vtables).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "types.h"

extern char g_unk_7101cb25b8[];
extern char g_unk_7101cb25d8[];

struct UnkWidePoolNode_b44a3 {
    u8 pad_0x0[0x18];
    char* next;  // 0x18
};

struct UnkWidePoolListBase_b44a3 {
    char* vtable;
    u32 count;
    char* head;
    char* tail;
    u64 field_0x20;
    base::IAllocator* allocator;
    u32 flags;

    ~UnkWidePoolListBase_b44a3() {
        vtable = g_unk_7101cb25d8 + 0x10;
        FreeNodes();
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
    void FreeNodes() {
        for (char* n = head; n;) {
            char* next = reinterpret_cast<UnkWidePoolNode_b44a3*>(n)->next;
            allocator->Free(n);
            n = next;
        }
    }
};

struct UnkWidePoolList_b44a3 : UnkWidePoolListBase_b44a3 {
    base::BlockPool pool;  // 0x38

    ~UnkWidePoolList_b44a3() {
        vtable = g_unk_7101cb25b8 + 0x10;
        pool.ignore_frees = true;
        FreeNodes();
        count = 0;
        __builtin_memset(&head, 0, 0x10);
        allocator = nullptr;
    }
};
static_assert(sizeof(UnkWidePoolList_b44a3) == 0x78, "UnkWidePoolList_b44a3 placeholder layout");

void fn_71010f9660(UnkWidePoolList_b44a3* self) {
    self->~UnkWidePoolList_b44a3();
}

void fn_7101115cb4(UnkWidePoolList_b44a3* self) {
    self->~UnkWidePoolList_b44a3();
    __builtin_operator_delete(self);
}
