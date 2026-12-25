// Unit 2567 (the minimap's items): starts one of the icon animations on an item: its alpha and its size
// modifier take the animation's settings (each added to the item the first time) and head for their on or
// off value.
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
struct UnkCurveRange_eb7ff0 {
    f32 off_value = 1.0f;
    f32 on_value = 1.0f;
    f32 duration = 1.0f;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_eb7ff0 {
    UnkCurveRange_eb7ff0 range;
    UnkString20 modifiers;
    u32 mode = 0;
};
static_assert(sizeof(UnkCurveSettings_eb7ff0) == 0x80, "UnkCurveSettings_eb7ff0 layout");

// What an icon animation does to an item.
struct UnkAnimSettings_eb7ff0 {
    UnkCurveSettings_eb7ff0 alpha;
    UnkCurveSettings_eb7ff0 size;  // 0x80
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

// A curve's string of modifier letters, built from the empty text.
struct UnkCurveText_eb7ff0 {
    u8 unk_0x0[0x30];

    UnkCurveText_eb7ff0() {
        CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(this), g_empty_text);
    }
};

// A curve at rest (UnkTimedCurve's layout, with its string whole).
struct UnkRestingCurve_eb7ff0 {
    f32 start = 0.0f;
    f32 field_0x4 = 0.0f;
    f32 duration = 0.0f;
    f32 delta = 0.0f;
    f32 time = 0.0f;
    u32 field_0x14;
    UnkCurveText_eb7ff0 modifiers;
    f32 end = 0.0f;
};

// One modifier: a curve that runs between an off and an on value (as fn_7100eb7358 drives it).
template <class Curve>
struct UnkModifier_eb7ff0 {
    Curve curve;
    alignas(8) UnkCurveRange_eb7ff0 range;  // 0x50
    UnkString20 modifiers;  // 0x60
    u32 mode = 0;           // 0xc8
    u8 pad_0xcc[4];
    f32 value = 0.0f;     // 0xd0
    bool forward = true;  // 0xd4
    bool on = false;      // 0xd5

    // Takes `settings`; returns whether the on value, the shaping or the duration changed.
    bool Set(const UnkCurveSettings_eb7ff0& settings) {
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
    void Configure(const UnkCurveSettings_eb7ff0& settings) {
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
};
// A modifier in use, and one as it is added to an item: off, its curve at rest.
using UnkUsedModifier_eb7ff0 = UnkModifier_eb7ff0<UnkTimedCurve>;
using UnkNewModifier_eb7ff0 = UnkModifier_eb7ff0<UnkRestingCurve_eb7ff0>;
static_assert(__builtin_offsetof(UnkNewModifier_eb7ff0, range) == 0x50, "UnkModifier_eb7ff0 layout");
static_assert(__builtin_offsetof(UnkUsedModifier_eb7ff0, mode) == 0xc8, "UnkModifier_eb7ff0 layout");
static_assert(sizeof(UnkUsedModifier_eb7ff0) == 0xd8, "UnkModifier_eb7ff0 layout");
static_assert(sizeof(UnkNewModifier_eb7ff0) == 0xd8, "UnkModifier_eb7ff0 layout");

struct UnkMinimapModifiers;

// Up to three modifiers, the count first.
struct UnkModifiers_eb7ff0 {
    u32 count;
    alignas(4) u8 storage[3 * sizeof(UnkUsedModifier_eb7ff0)];

    UnkUsedModifier_eb7ff0* data() { return reinterpret_cast<UnkUsedModifier_eb7ff0*>(storage); }
    UnkNewModifier_eb7ff0* new_data() { return reinterpret_cast<UnkNewModifier_eb7ff0*>(storage); }

    void Resize(u32 size) { fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(this), size); }
    // The modifier at `index`, growing the list to reach it.
    UnkUsedModifier_eb7ff0& At(u32 index) {
        u32 size = index + 1;
        if (size > count)
            Resize(size);
        return data()[index];
    }
    void Add() {
        new (&new_data()[count]) UnkNewModifier_eb7ff0;
        ++count;
    }
};

struct UnkMinimapItem_eb7ff0 {
    u8 pad_0x0[0x58];
    u32 alpha_index;  // 0x58
    u32 size_index;   // 0x5c
    UnkModifiers_eb7ff0 alpha_modifiers;  // 0x60
    UnkModifiers_eb7ff0 size_modifiers;   // 0x2ec
};
static_assert(__builtin_offsetof(UnkMinimapItem_eb7ff0, size_modifiers) == 0x2ec, "UnkMinimapItem_eb7ff0 layout");

static const u32 kNoModifier = 0xffffffff;

void fn_7100eb7ff0(void* object, u32 animation, bool on, bool immediately) {
    UnkMinimapItem_eb7ff0* item = static_cast<UnkMinimapItem_eb7ff0*>(object);
    if (item->alpha_index == kNoModifier) {
        u32 index = item->alpha_modifiers.count;
        item->alpha_index = index;
        item->alpha_modifiers.Add();
        const UnkCurveSettings_eb7ff0& settings = AnimTable_eb7ff0().Get(animation).alpha;
        item->alpha_modifiers.new_data()[index].Configure(settings);
    } else {
        UnkUsedModifier_eb7ff0& modifier = item->alpha_modifiers.At(item->alpha_index);
        modifier.Configure(AnimTable_eb7ff0().Get(animation).alpha);
    }
    fn_7100eb7358(&item->alpha_modifiers.At(item->alpha_index), on, immediately);

    if (item->size_index == kNoModifier) {
        u32 index = item->size_modifiers.count;
        item->size_index = index;
        item->size_modifiers.Add();
        const UnkCurveSettings_eb7ff0& settings = AnimTable_eb7ff0().Get(animation).size;
        item->size_modifiers.new_data()[index].Configure(settings);
    } else {
        UnkUsedModifier_eb7ff0& modifier = item->size_modifiers.At(item->size_index);
        modifier.Configure(AnimTable_eb7ff0().Get(animation).size);
    }
    fn_7100eb7358(&item->size_modifiers.At(item->size_index), on, immediately);
}
