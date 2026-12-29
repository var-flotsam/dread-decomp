#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkTU1689.h"
#include "types.h"

struct UnkIdsArraysRecord;

// A value of CMinimapData's mapTransportSigns (0x80 bytes), its position first.
struct UnkTransportSign {
    base::math::CVector2D pos;
    u8 pad_0x8[0x78];
};

// The part of CMinimapData that holds mapTransportSigns: the values and their keys.
struct UnkTransportSignMap {
    u8 pad_0x0[0x62a8];
    UnkTransportSign* values;
    base::global::CStrId* keys;
    u32 count;
};

// A key and its value, destroyed out of line (fn_7100b47fb0).
struct UnkTransportSignPair {
    base::global::CStrId key;
    UnkTransportSign sign;
};

// An iterator over the transport signs: it refers to a key and its value (state 2) or holds a copy (state 1).
struct UnkTransportSignIter {
    union {
        UnkTransportSignPair value;
        struct {
            base::global::CStrId* key;
            UnkTransportSign* element;
        } ref;
    };
    s32 state;

    UnkTransportSignIter(base::global::CStrId* key, UnkTransportSign* element) {
        state = 2;
        ref.key = key;
        ref.element = element;
    }
    ~UnkTransportSignIter() {
        if (state == 1) {
            fn_7100b47fb0(reinterpret_cast<UnkIdsArraysRecord*>(&value));
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    base::global::CStrId& Key() { return state == 2 ? *ref.key : value.key; }
    UnkTransportSign& Element() { return state == 2 ? *ref.element : value.sign; }
    void operator++() {
        ++ref.key;
        ++ref.element;
    }
};
