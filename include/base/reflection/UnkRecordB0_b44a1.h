#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU85.h"
#include "types.h"

// As src/game_s1/fn_71000dbc34.cpp declares it.
void fn_7100097d18(void* self, void* other);

// Another view of base::reflection::CVariable (base/reflection/ReflectedAttributes.h): 0xb0 bytes, destroyed by
// fn_71000e70c4 and move-constructed by fn_7100097d18.
struct UnkRecordB0_b44a1 {
    u64 words[0xb0 / 8];

    UnkRecordB0_b44a1(UnkRecordB0_b44a1&& other) { fn_7100097d18(this, &other); }
    ~UnkRecordB0_b44a1() { fn_71000e70c4(this); }
};
