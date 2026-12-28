// Unit 2566 (CMinimapManager::CTunableMinimapManager): the copy constructor of the keyed array of 0x118-byte records
// by u32 key: takes the other's settings, reserves its count (fn_7100eae334), copies each record and then the keys.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// As src/game/CMinimapManager/CTunableMinimapManager_Reserve118_b49.cpp defines it.
struct UnkKeyed118Array_b49;

namespace {

struct UnkPoint_leae14c {
    f32 x;
    f32 y;

    UnkPoint_leae14c(const UnkPoint_leae14c& other) : x(other.x), y(other.y) {}
};

struct UnkBounds_leae14c {
    UnkPoint_leae14c min;
    UnkPoint_leae14c max;
};

// The values a curve runs between and how long it takes.
struct UnkCurveRange_leae14c {
    f32 off_value;
    f32 on_value;
    f32 duration;
};

// A curve's settings: its range and how it is shaped.
struct UnkCurveSettings_leae14c {
    UnkCurveRange_leae14c range;
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;  // 0x10
    u32 mode;                                           // 0x78
};

// UnkTimedCurve's layout, with its string whole.
struct UnkCurve_leae14c {
    f32 start;
    f32 field_0x4;
    f32 duration;
    f32 delta;
    f32 time;
    alignas(8) CRntString modifiers;  // 0x18
    f32 end;                          // 0x48
};

// A curve that runs between an off and an on value (as fn_7100eb7358 drives it).
struct UnkModifier_leae14c {
    UnkCurve_leae14c curve;
    UnkCurveSettings_leae14c settings;  // 0x50
    f32 value;                          // 0xd0
    bool forward;                       // 0xd4
    bool on;                            // 0xd5
};
static_assert(sizeof(UnkModifier_leae14c) == 0xd8, "UnkModifier_leae14c layout");

struct UnkRecord118_leae14c {
    u32 field_0x0;
    s32 field_0x4;
    CStrId field_0x8;
    CStrId field_0x10;
    CStrId field_0x18;
    u32 field_0x20;
    UnkPoint_leae14c position;  // 0x24
    UnkBounds_leae14c bounds;   // 0x2c
    UnkModifier_leae14c field_0x40;
};
static_assert(sizeof(UnkRecord118_leae14c) == 0x118, "UnkRecord118_leae14c layout");

struct UnkRecordArray_leae14c {
    UnkRecord118_leae14c* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
};

}  // namespace

void fn_7100eae14c(void* dst, const void* src) {
    auto* self = static_cast<UnkRecordArray_leae14c*>(dst);
    auto* other = static_cast<const UnkRecordArray_leae14c*>(src);
    self->values = nullptr;
    self->keys = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->step = other->step;
    self->flags = other->flags;
    self->allocator = other->allocator;
    fn_7100eae334(reinterpret_cast<UnkKeyed118Array_b49*>(self), other->count);
    self->count = other->count;
    for (u64 i = 0; i < self->count; ++i)
        new (&self->values[i]) UnkRecord118_leae14c(other->values[i]);
    memcpy(self->keys, other->keys, static_cast<u64>(other->count) * sizeof(u32));
    self->count = other->count;
}
