// Unit 2577 (CSubAreaManager::CTunableSubAreaManager): frees the six id lists of a set (two string-id lists and
// four file-path-id lists), last to first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkPooledId.h"
#include "types.h"

using UnkId = UnkPooledId<&g_string_pool>;
using UnkPathId = UnkPooledId<&g_file_path_pool>;

struct UnkIdSet_lef2390 {
    base::global::CRntVector<UnkId> field_0x0;
    base::global::CRntVector<UnkId> field_0x28;
    base::global::CRntVector<UnkPathId> field_0x50;
    base::global::CRntVector<UnkPathId> field_0x78;
    base::global::CRntVector<UnkPathId> field_0xa0;
    base::global::CRntVector<UnkPathId> field_0xc8;
};

void fn_7100ef2390(UnkIdSet_lef2390* self) {
    self->field_0xc8.Free();
    self->field_0xa0.Free();
    self->field_0x78.Free();
    self->field_0x50.Free();
    self->field_0x28.Free();
    self->field_0x0.Free();
}
