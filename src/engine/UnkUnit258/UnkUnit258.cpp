// Engine unit 258 (graphics, next to the graphics system behind g_unk_710b372a98).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGfx258_b0247.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkGfxItem_0x20 {
    u8 pad_0x0[0x20];
};

struct UnkGfxItemList {
    u8 pad_0x0[0x34];
    u32 count;
    UnkGfxItem_0x20* items;
};

struct UnkGfxSubmit {
    u8 pad_0x0[0x8];
    UnkGfxItemList* list;
    u8 pad_0x10[0x8];
    void* single;
    u8 pad_0x20[0x10];
    u64 field_0x30;
};

// Stores the submission's value in the graphics system, then hands it its single item or, without
// one, the list's items from the last to the first.
void fn_71001c4720(UnkGfxSubmit* self) {
    UnkGlobal_710b372a98* gfx = g_unk_710b372a98;
    UnkGfxItemList* list = self->list;
    void* single = self->single;
    reinterpret_cast<UnkGfx258_b0247*>(gfx)->field_0x317ab28 =
        reinterpret_cast<const base::math::Matrix44*>(self->field_0x30);
    if (single) {
        fn_71001d0638(gfx, self->single, nullptr, 0);
        return;
    }
    for (u32 n = list->count; n != 0; --n)
        fn_71001d0638(gfx, &list->items[n - 1], nullptr, 0);
}
