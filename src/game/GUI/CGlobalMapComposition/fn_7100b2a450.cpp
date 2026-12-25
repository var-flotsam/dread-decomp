// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU2755.h"
#include "game/UnkGuiItemState.h"
#include "game/UnkGuiPos.h"

// A display object as this function reads it: its anchor state at +0x78 and a flag at +0xb5.
struct UnkMapItem_7100b2a450 {
    u8 pad_0x0[0x78];
    UnkGuiItemState field_0x78;  // 0x78
    u8 pad_0x9c[0xb5 - 0x78 - sizeof(UnkGuiItemState)];
    bool field_0xb5;  // 0xb5
};

// A region value (0x58 bytes): its marker at +0x50.
struct UnkMapRegion_7100b2a450 {
    u8 pad_0x0[0x50];
    UnkMapItem_7100b2a450* field_0x50;  // 0x50
};

struct UnkMapComposition_7100b2a450 {
    u8 pad_0x0[0x5b0];
    UnkMapRegion_7100b2a450* field_0x5b0;  // 0x5b0
    u8 pad_0x5b8[0x8];
    u32 field_0x5c0;  // 0x5c0
    u8 pad_0x5c4[0x24];
    UnkMapItem_7100b2a450* field_0x5e8;  // 0x5e8
};

// The visible region marker that lies best along a direction from the current area.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkMapItem_7100b2a450* fn_7100b2a450(UnkMapComposition_7100b2a450* self, const UnkGuiPos& direction) {
    UnkMapItem_7100b2a450* current = self->field_0x5e8;
    if (!current)
        return nullptr;
    UnkGuiPos origin = fn_71011f6240(&current->field_0x78, 0, 0);
    UnkMapItem_7100b2a450* result = nullptr;
    f32 best = 3.4028235e38f;
    UnkMapRegion_7100b2a450* it = self->field_0x5b0;
    UnkMapRegion_7100b2a450* end = it + self->field_0x5c0;
    for (; it != end; ++it) {
        UnkMapItem_7100b2a450* item = it->field_0x50;
        if (!item || !item->field_0xb5)
            continue;
        UnkGuiPos pos = fn_71011f6240(&item->field_0x78, 0, 0);
        f32 dx = pos.x - origin.x;
        f32 dy = pos.y - origin.y;
        f32 along = dx * direction.x + dy * direction.y;
        f32 across = __builtin_fabsf(dx * direction.y - dy * direction.x);
        f32 score = along + across * 3.0f;
        if (along > 0.04f && score < best) {
            best = score;
            result = it->field_0x50;
        }
    }
    return result;
}
