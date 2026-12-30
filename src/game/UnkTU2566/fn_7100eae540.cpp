// Unit 2566 (tools/tu_map.py; hint CMinimapManager::CTunableMinimapManager): the copy assignment of the keyed
// array of 0x118-byte records and their u32 keys: the records destroyed, the capacity set to the other's
// count, the records copied one by one and the keys as a block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2566.h"
#include "game/UnkVec2.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// As src/game/CMinimapManager/CTunableMinimapManager_Reserve118_b49.cpp and
// src/game_aca57c/fn_7100eae77c.cpp define them.
struct UnkKeyed118Array_b49;
struct UnkRecord118Table;
void fn_7100eae77c(UnkRecord118Table* self);


namespace {

struct UnkBounds_leae540 {
    UnkVec2 min;
    UnkVec2 max;
};

// The values a curve runs between and how long it takes.
struct UnkCurveRange_leae540 {
    f32 off_value;
    f32 on_value;
    f32 duration;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_leae540 {
    UnkCurveRange_leae540 range;
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;  // 0x10
    u32 mode;                                           // 0x78
};

// UnkTimedCurve's layout, with its string whole.
struct UnkCurve_leae540 {
    f32 start;
    f32 field_0x4;
    f32 duration;
    f32 delta;
    f32 time;
    alignas(8) CRntString modifiers;  // 0x18
    f32 end;                          // 0x48
};

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkModifier_leae540 {
    UnkCurve_leae540 curve;
    UnkCurveSettings_leae540 settings;  // 0x50
    f32 value;                          // 0xd0
    bool forward;                       // 0xd4
    bool on;                            // 0xd5
};
static_assert(sizeof(UnkModifier_leae540) == 0xd8, "UnkModifier_leae540 layout");

struct UnkRecord118_leae540 {
    u32 field_0x0;
    s32 field_0x4;
    CStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
    u32 field_0x20;
    UnkVec2 field_0x24;
    UnkBounds_leae540 bounds;   // 0x2c
    UnkModifier_leae540 field_0x40;
};
static_assert(sizeof(UnkRecord118_leae540) == 0x118, "UnkRecord118_leae540 layout");

}  // namespace

// The records and their keys in parallel arrays, with one count and capacity.
struct UnkKeyed118_leae540 {
    UnkRecord118_leae540* records;
    u32* keys;
    u32 count;
    u32 capacity;
};

UnkKeyed118_leae540* fn_7100eae540(UnkKeyed118_leae540* self, const UnkKeyed118_leae540* other) {
    if (self == other)
        return self;
    if (self->records) {
        for (u64 i = 0; i < self->count; ++i)
            fn_7100ea7034(reinterpret_cast<UnkRecord118*>(&self->records[i]));
    }
    self->count = 0;
    if (other->count != self->capacity) {
        fn_7100eae77c(reinterpret_cast<UnkRecord118Table*>(self));
        fn_7100eae334(reinterpret_cast<UnkKeyed118Array_b49*>(self), other->count);
    }
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i) {
        UnkRecord118_leae540* record = &self->records[i];
        new (record) UnkRecord118_leae540(other->records[i]);
    }
    memcpy(self->keys, other->keys, (u64)other->count * sizeof(u32));
    self->count = other->count;
    return self;
}
