#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkNailongThorn.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassNailongThornsAttack.h"
#include "types.h"

struct UnkPlayerMovementCache;

// An UnkActor (game/UnkActor.h) with its transform typed.
struct UnkActor_710060c720 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x16c];
    UnkPlayerMovementCache* field_0x200;
};

struct UnkNailongThornsAttack_710060c720 {
    u8 pad_0x0[0x8];
    UnkNailongActor_l60c720* field_0x8;
    u8 pad_0x10[0x18];
    CCharClassNailongThornsAttack* field_0x28;
    u8 pad_0x30[0x58];
    u32 field_0x88;

    UnkActor_710060c720* Actor_7100d7c990() {
        return reinterpret_cast<UnkActor_710060c720*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(field_0x8)));
    }
};
