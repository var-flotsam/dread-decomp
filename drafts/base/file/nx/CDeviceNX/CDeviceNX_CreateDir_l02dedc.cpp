// A method of the unit of base::file::nx::CDeviceNX: counts a use on the file object `*handle` names,
// builds the full path of its path string, creates that directory and commits the save data.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "types.h"

namespace nn::fs {
s32 CreateDirectory(const char* path);
s32 CommitSaveData(const char* mount);
}  // namespace nn::fs

typedef u32 UnkAliasU32;

struct UnkDeviceFile_710002dedc {
    u8 unk_0x0[0x10];
    base::global::CRntString path;
    u8 unk_0x18[0x2c - sizeof(base::global::CRntString) + 8];
    UnkAliasU32 use_count;
};

struct UnkDevice_710002dedc {
    u8 unk_0x0[0x10];
    u8 table[0x31];
};

base::global::CRntString fn_710002df80(void* table, base::global::CRntString path);

s32 fn_710002dedc(UnkDevice_710002dedc* self, UnkDeviceFile_710002dedc** handle) {
    void* table = &self->table;
    ++(*handle)->use_count;
    base::global::CRntString full = fn_710002df80(table, (*handle)->path);
    s32 created = nn::fs::CreateDirectory(full.data ? full.data : g_empty_text);
    s32 committed = created;
    if (created == 0)
        committed = nn::fs::CommitSaveData("savedata");
    s32 ret = 0;
    if (created != 0 || committed != 0)
        ret = 0x7fffffff;
    return ret;
}
