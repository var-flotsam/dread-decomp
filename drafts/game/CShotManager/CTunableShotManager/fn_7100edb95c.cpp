// CShotManager::CTunableShotManager: copy of a block of eight file-path ids, each default-constructed
// and then taking the other's id with an added reference. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "game/UnkPathIds_0x40.h"
#include "types.h"

static inline void TakePathId(UnkEmptyPathId& dst, const UnkEmptyPathId& src) {
    dst.data = src.data;
    if (&g_file_path_pool->empty != dst.data)
        ++dst.data->ref_count;
}

void fn_7100edb95c(UnkPathIds_0x40* self, const UnkPathIds_0x40* other) {
    new (self) UnkPathIds_0x40;
    TakePathId(self->field_0x0, other->field_0x0);
    TakePathId(self->field_0x8, other->field_0x8);
    TakePathId(self->field_0x10, other->field_0x10);
    TakePathId(self->field_0x18, other->field_0x18);
    TakePathId(self->field_0x20, other->field_0x20);
    TakePathId(self->field_0x28, other->field_0x28);
    TakePathId(self->field_0x30, other->field_0x30);
    TakePathId(self->field_0x38, other->field_0x38);
}
