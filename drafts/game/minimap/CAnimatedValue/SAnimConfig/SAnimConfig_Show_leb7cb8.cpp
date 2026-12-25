// Unit 2567 (the minimap's animated values): creates an item's modifier on first use, with the settings
// of kind 1, and refreshes it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../../../src/game_aca57c/UnkBufferString.h"
#include "base/UnkArray_71729ce018.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2567.h"
#include "types.h"

using UnkString20 = UnkBufferString<0x20, g_unk_7101a1b5a0>;

// The curve of a modifier (the layout of UnkTimedCurve), as it is built.
struct UnkCurve_eb7cb8 {
    f32 start = 0.0f;
    f32 field_0x4 = 0.0f;
    f32 duration = 0.0f;
    f32 delta = 0.0f;
    f32 time = 0.0f;
    base::global::CRntString modifiers{g_empty_text};  // 0x18
    f32 end = 0.0f;                                     // 0x48
};
static_assert(sizeof(UnkCurve_eb7cb8) == sizeof(UnkTimedCurve), "UnkCurve_eb7cb8 layout");

// The values a curve runs between and how long it takes.
struct UnkCurveRange_eb7cb8 {
    f32 off_value = 1.0f;
    f32 on_value = 1.0f;
    f32 duration = 1.0f;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_eb7cb8 {
    UnkCurveRange_eb7cb8 range;
    UnkString20 modifiers;
    u32 mode;
};
static_assert(sizeof(UnkCurveSettings_eb7cb8) == 0x80, "UnkCurveSettings_eb7cb8 layout");

// One entry of the table of settings by kind.
struct UnkSettingsEntry_eb7cb8 {
    UnkCurveSettings_eb7cb8 settings;
    u8 pad_0x80[0x80];
};
static_assert(sizeof(UnkSettingsEntry_eb7cb8) == 0x100, "UnkSettingsEntry_eb7cb8 layout");

struct UnkSettingsTable_eb7cb8 {
    UnkSettingsEntry_eb7cb8* values;
    u32* keys;
    u32 count;

    u64 IndexOf(u32 key) const {
        u32 size = count;
        for (u64 i = 0; i < size; ++i) {
            if (keys[i] == key)
                return i;
        }
        return size;
    }
    const UnkSettingsEntry_eb7cb8& Find(u32 key) const { return values[IndexOf(key)]; }
};

// One modifier: a curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkModifier_eb7cb8 {
    UnkCurve_eb7cb8 curve;
    UnkCurveRange_eb7cb8 range;  // 0x50
    UnkString20 modifiers;       // 0x60
    u32 mode = 0;                // 0xc8
    u8 pad_0xcc[4];
    f32 value = 0.0f;     // 0xd0
    bool forward = true;  // 0xd4
    bool on = false;      // 0xd5

    // Takes `settings`; returns whether the on value, the shaping or the duration changed.
    bool Set(const UnkCurveSettings_eb7cb8& settings) {
        bool changed = settings.range.on_value != range.on_value ||
                       CRntString_KeysDiffer(settings.modifiers.Str(), modifiers.Str()) ||
                       settings.range.duration != range.duration;
        range = settings.range;
        CRntString_Assign(modifiers.Str(), settings.modifiers.Str());
        mode = settings.mode;
        return changed;
    }

    // Jumps straight to the off value.
    void SnapOff() {
        f32 target = range.off_value;
        fn_7100075f78(target, target, 0.0f, reinterpret_cast<UnkTimedCurve*>(&curve), &g_empty_rnt_string);
        value = target;
        on = false;
    }
};
static_assert(__builtin_offsetof(UnkModifier_eb7cb8, mode) == 0xc8, "UnkModifier_eb7cb8 layout");
static_assert(sizeof(UnkModifier_eb7cb8) == 0xd8, "UnkModifier_eb7cb8 layout");

struct UnkMinimapModifiers;
void fn_7100ea9b04(UnkMinimapModifiers* self, u32 size);

// Up to three modifiers, the count first.
struct UnkModifiers_eb7cb8 {
    u32 count;
    alignas(4) u8 storage[3 * sizeof(UnkModifier_eb7cb8)];

    UnkModifier_eb7cb8* data() { return reinterpret_cast<UnkModifier_eb7cb8*>(storage); }

    void Resize(u32 size) { fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(this), size); }
    // The modifier at `index`, growing the list to reach it.
    UnkModifier_eb7cb8& At(u32 index) {
        u32 size = index + 1;
        if (size > count)
            Resize(size);
        return data()[index];
    }
};

struct UnkMinimapItem_eb7cb8 {
    u8 pad_0x0[0x54];
    u32 modifier_index;  // 0x54
    u8 pad_0x58[8];
    UnkModifiers_eb7cb8 modifiers;  // 0x60
};
static_assert(__builtin_offsetof(UnkMinimapItem_eb7cb8, modifiers) == 0x60, "UnkMinimapItem_eb7cb8 layout");

static const u32 kNoModifier = 0xffffffff;

void fn_7100eb7cb8(UnkMinimapItem_eb7cb8* item, bool a, bool b) {
    if (item->modifier_index == kNoModifier) {
        u32 index = item->modifiers.count;
        item->modifier_index = index;
        UnkModifier_eb7cb8& modifier = *new (&item->modifiers.data()[index]) UnkModifier_eb7cb8;
        ++item->modifiers.count;
        const UnkSettingsTable_eb7cb8& table =
            reinterpret_cast<const UnkSettingsTable_eb7cb8&>(g_unk_71729ce018);
        if (modifier.Set(table.Find(1).settings) && modifier.on)
            modifier.SnapOff();
    }
    fn_7100eb7358(&item->modifiers.At(item->modifier_index), a, b);
}
