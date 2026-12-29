#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkActor.h"
#include "game/UnkCollisionRecord.h"
#include "types.h"

struct UnkCollisionComponent_ovb0107 {
    u8 unk_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 unk_0x38[0x10];
    base::global::CRntVector<UnkCollisionRecord> records;  // 0x48
    u8 unk_0x70[0x58];
    bool registered;  // 0xc8
    bool active;      // 0xc9
    bool saved;       // 0xca
    bool disabled;    // 0xcb
    u8 unk_0xcc[4];
    void* stateTrack;  // 0xd0
    u8 unk_0xd8[0x50];
    bool dirty;  // 0x128
};
static_assert(__builtin_offsetof(UnkCollisionComponent_ovb0107, dirty) == 0x128, "layout");
