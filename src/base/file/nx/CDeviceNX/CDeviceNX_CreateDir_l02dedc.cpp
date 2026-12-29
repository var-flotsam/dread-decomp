// base::file::nx::CDeviceNX's unit: counts a use on the file object `*handle` names, builds the full
// path of its path string, creates that directory and commits the save data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/nx/CDeviceNX.h"
#include "base/file/nx/UnkNamedId.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "types.h"

namespace nn {
struct Result {
    u32 value;
    bool IsSuccess() const { return value == 0; }
};
}  // namespace nn

namespace nn::fs {
nn::Result CreateDirectory(const char* path);
nn::Result CommitSaveData(const char* name);
}  // namespace nn::fs

using base::global::CRntString;

struct UnkDeviceFile_710002dedc {
    u8 unk_0x0[0x10];
    CRntString path;  // 0x10
    u8 unk_0x40[0x4];
    s32 use_count;  // 0x44
};

s32 fn_710002dedc(u8* self,UnkDeviceFile_710002dedc** handle) {
    void* table = &reinterpret_cast<UnkNamedId_710002ddc0*>(self)->name;
    (*handle)->use_count++;
    CRntString full = fn_710002df80(table, (*handle)->path);
    nn::Result created = nn::fs::CreateDirectory(full.data ? full.data : g_empty_text);
    s32 ret = 0x7fffffff;
    if (created.IsSuccess()) {
        nn::Result committed = nn::fs::CommitSaveData("savedata");
        if ((created.value | committed.value) == 0)
            ret = 0;
    }
    return ret;
}
