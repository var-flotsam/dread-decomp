#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A string id and an array, or (state 2) pointers to them, over the engine's vector, for move-assignment
// (fn_7100ca9dc8 and fn_71009c32f0). UnkStrIdVecMoveVariant (game/UnkStrIdVecMoveVariant.h) and
// base::UnkStrIdVecVariant (base/UnkCloneRecords.h) have the same layout.
struct UnkIdVecVariant_7100ca9dc8 {
    union {
        struct {
            base::UnkStrIdMember id;
            base::global::CRntVector<void*> vec;
        } named;
        struct {
            base::UnkStrIdMember* id;
            base::global::CRntVector<void*>* vec;
        } refs;
    };
    s32 state;  // 0x30

    UnkIdVecVariant_7100ca9dc8() {}
    ~UnkIdVecVariant_7100ca9dc8() {}

    base::UnkStrIdMember& Id() { return state == 2 ? *refs.id : named.id; }
    base::global::CRntVector<void*>& Vec() { return state == 2 ? *refs.vec : named.vec; }
};
