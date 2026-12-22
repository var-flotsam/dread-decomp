// CStandaloneFXComponent's unit: moves an effect instance into the component's instance array at an index,
// moving the later instances up one place; at the end it appends instead. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CStandaloneFXComponent.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkFxScale_ovb0103 {
    f32 x, y, z;
    UnkFxScale_ovb0103(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkFxScale_ovb0103(const UnkFxScale_ovb0103& o) : x(o.x), y(o.y), z(o.z) {}
    f32& At(s32 i) { return (&x)[i]; }
};

struct UnkFxHandle_ovb0103;
struct UnkFxDesc_ovb0103;

// A file-path id (CFilePathStrId's pool); moving it leaves the pool's empty entry behind.
struct UnkFxPath_ovb0103 {
    StringPoolEntry* data;

    UnkFxPath_ovb0103(UnkFxPath_ovb0103&& other) : data(other.data) { other.data = &g_file_path_pool->empty; }
};

struct UnkFxVec3_ovb0103 {
    f32 x, y, z;
    UnkFxVec3_ovb0103(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkFxVec3_ovb0103(const UnkFxVec3_ovb0103& o) : x(o.x), y(o.y), z(o.z) {}
};

struct UnkFxInstance_ovb0103 {
    UnkFxDesc_ovb0103* desc;  // 0x0
    UnkFxPath_ovb0103 path;  // 0x8
    u32 field_0x10;
    UnkFxVec3_ovb0103 offset;  // 0x14
    u32 field_0x20;
    u32 field_0x24;
    UnkFxScale_ovb0103 scale;  // 0x28
    UnkFxHandle_ovb0103* handle;  // 0x38

    UnkFxInstance_ovb0103(UnkFxInstance_ovb0103&& o)
        : desc(o.desc), path(static_cast<UnkFxPath_ovb0103&&>(o.path)), field_0x10(o.field_0x10), offset(o.offset),
          field_0x20(o.field_0x20), field_0x24(o.field_0x24), scale(o.scale), handle(o.handle) {}
};
static_assert(sizeof(UnkFxInstance_ovb0103) == 0x40, "UnkFxInstance_ovb0103 layout");

struct UnkFxVector_ovb0103 {
    UnkFxInstance_ovb0103* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;
};

// Out of line: appends value, growing the array as needed.
void fn_7100815a20(UnkFxVector_ovb0103* self, UnkFxInstance_ovb0103* value);

void fn_710081588c(UnkFxVector_ovb0103* self, UnkFxInstance_ovb0103* value, u32 index) {
    if (index == self->count) {
        fn_7100815a20(self, value);
        return;
    }
    u32 n = self->count;
    u32 new_capacity = self->capacity;
    if (new_capacity <= n && self->step != 0)
        new_capacity = (n / self->step + 1) * self->step;
    fn_7100815758(self, new_capacity);
    for (u32 i = self->count - 1; i >= index;) {
        UnkFxInstance_ovb0103* e = &self->data[i];
        new (&e[1]) UnkFxInstance_ovb0103(static_cast<UnkFxInstance_ovb0103&&>(*e));
        fn_710081348c(reinterpret_cast<UnkStruct_710081348c*>(&self->data[i]));
        if (i-- == 0)
            break;
    }
    new (&self->data[index]) UnkFxInstance_ovb0103(static_cast<UnkFxInstance_ovb0103&&>(*value));
    ++self->count;
}
