// Unit 2567 (the minimap's items): starts one of the icon animations on an item: its alpha and its size
// modifier take the animation's settings (each added to the item the first time) and head for their on or
// off value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "game/UnkCurveSettings.h"
#include "game/UnkOnOffCurveArray.h"
#include "game/UnkTU2567.h"
#include "game/minimap/UnkCurveSettingsPair_71729ce018.h"
#include "types.h"

// The settings of every icon animation, by its id (EIconAnimID): what it does to an item's alpha (+0x0) and
// size (+0x80).
static inline const base::global::CRntSmallDictionary<u32, UnkCurveSettingsPair_71729ce018>& AnimTable_eb7ff0() {
    return reinterpret_cast<const base::global::CRntSmallDictionary<u32, UnkCurveSettingsPair_71729ce018>&>(
        g_unk_71729ce018);
}

struct UnkMinimapItem_eb7ff0 {
    u8 pad_0x0[0x58];
    u32 alpha_index;  // 0x58
    u32 size_index;   // 0x5c
    UnkOnOffCurveArray alpha_modifiers;  // 0x60
    UnkOnOffCurveArray size_modifiers;   // 0x2ec
};
static_assert(__builtin_offsetof(UnkMinimapItem_eb7ff0, size_modifiers) == 0x2ec, "UnkMinimapItem_eb7ff0 layout");

static const u32 kNoModifier = 0xffffffff;

void fn_7100eb7ff0(void* object, u32 animation, bool on, bool immediately) {
    UnkMinimapItem_eb7ff0* item = static_cast<UnkMinimapItem_eb7ff0*>(object);
    if (item->alpha_index == kNoModifier) {
        u32 index = item->alpha_modifiers.count;
        item->alpha_index = index;
        item->alpha_modifiers.Add();
        const UnkCurveSettings& settings = AnimTable_eb7ff0().Find(animation)->field_0x0;
        item->alpha_modifiers.new_data()[index].Configure(settings);
    } else {
        UnkTimedOnOffCurve& modifier = item->alpha_modifiers.At(item->alpha_index);
        modifier.Configure(AnimTable_eb7ff0().Find(animation)->field_0x0);
    }
    fn_7100eb7358(&item->alpha_modifiers.At(item->alpha_index), on, immediately);

    if (item->size_index == kNoModifier) {
        u32 index = item->size_modifiers.count;
        item->size_index = index;
        item->size_modifiers.Add();
        const UnkCurveSettings& settings = AnimTable_eb7ff0().Find(animation)->field_0x80;
        item->size_modifiers.new_data()[index].Configure(settings);
    } else {
        UnkTimedOnOffCurve& modifier = item->size_modifiers.At(item->size_index);
        modifier.Configure(AnimTable_eb7ff0().Find(animation)->field_0x80);
    }
    fn_7100eb7358(&item->size_modifiers.At(item->size_index), on, immediately);
}
