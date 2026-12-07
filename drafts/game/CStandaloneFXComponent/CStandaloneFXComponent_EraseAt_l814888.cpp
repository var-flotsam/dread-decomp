// CStandaloneFXComponent unit: erase the 0x40-byte effect record an index names (destructor fn_710081348c), moving
// each later record down one and destroying the moved-from one. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CStandaloneFXComponent.h"
#include "types.h"

struct __attribute__((packed)) UnkUnaligned64_l814888 {
    u64 value;
};

struct UnkFxRecord_l814888 {
    void* field_0x0;
    base::UnkStrIdMemberOf<g_file_path_pool> path;  // 0x8
    u32 field_0x10;
    UnkUnaligned64_l814888 field_0x14;
    u32 field_0x1c;
    u64 field_0x20;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u64 field_0x38;
};
static_assert(sizeof(UnkFxRecord_l814888) == 0x40, "layout");

static inline void MoveRecord_l814888(UnkFxRecord_l814888* dst, UnkFxRecord_l814888* src) {
    dst->field_0x0 = src->field_0x0;
    dst->path.data = src->path.data;
    src->path.data = &g_file_path_pool->empty;
    dst->field_0x10 = src->field_0x10;
    dst->field_0x14 = src->field_0x14;
    dst->field_0x1c = src->field_0x1c;
    dst->field_0x20 = src->field_0x20;
    dst->field_0x28 = src->field_0x28;
    dst->field_0x2c = src->field_0x2c;
    dst->field_0x30 = src->field_0x30;
    dst->field_0x38 = src->field_0x38;
}

void fn_7100814888(base::global::CRntVector<UnkFxRecord_l814888>* self, const u32* it) {
    u32 index = *it;
    if (self->count <= index)
        return;
    fn_710081348c(reinterpret_cast<UnkStruct_710081348c*>(&self->data[index]));
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkFxRecord_l814888* src = &self->data[i] + 1;
        MoveRecord_l814888(src - 1, src);
        fn_710081348c(reinterpret_cast<UnkStruct_710081348c*>(&self->data[i] + 1));
    }
    self->count = self->count - 1;
}
