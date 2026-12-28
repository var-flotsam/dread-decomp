// Unit 2566 (CMinimapManager::CTunableMinimapManager): the default constructor of the 0x118-byte record: no kind,
// three empty string ids, empty bounds, and a curve modifier at rest that then takes the unit's settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "../../game_s7/UnkStaticInitS7.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBounds.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2567.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using unk_static_init::UnkBufferParam;

// The values a curve runs between and how long it takes.
struct UnkCurveRange_le8ba88 {
    f32 off_value = 1.0f;
    f32 on_value = 1.0f;
    f32 duration = 1.0f;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_le8ba88 {
    UnkCurveRange_le8ba88 range;
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;  // 0x10
    u32 mode = 0;                                       // 0x78

    bool operator!=(const UnkCurveSettings_le8ba88& other) const {
        return range.on_value != other.range.on_value ||
               CRntString_KeysDiffer(modifiers.Str(), other.modifiers.Str()) ||
               range.duration != other.range.duration;
    }
    UnkCurveSettings_le8ba88& operator=(const UnkCurveSettings_le8ba88& other) {
        range = other.range;
        CRntString_Assign(modifiers.Str(), other.modifiers.Str());
        mode = other.mode;
        return *this;
    }
};
static_assert(sizeof(UnkCurveSettings_le8ba88) == 0x80, "UnkCurveSettings_le8ba88 layout");

// Built by the unit's static initialiser under its own view of the settings.
extern UnkBufferParam g_unk_71727cc610;

// A curve's string of modifier letters, built from the empty text.
struct UnkCurveText_le8ba88 {
    u8 unk_0x0[0x30];

    UnkCurveText_le8ba88() {
        CRntString_ConstructFromCString(reinterpret_cast<base::UnkNamedEntry*>(this), g_empty_text);
    }
};

// A curve at rest (UnkTimedCurve's layout, with its string whole).
struct UnkRestingCurve_le8ba88 {
    f32 start = 0.0f;
    f32 field_0x4 = 0.0f;
    f32 duration = 0.0f;
    f32 delta = 0.0f;
    f32 time = 0.0f;
    u32 field_0x14;
    UnkCurveText_le8ba88 modifiers;
    f32 end = 0.0f;
};

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkModifier_le8ba88 {
    UnkRestingCurve_le8ba88 curve;
    alignas(8) UnkCurveSettings_le8ba88 settings;  // 0x50
    f32 value = 0.0f;                              // 0xd0
    bool forward = true;                           // 0xd4
    u8 on = 0;                                     // 0xd5

    // Takes `value`; a modifier that is on and whose settings change goes back to its off value.
    void Configure(const UnkCurveSettings_le8ba88& value) {
        const bool changed = value != settings;
        settings = value;
        if (changed & (on != 0))
            fn_7100eb7358(this, false, true);
    }
};
static_assert(sizeof(UnkModifier_le8ba88) == 0xd8, "UnkModifier_le8ba88 layout");

struct UnkRecord118_le8ba88 {
    u32 field_0x0;
    s32 field_0x4 = -1;
    CStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
    f32 field_0x20 = 0.0f;
    f32 field_0x24 = 0.0f;
    f32 field_0x28 = 0.0f;
    UnkBounds field_0x2c;
    UnkModifier_le8ba88 field_0x40;

    UnkRecord118_le8ba88();  // fn_7100e8ba88
};
static_assert(__builtin_offsetof(UnkRecord118_le8ba88, field_0x40) == 0x40, "UnkRecord118_le8ba88 layout");
static_assert(sizeof(UnkRecord118_le8ba88) == 0x118, "UnkRecord118_le8ba88 layout");

UnkRecord118_le8ba88::UnkRecord118_le8ba88() {
    field_0x40.Configure(reinterpret_cast<const UnkCurveSettings_le8ba88&>(g_unk_71727cc610));
}
