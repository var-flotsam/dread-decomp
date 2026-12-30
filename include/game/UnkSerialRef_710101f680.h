#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSerialSlot.h"
#include "types.h"

struct UnkSerialRef_710101f680 {
    UnkSerialSlot* ref;
    s64 serial;

    // The slot's object while the slot has the serial and that is not -1, else null.
    void* Get() const {
        return ref && (ref->serial == serial) & (serial != -1) ? ref->object : nullptr;
    }
};

struct UnkSerialRefPointer_710101f680 {
    UnkSerialRef_710101f680* pointer;

    UnkSerialRef_710101f680& operator*() const { return *pointer; }
    UnkSerialRefPointer_710101f680& operator++() {
        ++pointer;
        return *this;
    }
    bool operator!=(const UnkSerialRefPointer_710101f680& other) const { return pointer != other.pointer; }
};
