#pragma once

// UnkNamedObjectPtr_b190: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkNamedObject_b190.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkNamedObjectPtr_b190 {
    union {
        UnkNamedObject_b190* ptr;
    };
    explicit UnkNamedObjectPtr_b190(UnkNamedObject_b190* p) : ptr(p) {}
    UnkNamedObjectPtr_b190(UnkNamedObjectPtr_b190&& o) {
        UnkNamedObject_b190* moved = o.ptr;
        o.ptr = nullptr;
        ptr = moved;
    }
    ~UnkNamedObjectPtr_b190() {
        UnkNamedObject_b190* p = ptr;
        ptr = nullptr;
        if (p)
            p->vf_0x8();
    }
};
