// CDeviceNX's unit (tools/tu_map.py unit 38): deletes a directory, optionally deleting the files listed
// in it first (committing the save data after each if asked).
//
// DRAFT: the text is right, but it needs fn_710002e6e0 (not yet written; same unit) defined in this same file: the
// compiler then knows that the callee keeps no pointer to the list and reads its head only once. With a stand-in
// body for that callee it graded 0 differing instructions; with the callee only declared it does not match.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
struct UnkStrNode_l02e224 {
    CRntString str;
    UnkStrNode_l02e224* next;  // 0x30
};
static_assert(__builtin_offsetof(UnkStrNode_l02e224, next) == 0x30, "layout");

// The list of strings, with its own vtable.
struct UnkStrList_l02e224 : base::UnkVtableList<UnkStrNode_l02e224> {
    UnkStrList_l02e224() {
        vtable = g_unk_7101a1a070 + 2;
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkStrList_l02e224() {
        vtable = g_unk_7101a1a070 + 2;
        UnkStrNode_l02e224* n = head;
        if (!n)
            return;
        base::IAllocator* nodes_allocator = allocator;
        do {
            UnkStrNode_l02e224* next = n->next;
            n->~UnkStrNode_l02e224();
            nodes_allocator->Free(n);
            n = next;
        } while (n);
    }
};

u32 fn_710002e6e0(void* table, const CRntString* path, u32 mode, bool a, bool b, UnkStrList_l02e224* out);

// Deletes one listed file of the device, committing the save data after it when asked.
inline void DeleteListedFile(void* table, const CRntString& path, bool commit) {
    CRntString file = fn_710002df80(table, path);
    if (nn::fs::DeleteFile(file.data) == 0 && commit)
        nn::fs::CommitSaveData("savedata");
}

s32 fn_710002e224(void* table, void* entry, bool delete_files, bool commit) {
    const CRntString* path = static_cast<const CRntString*>(entry);
    CRntString full = fn_710002df80(table, *path);
    if (delete_files) {
        UnkStrList_l02e224 files;
        u32 listed = fn_710002e6e0(table, path, 0, false, true, &files);
        if (listed == 0) {
            for (UnkStrNode_l02e224* n = files.head; n; n = n->next)
                DeleteListedFile(table, n->str, commit);
        }
    }
    s32 result = nn::fs::DeleteDirectory(full.data ? full.data : g_empty_text);
    return result == 0 ? 0 : 0x7fffffff;
}
