// Empties the six id lists of a set (two string-id lists and four file-path-id lists).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkPooledId.h"
#include "types.h"

using UnkId = UnkPooledId<&g_string_pool>;
using UnkPathId = UnkPooledId<&g_file_path_pool>;

struct UnkIdSet {
    base::global::CRntVector<UnkId> field_0x0;
    base::global::CRntVector<UnkId> field_0x28;
    base::global::CRntVector<UnkPathId> field_0x50;
    base::global::CRntVector<UnkPathId> field_0x78;
    base::global::CRntVector<UnkPathId> field_0xa0;
    base::global::CRntVector<UnkPathId> field_0xc8;
};

void fn_7100ee7134(UnkIdSet* self) {
    self->field_0x28.Clear();
    self->field_0x0.Clear();
    self->field_0x50.Clear();
    self->field_0x78.Clear();
    self->field_0xc8.Clear();
    self->field_0xa0.Clear();
}
