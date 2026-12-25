// GUI::CSamusMenuComposition's unit (1714): refills a pooled, doubly linked list of strings with the pieces of
// `str` split at `separator`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/BlockPool.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "game/UnkTU57.h"
#include "types.h"

struct UnkStrNode_b6f {
    base::global::CRntString string;
    UnkStrNode_b6f* next;  // 0x30
    UnkStrNode_b6f* prev;  // 0x38

    void Init() {
        fn_710007e6c4(&string);
        next = nullptr;
        prev = nullptr;
    }
};
static_assert(sizeof(UnkStrNode_b6f) == 0x40, "node size");

// The layout of UnkParentPoolList (base/UnkParentPoolList.h).
struct UnkStrList_b6f {
    void** vtable;
    u32 count;                      // 0x8
    UnkStrNode_b6f* head;           // 0x10
    UnkStrNode_b6f* tail;           // 0x18
    u32 flags;                      // 0x20
    base::IAllocator* allocator;    // 0x28: the pool below, once it has a buffer
    base::IAllocator* pool_parent;  // 0x30: the pool's parent when set, else the allocator
    base::BlockPool pool;           // 0x38

    // How many nodes the pool's buffer has room for.
    u32 Capacity() const { return pool.blocks.size / sizeof(UnkStrNode_b6f); }
    void* PoolBuffer() const { return pool.blocks.buffer; }

    void Clear() {
        for (UnkStrNode_b6f* node = head; node;) {
            UnkStrNode_b6f* next = node->next;
            CRntString_Destroy(&node->string);
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    // Gives the pool a buffer for `n` nodes when the one it has is too small. The list must be empty.
    void Reserve(u32 n) {
        if (Capacity() >= n)
            return;
        base::IAllocator* current = allocator;
        base::IAllocator* own = pool_parent;
        base::IAllocator* parent = own ? own : current;
        u32 buffer_flags = flags;
        if (void* buffer = PoolBuffer()) {
            BlockFreeList_Reset(&pool.blocks);
            pool.parent->Free(buffer);
            pool.parent = nullptr;
        }
        if (n) {
            if (!parent)
                parent = GetDefaultAllocator();
            pool.parent = parent;
            u64 size = (u64)n * sizeof(UnkStrNode_b6f);
            void* buffer = parent->Allocate(size, 8, buffer_flags);
            BlockFreeList_Init(&pool.blocks, buffer, size, sizeof(UnkStrNode_b6f));
        }
        allocator = &pool;
    }

    // Appends an empty string.
    UnkStrNode_b6f* PushBack() {
        auto* node = static_cast<UnkStrNode_b6f*>(allocator->Allocate(sizeof(UnkStrNode_b6f), 8, flags));
        if (node)
            node->Init();
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->prev = tail;
            node->next = nullptr;
            tail = node;
            ++count;
        }
        return node;
    }
};

void fn_7100b6f1a8(const char* str, const char* separator, UnkStrList_b6f* out) {
    out->Clear();

    u32 str_length = strlen(str);
    u32 separator_length = strlen(separator);

    s32 pieces = 0;
    for (const char* p = str; p;) {
        const char* hit = strstr(p, separator);
        ++pieces;
        p = hit ? hit + separator_length : nullptr;
    }
    out->Reserve(pieces);

    for (u32 consumed = 0; consumed < str_length;) {
        const char* end = strstr(str, separator);
        if (!end) {
            u64 rest = strlen(str);
            if (rest == 0)
                return;
            end = str + rest;
        }
        UnkStrNode_b6f* node = out->PushBack();
        u32 length = end - str;
        CRntString_AssignPrefix(&node->string, str, length);
        u32 step = length + separator_length;
        consumed += step;
        str += step;
    }
}
