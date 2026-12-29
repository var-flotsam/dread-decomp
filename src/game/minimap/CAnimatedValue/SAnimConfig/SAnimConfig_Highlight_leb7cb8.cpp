// Unit 2567 (the minimap's items): highlights an item or stops it, with the alpha of icon animation 1. The
// item gets a modifier for it the first time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCurveSettings.h"
#include "game/UnkOnOffCurveArray.h"
#include "game/UnkTU2567.h"
#include "types.h"

// What an icon animation does to an item.
struct UnkAnimSettings_eb7cb8 {
    UnkCurveSettings alpha;
    UnkCurveSettings size;  // 0x80
};

// The settings of every icon animation, by its id (EIconAnimID).
struct UnkAnimTable_eb7cb8 {
    UnkAnimSettings_eb7cb8* values;
    u32* keys;
    u32 count;

    const UnkAnimSettings_eb7cb8& Get(u32 id) const {
        u64 i = 0;
        for (; i != count; ++i) {
            if (keys[i] == id)
                break;
        }
        return values[i];
    }
};

static inline const UnkAnimTable_eb7cb8& AnimTable_eb7cb8() {
    return reinterpret_cast<const UnkAnimTable_eb7cb8&>(g_unk_71729ce018);
}

struct UnkMinimapItem_eb7cb8 {
    u8 pad_0x0[0x54];
    u32 modifier_index;  // 0x54
    u8 pad_0x58[8];
    UnkOnOffCurveArray alpha_modifiers;  // 0x60
};
static_assert(__builtin_offsetof(UnkMinimapItem_eb7cb8, alpha_modifiers) == 0x60, "UnkMinimapItem_eb7cb8 layout");

static const u32 kNoModifier = 0xffffffff;

void fn_7100eb7cb8(UnkMinimapItem_eb7cb8* item, bool a, bool b) {
    if (item->modifier_index == kNoModifier) {
        u32 index = item->alpha_modifiers.count;
        item->modifier_index = index;
        item->alpha_modifiers.Add();
        const UnkCurveSettings& settings = AnimTable_eb7cb8().Get(1).alpha;
        item->alpha_modifiers.new_data()[index].Configure(settings);
    }
    fn_7100eb7358(&item->alpha_modifiers.At(item->modifier_index), a, b);
}
