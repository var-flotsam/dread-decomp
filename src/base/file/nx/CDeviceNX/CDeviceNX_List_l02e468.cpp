// CDeviceNX's unit (tools/tu_map.py unit 38): lists the entries under a path. The device's table fills
// a list of strings, which are turned into file-path ids appended to the caller's list (cleared first).
// Names and layouts are placeholders.
#include <new>

#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;

// A node of the list of strings the table fills.
struct UnkStrNode_l02e468 {
    CRntString str;
    UnkStrNode_l02e468* next;  // 0x30
};
static_assert(__builtin_offsetof(UnkStrNode_l02e468, next) == 0x30, "layout");

// A node of the caller's list of file-path ids; it takes the id it is built from.
struct UnkPathNode_l02e468 {
    union {
        CFilePathStrId id;
    };
    UnkPathNode_l02e468* next;

    explicit UnkPathNode_l02e468(CFilePathStrId& from) {
        id.data = from.data;
        from.data = &g_file_path_pool->empty;
        next = nullptr;
    }
    ~UnkPathNode_l02e468() { id.~CFilePathStrId(); }
};

// The list of strings, with its own vtable.
struct UnkStrList_l02e468 : base::UnkVtableList<UnkStrNode_l02e468> {
    UnkStrList_l02e468() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    // Tears the list down given its first node, read before.
    void Destroy(UnkStrNode_l02e468* first) {
        vtable = g_unk_7101a1a070 + 2;
        if (!first)
            return;
        base::IAllocator* nodes_allocator = allocator;
        for (UnkStrNode_l02e468* n = first; n;) {
            UnkStrNode_l02e468* next = n->next;
            n->~UnkStrNode_l02e468();
            nodes_allocator->Free(n);
            n = next;
        }
    }
};

typedef base::UnkVtableList<UnkPathNode_l02e468> UnkPathList_l02e468;

// A file-path id built from a string.
struct UnkBuiltPathId_l02e468 {
    union {
        CFilePathStrId id;
    };

    explicit UnkBuiltPathId_l02e468(const CRntString& str) { fn_710001a270(&id, str, true); }
    ~UnkBuiltPathId_l02e468() { id.~CFilePathStrId(); }
};

struct UnkDeviceNX_l02e468 {
    u8 pad_0x0[0x10];
    u8 table[0x10];  // 0x10
};

u32 fn_710002e6e0(void* table, const CRntString* path, u32 mode, bool a, bool b, UnkStrList_l02e468* out);

u32 fn_710002e468(UnkDeviceNX_l02e468* self, const CFilePathStrId& path, u32 mode, bool a, bool b,
                  UnkPathList_l02e468* out) {
    UnkStrList_l02e468 names;
    ++path.data->reads;
    u32 result = fn_710002e6e0(self->table, &path.data->String(), mode, a, b, &names);
    out->ClearDestroying();
    UnkStrNode_l02e468* first = names.head;
    for (UnkStrNode_l02e468* n = first; n; n = n->next) {
        UnkBuiltPathId_l02e468 id(n->str);
        void* mem = out->allocator->Allocate(sizeof(UnkPathNode_l02e468), 8, out->flags);
        if (mem)
            out->PushBack(new (mem) UnkPathNode_l02e468(id.id));
    }
    names.Destroy(first);
    return result;
}
