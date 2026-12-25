// CDeviceNX's unit (tools/tu_map.py unit 38): deleting a directory and listing one. The two share a file as they do a
// unit: the first reads the list's head only once because the compiler sees that the second keeps no pointer to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/UnkVtableList.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/file/nx/UnkStrList_l02e468.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "types.h"

// The SDK calls in the form the imports carry (results as s32).
namespace nn::fs {
struct DirectoryHandle {
    void* handle;
};
struct DirectoryEntry {
    char name[0x301];
    u8 pad_0x301[3];
    s8 type;  // 0x304, 0 for a directory
    u8 pad_0x305[3];
    s64 size;  // 0x308
};
static_assert(sizeof(DirectoryEntry) == 0x310, "entry layout");
s32 OpenDirectory(DirectoryHandle* out, const char* path, s32 mode);
s32 ReadDirectory(s64* count, DirectoryEntry* entries, DirectoryHandle handle, s64 max);
void CloseDirectory(DirectoryHandle handle);
s32 DeleteFile(const char* path);
s32 CommitSaveData(const char* name);
s32 DeleteDirectory(const char* path);
}  // namespace nn::fs

using base::global::CRntString;

// An array from the default allocator, freed when it goes out of scope.
template <class T>
struct UnkScopedArray_l02e6e0 {
    T* data;

    explicit UnkScopedArray_l02e6e0(u64 count) : data(static_cast<T*>(AllocateArray(count * sizeof(T), 0x16))) {}
    ~UnkScopedArray_l02e6e0() {
        if (data)
            fn_7100083c30(data);
    }
};

// What a listing answers to end the ones above it too.
static const s32 kStopped = 0x7fffffff;

// Deletes one listed file of the device, committing the save data after it when asked.
static inline void DeleteListedFile(void* table, const CRntString& path, bool commit) {
    CRntString file = fn_710002df80(table, path);
    if (nn::fs::DeleteFile(file.data) == 0 && commit)
        nn::fs::CommitSaveData("savedata");
}

// Deletes a directory, with `delete_files` after the files listed in it (committing the save data after each if asked).
s32 fn_710002e224(void* table, void* entry, bool delete_files, bool commit) {
    const CRntString* path = static_cast<const CRntString*>(entry);
    CRntString full = fn_710002df80(table, *path);
    if (delete_files) {
        UnkStrList_l02e468 files;
        u32 listed = fn_710002e6e0(table, path, 0, false, true, &files);
        if (listed == 0) {
            for (UnkStrNode_l02e468* n = files.head; n; n = n->next)
                DeleteListedFile(table, n->str, commit);
        }
        files.Destroy(files.head);
    }
    s32 result = nn::fs::DeleteDirectory(full.data ? full.data : g_empty_text);
    return result == 0 ? 0 : 0x7fffffff;
}

// Lists a directory of the device into a list of paths (directories, files or both, as asked), going down `depth`
// levels: 1 when the directory does not open, else what the last directory below it answered.
u32 fn_710002e6e0(void* table, const CRntString* path, u32 mode, bool a, bool b, UnkStrList_l02e468* out) {
    const s32 depth = mode;
    if (depth < 0)
        return 0;
    CRntString full = fn_710002df80(table, *path);
    UnkScopedArray_l02e6e0<char> name(0x100);
    UnkScopedArray_l02e6e0<nn::fs::DirectoryEntry> entries(0x80);
    nn::fs::DirectoryHandle directory;
    if (nn::fs::OpenDirectory(&directory, full.data ? full.data : g_empty_text, 3) != 0)
        return 1;

    s32 result = 0;
    s64 count = 0;
    if (nn::fs::ReadDirectory(&count, entries.data, directory, 0x80) == 0) {
        s64 next = 0;
        while (count > next) {
            {
                const nn::fs::DirectoryEntry entry = entries.data[next];
                strcpy(name.data, entry.name);
                CRntString child(*path);
                if (path->data && path->data[0])
                    CRntString_AppendChar(&child, '/');
                CRntString_AppendCString(&child, name.data);
                const CRntString item(child);
                const bool is_directory = entry.type == 0;
                const bool is_listed_directory = is_directory && a;
                const bool is_no_listed_file = is_directory || !b;
                if (is_listed_directory == is_no_listed_file)
                    out->Add(item);
                if (is_directory && depth - 1 >= 0)
                    result = fn_710002e6e0(table, &item, depth - 1, a, b, out);
            }
            ++next;
            if (result == kStopped)
                break;
        }
    }
    nn::fs::CloseDirectory(directory);
    return result;
}
