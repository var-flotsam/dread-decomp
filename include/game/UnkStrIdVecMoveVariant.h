#pragma once

// UnkStrIdVecMoveVariant: one definition for the 2 sources that each wrote it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMovedVec.h"
#include "types.h"

struct UnkStrIdVecMoveVariant {
    struct Named {
        base::UnkStrIdMember id;
        UnkMovedVec vec;
    };
    union {
        Named named;
        struct {
            base::UnkStrIdMember* id;
            base::global::CRntVector<u8>* vec;
        } refs;
    };
    u32 state;

    __attribute__((always_inline)) UnkStrIdVecMoveVariant(UnkStrIdVecMoveVariant&& other) {
        state = 0;
        switch (other.state) {
        case 1:
            state = 1;
            new (&named) Named(static_cast<Named&&>(other.named));
            break;
        case 2: {
            state = 1;
            base::UnkStrIdMember* id = other.refs.id;
            base::global::CRntVector<u8>* vec = other.refs.vec;
            new (&named.id) base::UnkStrIdMember(static_cast<base::UnkStrIdMember&&>(*id));
            new (&named.vec) UnkMovedVec(static_cast<base::global::CRntVector<u8>&&>(*vec));
            break;
        }
        }
    }
};
