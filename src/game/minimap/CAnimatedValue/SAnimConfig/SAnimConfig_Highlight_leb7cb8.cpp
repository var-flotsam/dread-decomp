// Unit 2567 (the minimap's items): highlights an item or stops it, with the alpha of icon animation 1. The
// item gets a modifier for it the first time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkCurveSettings.h"
#include "game/UnkOnOffCurveArray.h"
#include "game/UnkTU2567.h"
#include "game/minimap/UnkCurveSettingsPair_71729ce018.h"
#include "types.h"

// The settings of every icon animation, by its id (EIconAnimID): what it does to an item's alpha (+0x0) and
// size (+0x80).
static inline const base::global::CRntSmallDictionary<u32, UnkCurveSettingsPair_71729ce018>& AnimTable_eb7cb8() {
    return reinterpret_cast<const base::global::CRntSmallDictionary<u32, UnkCurveSettingsPair_71729ce018>&>(
        g_unk_71729ce018);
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
        const UnkCurveSettings& settings = AnimTable_eb7cb8().Find(1)->field_0x0;
        item->alpha_modifiers.new_data()[index].Configure(settings);
    }
    fn_7100eb7358(&item->alpha_modifiers.At(item->modifier_index), a, b);
}
