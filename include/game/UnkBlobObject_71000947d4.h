#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkBlob_u71.h"

void fn_71000947d4(UnkBlob_u71* self);

// A block, empty at first (fn_71000947d4), whose data is freed when it goes out of scope if the block owns it.
struct UnkBlobObject_71000947d4 {
    UnkBlob_u71 field_0x0;

    UnkBlobObject_71000947d4() { fn_71000947d4(&field_0x0); }
    ~UnkBlobObject_71000947d4() {
        if (field_0x0.owns && field_0x0.data) {
            fn_7100083c30(field_0x0.data);
            field_0x0.data = nullptr;
        }
    }
};
