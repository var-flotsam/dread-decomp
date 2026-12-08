// base::file::nx::CDeviceNX's unit (tools/tu_map.py unit 38): deletes a directory, optionally deleting the
// files listed in it first (and committing the save data after each). Names and layouts are placeholders.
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

CRntString fn_710002df80(void* table, CRntString path);

// A node of a directory listing: a path and the next node.
struct UnkDirEntryNode_l02e224 {
    CRntString path;
    UnkDirEntryNode_l02e224* next;  // 0x30
};

// The list of paths a directory listing fills.
struct UnkDirEntryList_l02e224 : base::UnkVtableList<UnkDirEntryNode_l02e224> {
    UnkDirEntryList_l02e224() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkDirEntryList_l02e224() {
        vtable = g_unk_7101a1a070 + 2;
        base::IAllocator* from = allocator;
        for (UnkDirEntryNode_l02e224* node = head; node;) {
            UnkDirEntryNode_l02e224* next = node->next;
            node->path.~CRntString();
            from->Free(node);
            node = next;
        }
    }
};

u32 fn_710002e6e0(void* table, const CRntString* path, bool a, bool b, bool c, UnkDirEntryList_l02e224* out);

// Deletes one file of the device, committing the save data after it when asked.
static inline void DeleteListedFile(void* table, const CRntString& path, bool commit) {
    CRntString file = fn_710002df80(table, path);
    if (nn::fs::DeleteFile(file.data) == 0 && commit)
        nn::fs::CommitSaveData("savedata");
}

s32 fn_710002e224(void* table, const CRntString* path, bool deleteFiles, bool commit) {
    CRntString full = fn_710002df80(table, *path);
    if (deleteFiles) {
        UnkDirEntryList_l02e224 files;
        u32 listed = fn_710002e6e0(table, path, false, false, true, &files);
        UnkDirEntryNode_l02e224* first = files.head;
        if (listed == 0) {
            for (UnkDirEntryNode_l02e224* node = first; node; node = node->next)
                DeleteListedFile(table, node->path, commit);
        }
    }
    s32 result = nn::fs::DeleteDirectory(full.data ? full.data : g_empty_text);
    return result == 0 ? 0 : 0x7fffffff;
}
