#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkUnionRefObject.h"

struct UnkUnionRefPtr {
    UnkUnionRefObject* ptr;

    ~UnkUnionRefPtr() {
        if (UnkUnionRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
