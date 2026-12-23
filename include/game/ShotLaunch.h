#pragma once

// What a launch configuration works out for a shot (the names are inferred: no RTTI, reflected type or string names
// the type), 0x98 bytes: CShotComponent keeps the last one launched at +0x58. fn_71009f9d8c builds an empty one,
// fn_71009f9dc0 empties it, fn_71009fa098 (CShotLaunchConfig's set-up) fills it in and fn_71009f9ea8 tells which of two
// is the better shot, by how close each comes to its target.
#include "base/math/CVector.h"
#include "types.h"

struct WeakHandle;

struct ShotLaunch {
    base::math::CVector3D origin;     // 0x0
    base::math::CVector3D target;     // 0xc
    base::math::CVector3D direction;  // 0x18
    u8 pad_0x24[0xc];                 // zeroed; no reader read yet
    bool field_0x30;                  // two flags the set-up is given
    bool field_0x31;
    f32 field_0x34;                   // a number the set-up is given; -1 for none
    u32 field_0x38;
    void* owner;                      // 0x40: whoever launches the shot, untyped here
    bool primary;                     // 0x48: a launch with it set comes before one without
    WeakHandle* aimed_at;             // 0x50
    WeakHandle* field_0x58;
    s32 index;                        // 0x60: -1 for none
    base::math::CVector3D aim_point;  // 0x64: what the target's distance is measured to
    base::math::CVector3D field_0x70;
    base::math::CVector3D field_0x7c;
    u32 field_0x88[4];
};
static_assert(sizeof(ShotLaunch) == 0x98, "ShotLaunch layout");

// A function asked which of two launches to keep, with the context it was given: true for the first.
struct ShotLaunchChooser {
    void* context;
    bool (*fn)(void* context, const ShotLaunch* first, const ShotLaunch* second, void* entity);
};
static_assert(sizeof(ShotLaunchChooser) == 0x10, "ShotLaunchChooser layout");
