#pragma once

// UnkRefPtr_7100d40ba0: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/UnkPlainVector.h"
#include "game/UnkRefObjectId.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkRefPtr_7100d40ba0 {
    UnkRefObject* ptr;

    UnkRefPtr_7100d40ba0(UnkRefPtr_7100d40ba0&& other) : ptr(nullptr) { *this = other; }
    UnkRefPtr_7100d40ba0& operator=(const UnkRefPtr_7100d40ba0& other) {
        UnkRefObject* p = other.ptr;
        if (p)
            ++p->ref_count;
        if (UnkRefObject* old = ptr) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        ptr = p;
        return *this;
    }
    ~UnkRefPtr_7100d40ba0() {
        if (UnkRefObject* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};
