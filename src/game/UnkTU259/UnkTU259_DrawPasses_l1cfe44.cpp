// Engine unit 259: draws the queued instanced items of the current pass, binding each item (or testing its
// state in the plain path) and issuing one set of indexed draws per matrix.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGfxJ_b0154.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkTU258.h"
#include "game/UnkTU259.h"
#include "types.h"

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

static inline void BindBuffers(void* vertices, void* indices) {
    fn_7100161800(indices);
    fn_7100154420(vertices);
}

static inline void DrawShape(const UnkShape_l1cfe44* shape) {
    BindBuffers(shape->field_0x0, shape->field_0x8);
    if (fn_7100159c80()) {
        const u32 range_count = shape->range_count;
        for (u32 i = 0; i < range_count; ++i)
            DrawIndexedFromCurrentState(shape->ranges[i].field_0x8, shape->ranges[i].field_0xc);
    }
}

void fn_71001cfe44(UnkGfxJ_b0154* self) {
    const bool special = self->kind == 1 || self->kind == 0x10;
    u32 count = special ? self->special_list.count : self->list.count;
    if (count == 0)
        return;
    UnkPassEntry_l1cfe44* entry = special ? self->special_list.entries : self->list.entries;
    if (self->bind_items) {
        for (; count != 0; --count, ++entry) {
            UnkCmd_l1cfe44* cmd = entry->cmd;
            UnkItem_l1cfe44* item = cmd->item;
            if (item->field_0x18 != self->kind)
                continue;
            if (self->bound_item == item) {
                g_unk_716e554938++;
            } else {
                fn_71001d010c(reinterpret_cast<UnkGfx_l1d010c*>(self), reinterpret_cast<UnkDrawItem_l1d010c*>(item),
                              false);
            }
            self->bound_matrix = &g_unk_7101a1a680;
            UnkShape_l1cfe44* shape = cmd->shape;
            fn_71001d03f8(reinterpret_cast<UnkGfx258_b0247*>(self), shape, false, false);
            for (u32 i = 0; i < entry->matrix_count; ++i) {
                fn_710015e4b0(self->uniforms, 0, self->matrix_location, 4, 1, entry->matrices[i], 1);
                DrawShape(shape);
            }
        }
    } else {
        for (; count != 0; --count, ++entry) {
            UnkCmd_l1cfe44* cmd = entry->cmd;
            UnkItem_l1cfe44* item = cmd->item;
            if (item->field_0x18 != self->kind)
                continue;
            if (self->mode == 2) {
                if (!item->field_0xa9 || !item->field_0xb0 || item->field_0x80)
                    continue;
                fn_710015ab00(item->field_0x48);
            }
            self->bound_matrix = &g_unk_7101a1a680;
            UnkShape_l1cfe44* shape = cmd->shape;
            fn_71001d03f8(reinterpret_cast<UnkGfx258_b0247*>(self), shape, false, false);
            const u32 matrix_count = entry->matrix_count;
            for (u32 i = 0; i < matrix_count; ++i) {
                fn_710015e4b0(self->uniforms, 0, self->matrix_location, 4, 1, entry->matrices[i], 1);
                DrawShape(shape);
            }
        }
    }
}
