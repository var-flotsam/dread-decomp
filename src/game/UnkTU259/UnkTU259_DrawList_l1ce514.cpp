// Unit 259 (graphics): walks the masked draw-list entries, binding each entry's command once (item,
// program uniforms, matrix state) and drawing it with its own matrix.
// The parameter is this file's view of the graphics system (include/game/UnkTU259.h declares it so): a
// cast inside from another view stops CodeGenPrepare sharing one base register for the 0x317a978 block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector4.h"
#include "game/UnkGfx258_b0247.h"
#include "game/UnkTU177.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU194.h"
#include "game/UnkTU230.h"
#include "game/UnkTU258.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkDrawListEntry_l1ce514 {
    u32 mask;
    u8 pad_0x4[0x4];
    UnkRenderCmd_b0247* cmd;  // 0x8
    u8 pad_0x10[0x10];
    const base::math::Matrix44* matrix;  // 0x20
    u8 pad_0x28[0x28];
};
static_assert(sizeof(UnkDrawListEntry_l1ce514) == 0x50);

// The draw-pass state block at 0x317a978 of the graphics system.
struct UnkDrawPass_l1ce514 {
    u32 entry_count;  // 0x0
    u8 pad_0x4[0x1c];
    u32 mask;  // 0x20
    u8 pad_0x24[0x1b0 - 0x24];
    const base::math::Matrix44* matrix;  // 0x1b0
    u8 pad_0x1b8[0x340 - 0x1b8];
    UnkRenderCmd_b0247* bound_cmd;    // 0x340
    UnkRenderItem_b0247* bound_item;  // 0x348
    u8 pad_0x350[0x470 - 0x350];
    u64 matrix_location;  // 0x470
    u8 pad_0x478[0x5f0 - 0x478];
    UnkUniformTables* state;    // 0x5f0
    void* program;  // 0x5f8
};

struct UnkGfx_l1ce514 {
    u8 pad_0x0[0x3178188];
    UnkDrawListEntry_l1ce514 entries[0x7f];  // 0x3178188
    u8 pad_0x317a938[0x317a978 - 0x317a938];
    UnkDrawPass_l1ce514 pass;  // 0x317a978
    u8 pad_0x317af78[0x318366b - 0x317af78];
    u8 bind_items;  // 0x318366b
};
static_assert(__builtin_offsetof(UnkGfx_l1ce514, bind_items) == 0x318366b);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001ce514(UnkGfx_l1ce514* self) {
    UnkDrawPass_l1ce514& pass = self->pass;
    pass.bound_cmd = nullptr;
    bool drawn = true;
    for (u64 i = 0; i < pass.entry_count; i++) {
        UnkDrawListEntry_l1ce514* entry = &self->entries[i];
        if (!(entry->mask & pass.mask))
            continue;
        UnkRenderCmd_b0247* cmd = entry->cmd;
        if (pass.bound_cmd == cmd) {
            if (!drawn) {
                drawn = false;
                continue;
            }
        } else {
            pass.matrix = &g_unk_7101a1a680;
            UnkRenderItem_b0247* item = cmd->item;
            if (pass.bound_item == item) {
                g_unk_716e554938++;
            } else if (self->bind_items) {
                fn_71001d010c(reinterpret_cast<UnkGfx_l1d010c*>(self),
                              reinterpret_cast<UnkDrawItem_l1d010c*>(item), true);
            } else {
                u64 location;
                if (fn_71001aa0b4(pass.program, 1, fn_7100167cc0(0), &location)) {
                    base::math::CVector4D value;
                    value.x = g_unk_71016477b4.x;
                    value.y = g_unk_71016477b4.y;
                    value.z = g_unk_71016477b4.z;
                    value.w = g_unk_71016477b4.w;
                    fn_710015e1f0(pass.state, 1, location, 4, &value.x);
                }
            }
            fn_71001d03f8(reinterpret_cast<UnkGfx258_b0247*>(self), cmd->field_0x0, true, false);
            pass.bound_cmd = pass.program ? cmd : nullptr;
            drawn = false;
            if (!fn_7100159c80())
                continue;
        }
        drawn = true;
        fn_710015e4b0(pass.state, 0, pass.matrix_location, 4, 1, entry->matrix, 1);
        if (fn_7100159c80()) {
            DrawIndexedFromCurrentState(0, -1);
            drawn = true;
        }
    }
}
