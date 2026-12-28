// GUI::CSpriteGrid's unit (unit 2757 of tools/tu_map.py, the name from reflection): the constructor,
// over the display object's (fn_71011cce1c, game/UnkGuiDisplayObject.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/math/CVector.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2746.h"

using base::global::CFilePathStrId;

extern char g_unk_7101cb6ac8[];  // CSpriteGrid's vtable

struct UnkGuiSpriteGrid {
    char* vtable;
    u8 base_0x8[0x181];
    bool field_0x189;
    u8 pad_0x18a[0x6];
    u64 field_0x190;
    CFilePathStrId path;  // 0x198: the texture's
    u64 field_0x1a0;
    u64 field_0x1a8;
    u8 color[0x10];  // 0x1b0
    base::math::CVector2D field_0x1c0;
    base::math::CVector2D field_0x1c8;
    u32 field_0x1d0;
    s32 field_0x1d4;
    s32 field_0x1d8;
    u32 field_0x1dc;
    bool field_0x1e0;
    bool field_0x1e1;
    bool field_0x1e2;
};
static_assert(__builtin_offsetof(UnkGuiSpriteGrid, field_0x1d8) == 0x1d8, "UnkGuiSpriteGrid layout");

void fn_71011fca70(UnkGuiSpriteGrid* self) {
    fn_71011cce1c(reinterpret_cast<UnkGuiDisplayObject*>(self));
    self->vtable = g_unk_7101cb6ac8 + 0x10;
    self->field_0x189 = false;
    self->field_0x190 = 0;
    self->path.data = nullptr;
    // The empty path, from the pool (made on first use).
    if (!g_file_path_pool)
        base::global::EnsureFilePathPool();
    self->path.data = &g_file_path_pool->empty;
    self->field_0x1a0 = 0;
    self->field_0x1a8 = 0;
    fn_71011c1728(self->color);
    self->field_0x1c0.x = 0.0f;
    self->field_0x1c0.y = 0.0f;
    self->field_0x1c8.x = 0.0f;
    self->field_0x1c8.y = 0.0f;
    self->field_0x1d0 = 0;
    self->field_0x1d4 = 0;
    self->field_0x1d8 = 0;
    self->field_0x1dc = 0;
    self->field_0x1e0 = false;
    self->field_0x1e1 = false;
    self->field_0x1e2 = false;
}
