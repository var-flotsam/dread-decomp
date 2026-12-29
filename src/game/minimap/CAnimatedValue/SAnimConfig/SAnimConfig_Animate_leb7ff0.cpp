// Unit 2567 (the minimap's items): starts one of the icon animations on an item: its alpha and its size
// modifier take the animation's settings (each added to the item the first time) and head for their on or
// off value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCurveSettings.h"
#include "game/UnkOnOffCurveArray.h"
#include "game/UnkTU2567.h"
#include "types.h"

// What an icon animation does to an item.
struct UnkAnimSettings_eb7ff0 {
    UnkCurveSettings alpha;
    UnkCurveSettings size;  // 0x80
};

// The settings of every icon animation, by its id (EIconAnimID).
struct UnkAnimTable_eb7ff0 {
    UnkAnimSettings_eb7ff0* values;
    u32* keys;
    u32 count;

    const UnkAnimSettings_eb7ff0& Get(u32 id) const {
        u64 i = 0;
        for (; i != count; ++i) {
            if (keys[i] == id)
                break;
        }
        return values[i];
    }
};

static inline const UnkAnimTable_eb7ff0& AnimTable_eb7ff0() {
    return reinterpret_cast<const UnkAnimTable_eb7ff0&>(g_unk_71729ce018);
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
        const UnkCurveSettings& settings = AnimTable_eb7ff0().Get(animation).alpha;
        item->alpha_modifiers.new_data()[index].Configure(settings);
    } else {
        UnkTimedOnOffCurve& modifier = item->alpha_modifiers.At(item->alpha_index);
        modifier.Configure(AnimTable_eb7ff0().Get(animation).alpha);
    }
    fn_7100eb7358(&item->alpha_modifiers.At(item->alpha_index), on, immediately);

    if (item->size_index == kNoModifier) {
        u32 index = item->size_modifiers.count;
        item->size_index = index;
        item->size_modifiers.Add();
        const UnkCurveSettings& settings = AnimTable_eb7ff0().Get(animation).size;
        item->size_modifiers.new_data()[index].Configure(settings);
    } else {
        UnkTimedOnOffCurve& modifier = item->size_modifiers.At(item->size_index);
        modifier.Configure(AnimTable_eb7ff0().Get(animation).size);
    }
    fn_7100eb7358(&item->size_modifiers.At(item->size_index), on, immediately);
}
