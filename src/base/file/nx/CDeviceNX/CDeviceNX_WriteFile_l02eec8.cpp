// base::file::nx::CDeviceNX's unit: writes a whole file at the device's full path, creating its directory
// first when asked and committing the save data when asked; 0 on success, 0x7fffffff when the directory
// could not be made, 4 for any other failure.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "game/UnkTU57.h"
#include "types.h"

namespace nn {
struct Result {
    u32 value;
    bool IsSuccess() const { return value == 0; }
};
}  // namespace nn

namespace nn::fs {
struct FileHandle {
    void* handle;
};
struct WriteOption {
    s32 flags;
};
nn::Result CreateDirectory(const char* path);
nn::Result CreateFile(const char* path, s64 size);
nn::Result OpenFile(FileHandle* out, const char* path, s32 mode);
nn::Result WriteFile(FileHandle handle, s64 offset, const void* buffer, u64 size, const WriteOption& option);
nn::Result SetFileSize(FileHandle handle, s64 size);
void CloseFile(FileHandle handle);
nn::Result CommitSaveData(const char* name);
}  // namespace nn::fs

using base::global::CRntString;

bool fn_710008e374(const CRntString* path, CRntString* dir, CRntString* name, CRntString* ext);

// A string built empty out of line (fn_710007e6c4).
struct UnkEmptyString_l02eec8 {
    u8 str[0x30];

    CRntString* Str() { return reinterpret_cast<CRntString*>(str); }
    UnkEmptyString_l02eec8() { fn_710007e6c4(str); }
    ~UnkEmptyString_l02eec8() { Str()->~CRntString(); }
};

static inline const char* Text_l02eec8(const CRntString& s) { return s.data ? s.data : g_empty_text; }

// The directory part of a path.
inline void SplitDirectory_l02eec8(const CRntString& path, CRntString* dir) {
    CRntString name(Text_l02eec8(path));
    fn_710008e374(&name, dir, nullptr, nullptr);
}

// Creates the device's directory `dir` when it is not there yet; 0 when it is there (or was made).
inline s32 EnsureDirectory_l02eec8(void* table, CRntString* dir, bool commit) {
    s32 ret = 0;
    if (fn_710002e168(table, dir) == 1) {
        CRntString full = fn_710002df80(table, *dir);
        nn::Result created = nn::fs::CreateDirectory(Text_l02eec8(full));
        ret = created.IsSuccess() ? 0 : 0x7fffffff;
        if (created.IsSuccess() && commit) {
            nn::Result committed = nn::fs::CommitSaveData("savedata");
            ret = (created.value | committed.value) == 0 ? 0 : 0x7fffffff;
        }
    }
    return ret;
}

s32 fn_710002eec8(void* table, void* path, void* data, u64 size, bool commit, bool create) {
    CRntString full = fn_710002df80(table, *static_cast<CRntString*>(path));
    if (create) {
        UnkEmptyString_l02eec8 dir;
        SplitDirectory_l02eec8(full, dir.Str());
        if (s32 ret = EnsureDirectory_l02eec8(table, dir.Str(), commit))
            return ret;
    }
    nn::Result result = nn::fs::CreateFile(Text_l02eec8(full), size);
    if (result.IsSuccess() || (result.value & 0x3fffff) == 0x402) {
        nn::fs::FileHandle file;
        result = nn::fs::OpenFile(&file, Text_l02eec8(full), 6);
        if (result.IsSuccess()) {
            nn::fs::WriteOption option = {1};
            result = nn::fs::WriteFile(file, 0, data, size, option);
            if (!result.IsSuccess()) {
                nn::fs::CloseFile(file);
            } else {
                result = nn::fs::SetFileSize(file, size);
                nn::fs::CloseFile(file);
                if (result.IsSuccess() && commit)
                    result = nn::fs::CommitSaveData("savedata");
            }
        }
    }
    return result.IsSuccess() ? 0 : 4;
}
