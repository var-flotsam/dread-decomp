// Unit 2567 (the minimap's items): shows or hides an item with one of the icon animations. The item gets an
// alpha modifier for it the first time, and a size modifier when its icon is sized from the item's box; any
// other icon's size modifier goes back to the default curve, at its on value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCurveSettings.h"
#include "game/UnkOnOffCurveArray.h"
#include "game/UnkTU2567.h"
#include "types.h"

// What an icon animation does to an item.
struct UnkAnimSettings_eb7700 {
    UnkCurveSettings alpha;
    UnkCurveSettings size;  // 0x80
};

// The settings of every icon animation, by its id (EIconAnimID).
struct UnkAnimTable_eb7700 {
    UnkAnimSettings_eb7700* values;
    u32* keys;
    u32 count;

    const UnkAnimSettings_eb7700& Get(u32 id) const {
        u64 i = 0;
        for (; i != count; ++i) {
            if (keys[i] == id)
                break;
        }
        return values[i];
    }
};

static inline const UnkAnimTable_eb7700& AnimTable_eb7700() {
    return reinterpret_cast<const UnkAnimTable_eb7700&>(g_unk_71729ce018);
}

// The parts of an item's icon read here.
struct UnkMinimapIcon_eb7700 {
    u8 unk_0x0[0xb0];
    bool sized_by_box;
};

struct UnkMinimapItem_eb7700 {
    UnkMinimapIcon_eb7700* icon;
    u8 pad_0x8[0x44];
    u32 show_alpha_index;  // 0x4c
    u32 show_size_index;   // 0x50
    u8 pad_0x54[0xc];
    UnkOnOffCurveArray alpha_modifiers;  // 0x60
    UnkOnOffCurveArray size_modifiers;   // 0x2ec
};
static_assert(__builtin_offsetof(UnkMinimapItem_eb7700, size_modifiers) == 0x2ec, "UnkMinimapItem_eb7700 layout");

static const u32 kNoModifier = 0xffffffff;

static inline void ResetToDefault_eb7700(UnkOnOffCurveArray* list, u32 index) {
    u32 size = index + 1;
    if (size > list->count)
        list->Resize(size);
    UnkTimedOnOffCurve* modifiers = list->data();
    UnkCurveSettings settings = UnkCurveSettings();
    UnkTimedOnOffCurve& modifier = modifiers[index];
    modifier.Set(settings);
    if (modifier.on)
        modifier.SnapOff();
}

void fn_7100eb7700(void* object, bool shown, bool immediately, u32 animation) {
    UnkMinimapItem_eb7700* item = static_cast<UnkMinimapItem_eb7700*>(object);
    if (item->show_alpha_index == kNoModifier) {
        u32 index = item->alpha_modifiers.count;
        item->show_alpha_index = index;
        item->alpha_modifiers.Add();
        const UnkCurveSettings& settings = AnimTable_eb7700().Get(animation).alpha;
        item->alpha_modifiers.new_data()[index].Configure(settings);
    }
    fn_7100eb7358(&item->alpha_modifiers.At(item->show_alpha_index), shown, immediately);

    if (item->icon && item->icon->sized_by_box) {
        if (item->show_size_index == kNoModifier) {
            u32 index = item->size_modifiers.count;
            item->show_size_index = index;
            item->size_modifiers.Add();
            const UnkCurveSettings& settings = AnimTable_eb7700().Get(animation).size;
            item->size_modifiers.new_data()[index].Configure(settings);
        }
        fn_7100eb7358(&item->size_modifiers.At(item->show_size_index), shown, immediately);
    } else if (item->show_size_index != kNoModifier) {
        ResetToDefault_eb7700(&item->size_modifiers, item->show_size_index);
        item->size_modifiers.At(item->show_size_index).SnapOn();
    }
}
