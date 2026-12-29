#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../src/game_aca57c/UnkBufferString.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCurveSettings.h"
#include "game/UnkTU2566.h"
#include "types.h"

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
template <class Curve>
struct UnkOnOffCurve {
    Curve curve;
    alignas(8) UnkCurveRange range;                     // 0x50
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;  // 0x60
    u32 mode = 0;                                       // 0xc8
    u8 pad_0xcc[4];
    f32 value = 0.0f;  // 0xd0
    bool field_0xd4 = true;
    bool on = false;  // 0xd5

    // Takes `settings`; returns whether the on value, the shaping or the duration changed.
    bool Set(const UnkCurveSettings& settings) {
        bool changed = settings.range.on_value != range.on_value ||
                       CRntString_KeysDiffer(settings.modifiers.Str(), modifiers.Str()) ||
                       settings.range.duration != range.duration;
        range = settings.range;
        CRntString_Assign(modifiers.Str(), settings.modifiers.Str());
        mode = settings.mode;
        return changed;
    }

    // Whether new settings move the value: only while the curve is on.
    bool IsMovedBy(bool changed) const { return on && changed; }

    // Takes `settings`; a curve whose value they move goes back to its off value.
    void Configure(const UnkCurveSettings& settings) {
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
// One over UnkTimedCurve, and one as Add constructs it: off, its curve at rest.
using UnkTimedOnOffCurve = UnkOnOffCurve<UnkTimedCurve>;
using UnkRestingOnOffCurve = UnkOnOffCurve<UnkRestingCurve>;
static_assert(__builtin_offsetof(UnkRestingOnOffCurve, range) == 0x50, "UnkOnOffCurve layout");
static_assert(__builtin_offsetof(UnkTimedOnOffCurve, mode) == 0xc8, "UnkOnOffCurve layout");
static_assert(sizeof(UnkTimedOnOffCurve) == 0xd8, "UnkOnOffCurve layout");
static_assert(sizeof(UnkRestingOnOffCurve) == 0xd8, "UnkOnOffCurve layout");

struct UnkMinimapModifiers;

// Up to three curves, the count first.
struct UnkOnOffCurveArray {
    u32 count;
    alignas(4) u8 storage[3 * sizeof(UnkTimedOnOffCurve)];

    UnkTimedOnOffCurve* data() { return reinterpret_cast<UnkTimedOnOffCurve*>(storage); }
    UnkRestingOnOffCurve* new_data() { return reinterpret_cast<UnkRestingOnOffCurve*>(storage); }

    void Resize(u32 size) { fn_7100ea9b04(reinterpret_cast<UnkMinimapModifiers*>(this), size); }
    // The curve at `index`, growing the array to reach it.
    UnkTimedOnOffCurve& At(u32 index) {
        u32 size = index + 1;
        if (size > count)
            Resize(size);
        return data()[index];
    }
    void Add() {
        new (&new_data()[count]) UnkRestingOnOffCurve;
        ++count;
    }
};
