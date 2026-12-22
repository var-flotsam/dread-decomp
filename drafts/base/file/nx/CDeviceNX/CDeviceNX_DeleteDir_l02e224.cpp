// CDeviceNX's unit (tools/tu_map.py unit 38): deletes a directory, optionally deleting the files listed
// in it first (committing the save data after each if asked). Names and layouts are placeholders.
#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

namespace nn::fs {
s32 DeleteFile(const char* path);
s32 CommitSaveData(const char* name);
s32 DeleteDirectory(const char* path);
}  // namespace nn::fs

using base::global::CRntString;

// A node of the list of strings the table fills.
struct UnkStrNode_l02e468 {
    CRntString str;
    UnkStrNode_l02e468* next;  // 0x30
};
static_assert(__builtin_offsetof(UnkStrNode_l02e468, next) == 0x30, "layout");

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

u32 fn_710002e6e0(void* table, const CRntString* path, u32 mode, bool a, bool b, UnkStrList_l02e468* out);

// Deletes one listed file of the device, committing the save data after it when asked.
inline void DeleteListedFile(void* table, const CRntString& path, bool commit) {
    CRntString file = fn_710002df80(table, path);
    if (nn::fs::DeleteFile(file.data) == 0 && commit)
        nn::fs::CommitSaveData("savedata");
}

s32 fn_710002e224(void* table, const CRntString* path, bool delete_files, bool commit) {
    CRntString full = fn_710002df80(table, *path);
    if (delete_files) {
        UnkStrList_l02e468 files;
        u32 listed = fn_710002e6e0(table, path, 0, false, true, &files);
        UnkStrNode_l02e468* first = files.head;
        if (listed != 0) {
            files.Destroy(first);
        } else {
            for (UnkStrNode_l02e468* n = first; n; n = n->next)
                DeleteListedFile(table, n->str, commit);
            files.Destroy(first);
        }
    }
    s32 result = nn::fs::DeleteDirectory(full.data ? full.data : g_empty_text);
    return result == 0 ? 0 : 0x7fffffff;
}
