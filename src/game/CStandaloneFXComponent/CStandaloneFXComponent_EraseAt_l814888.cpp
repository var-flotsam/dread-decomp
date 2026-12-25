// CStandaloneFXComponent unit: the erase slot of the reflected array of 0x40-byte effect records (destructor
// fn_710081348c): destroys the record an index iterator names and moves the later ones down one, destroying
// each moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/CStandaloneFXComponent.h"
#include "types.h"

// Three floats, copied as a whole.
struct UnkFxFloats_l814888 {
    f32 x, y, z;
};

struct UnkFxRecord_l814888 {
    void* desc;
    base::UnkStrIdMemberOf<g_file_path_pool> path;  // 0x8
    u32 field_0x10;
    UnkFxFloats_l814888 field_0x14;
    UnkFxFloats_l814888 field_0x20;
    u32 field_0x2c;
    u32 field_0x30;
    void* handle;  // 0x38

    UnkFxRecord_l814888(UnkFxRecord_l814888&& other)
        : desc(other.desc), path(static_cast<base::UnkStrIdMemberOf<g_file_path_pool>&&>(other.path)),
          field_0x10(other.field_0x10), field_0x14(other.field_0x14), field_0x20(other.field_0x20),
          field_0x2c(other.field_0x2c), field_0x30(other.field_0x30), handle(other.handle) {}

    // The destructor, out of line.
    void Destroy() { fn_710081348c(reinterpret_cast<UnkStruct_710081348c*>(this)); }
};
static_assert(sizeof(UnkFxRecord_l814888) == 0x40, "layout");

using UnkFxRecords_l814888 = base::global::CRntVector<UnkFxRecord_l814888>;

static inline void EraseAt_l814888(UnkFxRecords_l814888* self, u32 index) {
    if (index >= self->count)
        return;
    self->data[index].Destroy();
    for (u32 i = index; i < self->count - 1; ++i) {
        UnkFxRecord_l814888* src = &self->data[i] + 1;
        new (src - 1) UnkFxRecord_l814888(static_cast<UnkFxRecord_l814888&&>(*src));
        (&self->data[i] + 1)->Destroy();
    }
    self->count = self->count - 1;
}

void fn_7100814888(UnkFxRecords_l814888* self, const u32* it) {
    EraseAt_l814888(self, *it);
}
