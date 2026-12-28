// Engine unit 259: draws the instanced batches of the current pass: binds each batch's item (or tests its
// state in the plain path), uploads the instances' matrices once a frame and draws every range of the shape
// for all instances.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/math/CVector.h"
#include "game/UnkGfxJ_b0154.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU180.h"
#include "game/UnkTU182.h"
#include "game/UnkTU230.h"
#include "game/UnkTU258.h"
#include "game/UnkTU259.h"
#include "game/UnkTU58.h"
#include "types.h"

using base::math::CVector4D;
using base::math::Matrix44;

extern const base::math::CVector4D g_unk_7101647c0c __attribute__((visibility("hidden")));
extern __attribute__((visibility("hidden"))) s32 g_unk_716e595b78;  // flips between 0 and 1 each frame
extern __attribute__((visibility("hidden"))) f32 g_unk_716e589b68[];  // the matrices being uploaded
void fn_7100162330(void* indices, UnkGfxBuffer252* instances);
void fn_710015ac00(u32 a, u32 unused, u32 index, u32 b, u32 c, u32 d);

struct UnkDrawRange_l1cfe44 {
    u8 pad_0x0[8];
    u32 field_0x8;
    u32 field_0xc;
    u8 pad_0x10[0x18];
};

struct UnkShape_l1cfe44 {
    void* field_0x0;
    void* field_0x8;
    u8 pad_0x10[4];
    u32 range_count;               // 0x14
    UnkDrawRange_l1cfe44* ranges;  // 0x18
};

struct UnkItem_l1cfe44 {
    u8 pad_0x0[0x18];
    u32 field_0x18;
    u8 pad_0x1c[0x48 - 0x1c];
    u32 field_0x48;
    u8 pad_0x4c[0x80 - 0x4c];
    u8 field_0x80;
    u8 pad_0x81[0xa9 - 0x81];
    u8 field_0xa9;
    u8 pad_0xaa[0xb0 - 0xaa];
    u8 field_0xb0;
};

struct UnkCmd_l1cfe44 {
    UnkShape_l1cfe44* shape;
    UnkItem_l1cfe44* item;
};

// The model of a batch: one instance buffer per frame in flight, and the frame each was filled in.
struct UnkModel_l1cf9ec {
    u8 pad_0x0[0x29b8];
    UnkGfxBuffer252* instance_buffers[2];  // 0x29b8
    u32 filled_frames[2];                  // 0x29c8
};

static inline void UploadInstances(UnkGfxBuffer252* buffer, u32 count) {
    fn_7100161d70(buffer);
    const u32 size = count * 16;
    fn_7100161e60(buffer, 0xd, 0x30, 0, fn_71001622f0(4, 3), g_unk_716e589b68, size, 0);
    fn_7100161e60(buffer, 0xe, 0x30, 0x10, fn_71001622f0(4, 3), nullptr, size, 0);
    fn_7100161e60(buffer, 0xf, 0x30, 0x20, fn_71001622f0(4, 3), nullptr, size, 0);
    fn_7100161dc0(buffer);
}

static inline void BindBuffers(void* vertices, void* indices, UnkGfxBuffer252* instances) {
    fn_7100162330(indices, instances);
    fn_7100154420(vertices);
}

void fn_71001cf9ec(UnkGfxJ_b0154* self) {
    const bool special = self->kind == 1 || self->kind == 0x10;
    u32 count = special ? self->special_list.count : self->list.count;
    if (count == 0)
        return;
    UnkPassEntry_l1cfe44* next = special ? self->special_list.entries : self->list.entries;
    self->bound_matrix = &g_unk_7101a1a680;
    self->field_0x317acb8 = nullptr;
    for (; count != 0; --count) {
        UnkPassEntry_l1cfe44* entry = next++;
        UnkCmd_l1cfe44* cmd = entry->cmd;
        if (self->bind_items) {
            UnkItem_l1cfe44* item = cmd->item;
            if (item->field_0x18 != self->kind)
                continue;
            if (self->bound_item == item) {
                g_unk_716e554938++;
            } else {
                fn_71001d010c(reinterpret_cast<UnkGfx_l1d010c*>(self), reinterpret_cast<UnkDrawItem_l1d010c*>(item),
                              false);
            }
        } else if (self->mode == 2) {
            UnkItem_l1cfe44* item = cmd->item;
            if (item->field_0x18 != self->kind || !item->field_0xa9 || !item->field_0xb0 || item->field_0x80)
                continue;
            fn_710015ab00(item->field_0x48);
        }

        const u32 instance_count = entry->matrix_count < 0x100 ? entry->matrix_count : 0x100;
        UnkModel_l1cf9ec* model = static_cast<UnkModel_l1cf9ec*>(entry->field_0x0);
        UnkGfxBuffer252* instances = model->instance_buffers[static_cast<u32>(g_unk_716e595b78)];
        const u32 frame = g_unk_7101d58e48;
        if (model->filled_frames[static_cast<u32>(g_unk_716e595b78)] != frame) {
            for (u32 i = 0; i < instance_count; ++i) {
                const Matrix44* matrix = entry->matrices[i];
                memcpy(&g_unk_716e589b68[i * 12], matrix->m, 12 * sizeof(f32));
            }
            UploadInstances(instances, instance_count);
            static_cast<UnkModel_l1cf9ec*>(entry->field_0x0)->filled_frames[static_cast<u32>(g_unk_716e595b78)] =
                frame;
        }

        u64 location;
        if (fn_71001aa0b4(self->program, 0, 0x10d, &location)) {
            CVector4D instanced = g_unk_7101647c0c;
            fn_710015e1f0(self->uniforms, 0, location, 4, &instanced.x);
        }
        UnkShape_l1cfe44* shape = cmd->shape;
        fn_71001d03f8(reinterpret_cast<UnkGfx258_b0247*>(self), shape, false, false);
        const u32 range_count = shape->range_count;
        BindBuffers(shape->field_0x0, shape->field_0x8, instances);
        if (fn_7100159c80()) {
            for (u32 i = 0; i < range_count; ++i)
                fn_710015ac00(0, 0, shape->ranges[i].field_0x8, shape->ranges[i].field_0xc, 0, instance_count);
        }
        self->field_0x317acb8 = cmd;
    }

    u64 location;
    if (self->program != nullptr && fn_71001aa0b4(self->program, 0, 0x10d, &location)) {
        CVector4D plain = {0.0f, 0.0f, 0.0f, 0.0f};
        fn_710015e1f0(self->uniforms, 0, location, 4, &plain.x);
    }
}
