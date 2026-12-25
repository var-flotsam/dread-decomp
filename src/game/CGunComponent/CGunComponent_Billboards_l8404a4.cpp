// CGunComponent's unit: reflected call that reads an object name and up to three billboard
// descriptions (path, grid, mode, size) from the stream and creates them on the named object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/UnkTU437.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntFile;
using base::global::CStrId;

struct UnkGunBillboards_ovb0049;

struct UnkGunBillboardKey_ovb0049 {
    s32 kind;
    u8 index;
};

void fn_71008366fc(UnkGunBillboards_ovb0049* self, const void* path, u32 columns, u32 rows, u32 mode,
                   UnkGunBillboardKey_ovb0049 key, f32 size);

static inline bool HasMore(const CRntFile* file) {
    return file->position < file->size;
}

bool fn_71008404a4(char* self, CRntFile* file) {
    const char* name;
    const char* path;
    u32 columns;
    u32 rows;
    u32 mode;
    f32 size;
    CRntFile_ReadCString(file, &name);
    CRntFile_ReadCString(file, &path);
    CRntFile_Read(file, &columns, 4, 1);
    CRntFile_Read(file, &rows, 4, 1);
    CRntFile_Read(file, &mode, 4, 1);
    CRntFile_Read(file, &size, 4, 1);
    CStrId id(name, true);
    if (void* object = fn_710034df0c(self, &id)) {
        UnkGunBillboards_ovb0049* billboards = static_cast<UnkGunBillboards_ovb0049*>(object);
        UnkGunBillboardKey_ovb0049 key = {1, 0};
        {
            CFilePathStrId pathId(path, true);
            fn_71008366fc(billboards, &pathId, columns, rows, mode, key, size);
        }
        if (HasMore(file)) {
            CRntFile_ReadCString(file, &path);
            CRntFile_Read(file, &columns, 4, 1);
            CRntFile_Read(file, &rows, 4, 1);
            CRntFile_Read(file, &mode, 4, 1);
            CRntFile_Read(file, &size, 4, 1);
            key.index = 1;
            CFilePathStrId pathId(path, true);
            fn_71008366fc(billboards, &pathId, columns, rows, mode, key, size);
        }
        if (HasMore(file)) {
            CRntFile_ReadCString(file, &path);
            CRntFile_Read(file, &columns, 4, 1);
            CRntFile_Read(file, &rows, 4, 1);
            CRntFile_Read(file, &mode, 4, 1);
            CRntFile_Read(file, &size, 4, 1);
            key.kind = 2;
            CFilePathStrId pathId(path, true);
            fn_71008366fc(billboards, &pathId, columns, rows, mode, key, size);
        }
    }
    return true;
}
