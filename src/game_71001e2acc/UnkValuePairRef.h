// Pairs of values held either in place or by reference (state 2) and their assignments, as in
// src/game_s7/fn_71000d1fec.cpp (whose header-less copy this is, for this folder's copies).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#pragma once
#include <new>

#include "base/UnkValueFlag.h"
#include "base/UnkValues2.h"
#include "base/UnkValues2Memberwise.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkValuePairRef.h"
#include "types.h"

using base::global::CStrId;

// Assigns both values whatever the other's state.
template <class X, class Y>
static inline UnkValuePairRef<X, Y>* Assign(UnkValuePairRef<X, Y>* self, UnkValuePairRef<X, Y>* other) {
    if (self != other) {
        self->GetX() = other->GetX();
        self->GetY() = other->GetY();
    }
    return self;
}

// Assigns only from an in-place (state 1) or by-reference (state 2) pair.
template <class X, class Y>
static inline UnkValuePairRef<X, Y>* AssignSet(UnkValuePairRef<X, Y>* self, UnkValuePairRef<X, Y>* other) {
    if (self != other) {
        switch (other->state) {
        case 1:
            self->GetX() = other->values.x;
            self->GetY() = other->values.y;
            break;
        case 2:
            self->GetX() = *other->refs.x;
            self->GetY() = *other->refs.y;
            break;
        }
    }
    return self;
}

