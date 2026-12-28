// Unit 2567 (the minimap's items): shows or hides an item with one of the icon animations. The item gets an
// alpha modifier for it the first time, and a size modifier when its icon is sized from the item's box; any
// other icon's size modifier goes back to the default curve, at its on value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../../game_aca57c/UnkBufferString.h"
#include "base/UnkNamedRegistry.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;


// The values a curve runs between and how long it takes.
struct UnkCurveRange_eb7700 {
    f32 off_value = 1.0f;
    f32 on_value = 1.0f;
    f32 duration = 1.0f;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_eb7700 {
    UnkCurveRange_eb7700 range;
    UnkString20 modifiers;
    u32 mode = 0;
};
static_assert(sizeof(UnkCurveSettings_eb7700) == 0x80, "UnkCurveSettings_eb7700 layout");

// What an icon animation does to an item.
struct UnkAnimSettings_eb7700 {
    UnkCurveSettings_eb7700 alpha;
    UnkCurveSettings_eb7700 size;  // 0x80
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

// A curve's string of modifier letters, built from the empty text.
struct UnkCurveText_eb7700 {
    u8 unk_0x0[0x30];

    UnkCurveText_eb7700() {
        CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(this), g_empty_text);
    }
};

// A curve at rest (UnkTimedCurve's layout, with its string whole).
struct UnkRestingCurve_eb7700 {
    f32 start = 0.0f;
    f32 field_0x4 = 0.0f;
    f32 duration = 0.0f;
    f32 delta = 0.0f;
    f32 time = 0.0f;
    u32 field_0x14;
    UnkCurveText_eb7700 modifiers;
    f32 end = 0.0f;
};

// One modifier: a curve that runs between an off and an on value (as fn_7100eb7358 drives it).
template <class Curve>
struct UnkModifier_eb7700 {
    Curve curve;
    alignas(8) UnkCurveRange_eb7700 range;  // 0x50
    UnkString20 modifiers;  // 0x60
    u32 mode = 0;           // 0xc8
    u8 pad_0xcc[4];
    f32 value = 0.0f;     // 0xd0
    bool forward = true;  // 0xd4
    bool on = false;      // 0xd5

    // Takes `settings`; returns whether the on value, the shaping or the duration changed.
    bool Set(const UnkCurveSettings_eb7700& settings) {
        bool changed = settings.range.on_value != range.on_value ||
                       CRntString_KeysDiffer(settings.modifiers.Str(), modifiers.Str()) ||
                       settings.range.duration != range.duration;
        range = settings.range;
        CRntString_Assign(modifiers.Str(), settings.modifiers.Str());
        mode = settings.mode;
        return changed;
    }

    // Whether new settings move the value: only while the modifier is on.
    bool IsMovedBy(bool changed) const { return on && changed; }

    // Takes `settings`; a modifier whose value they move goes back to its off value.
    void Configure(const UnkCurveSettings_eb7700& settings) {
        if (IsMovedBy(Set(settings)))
            SnapOff();
    }

    // Jumps straight to the off value.
    void SnapOff() {
        f32 target = range.off_value;
        fn_7100075f78(target, target, 0.0f, reinterpret_cast<UnkTimedCurve*>(&curve), &g_empty_rnt_string);
        value = target;
        on = false;
    }
    // Jumps straight to the on value.
    void SnapOn() {
        f32 target = range.on_value;
        fn_7100075f78(target, target, 0.0f, reinterpret_cast<UnkTimedCurve*>(&curve), &g_empty_rnt_string);
        value = target;
        on = true;
    }
};
// A modifier in use, and one as it is added to an item: off, its curve at rest.
using UnkUsedModifier_eb7700 = UnkModifier_eb7700<UnkTimedCurve>;
using UnkNewModifier_eb7700 = UnkModifier_eb7700<UnkRestingCurve_eb7700>;
static_assert(__builtin_offsetof(UnkNewModifier_eb7700, range) == 0x50, "UnkModifier_eb7700 layout");
static_assert(__builtin_offsetof(UnkUsedModifier_eb7700, mode) == 0xc8, "UnkModifier_eb7700 layout");
static_assert(sizeof(UnkUsedModifier_eb7700) == 0xd8, "UnkModifier_eb7700 layout");
static_assert(sizeof(UnkNewModifier_eb7700) == 0xd8, "UnkModifier_eb7700 layout");

struct UnkMinimapModifiers;

// Up to three modifiers, the count first.
struct UnkModifiers_eb7700 {
    u32 count;
    alignas(4) u8 storage[3 * sizeof(UnkUsedModifier_eb7700)];

    UnkUsedModifier_eb7700* data() { return reinterpret_cast<UnkUsedModifier_eb7700*>(storage); }
    UnkNewModifier_eb7700* new_data() { return reinterpret_cast<UnkNewModifier_eb7700*>(storage); }

    void Resize(u32 size) { fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(this), size); }
    // The modifier at `index`, growing the list to reach it.
    UnkUsedModifier_eb7700& At(u32 index) {
        u32 size = index + 1;
        if (size > count)
            Resize(size);
        return data()[index];
    }
    void Add() {
        new (&new_data()[count]) UnkNewModifier_eb7700;
        ++count;
    }
};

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
    UnkModifiers_eb7700 alpha_modifiers;  // 0x60
    UnkModifiers_eb7700 size_modifiers;   // 0x2ec
};
static_assert(__builtin_offsetof(UnkMinimapItem_eb7700, size_modifiers) == 0x2ec, "UnkMinimapItem_eb7700 layout");

static const u32 kNoModifier = 0xffffffff;

static inline void ResetToDefault_eb7700(UnkModifiers_eb7700* list, u32 index) {
    u32 size = index + 1;
    if (size > list->count)
        list->Resize(size);
    UnkUsedModifier_eb7700* modifiers = list->data();
    UnkCurveSettings_eb7700 settings = UnkCurveSettings_eb7700();
    UnkUsedModifier_eb7700& modifier = modifiers[index];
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
        const UnkCurveSettings_eb7700& settings = AnimTable_eb7700().Get(animation).alpha;
        item->alpha_modifiers.new_data()[index].Configure(settings);
    }
    fn_7100eb7358(&item->alpha_modifiers.At(item->show_alpha_index), shown, immediately);

    if (item->icon && item->icon->sized_by_box) {
        if (item->show_size_index == kNoModifier) {
            u32 index = item->size_modifiers.count;
            item->show_size_index = index;
            item->size_modifiers.Add();
            const UnkCurveSettings_eb7700& settings = AnimTable_eb7700().Get(animation).size;
            item->size_modifiers.new_data()[index].Configure(settings);
        }
        fn_7100eb7358(&item->size_modifiers.At(item->show_size_index), shown, immediately);
    } else if (item->show_size_index != kNoModifier) {
        ResetToDefault_eb7700(&item->size_modifiers, item->show_size_index);
        item->size_modifiers.At(item->show_size_index).SnapOn();
    }
}
