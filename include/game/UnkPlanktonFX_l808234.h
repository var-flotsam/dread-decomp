#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkPlanktonEmitter_l808234.h"
#include "types.h"

// The object the component is attached to: only its angles are known (fn_710080b460).
struct UnkPlanktonHost_l80b460 {
    u8 pad_0x0[0x68];
    base::math::Vector3 angles;
};

struct UnkPlanktonFX_l808234 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkPlanktonHost_l80b460* host;  // 0x10
    u8 pad_0x18[0x18];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x10];
    base::global::CFilePathStrId path_0x48;
    base::FixedVector<UnkPlanktonEmitter_l808234, 10> emitters;  // 0x50
    f32 fadeInTime;    // 0x1274
    f32 fadeOutTime;   // 0x1278
    f32 fadeInTimer;   // 0x127c
    f32 fadeOutTimer;  // 0x1280
    f32 stripAlpha;    // 0x1284
    bool field_0x1288;
    bool stripActive;  // 0x1289
    bool field_0x128a;
    f32 stripTime;   // 0x128c
    f32 stripTimer;  // 0x1290
    f32 intensity;   // 0x1294
    base::global::CRntVector<u64> list_0x1298;  // the strip's shapes
    UnkModel* model;  // 0x12c0
    u32 toggle;       // 0x12c8: which of the model's two layers the strip goes to
};
static_assert(__builtin_offsetof(UnkPlanktonFX_l808234, fadeInTime) == 0x1274, "UnkPlanktonFX_l808234 layout");
static_assert(__builtin_offsetof(UnkPlanktonFX_l808234, model) == 0x12c0, "UnkPlanktonFX_l808234 layout");
