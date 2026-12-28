#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/UnkKeyedStrIds.h"
#include "game/UnkWordPair.h"

template <u32 Second, u32 State>
struct UnkStrIdPairVariant {
    using UnkStrIdMember = base::UnkStrIdMember;

    UnkStrIdMember& First() { return *reinterpret_cast<UnkStrIdMember*>(this); }
    UnkStrIdMember& SecondId() { return *reinterpret_cast<UnkStrIdMember*>(reinterpret_cast<char*>(this) + Second); }
    u32& StateRef() { return *reinterpret_cast<u32*>(reinterpret_cast<char*>(this) + State); }
    UnkWordPair& Pair() { return *reinterpret_cast<UnkWordPair*>(this); }

    __attribute__((always_inline)) void Reset() {
        switch (StateRef()) {
        case 1:
            SecondId().~UnkStrIdMember();
            First().~UnkStrIdMember();
            StateRef() = 0;
            break;
        case 2:
            StateRef() = 0;
            break;
        }
    }

    __attribute__((always_inline)) UnkStrIdPairVariant& Assign(UnkStrIdPairVariant& other) {
        if (this != &other) {
            Reset();
            StateRef() = other.StateRef();
            Pair() = other.Pair();
        }
        return *this;
    }

    __attribute__((always_inline)) UnkStrIdPairVariant& Assign(const UnkWordPair& pair) {
        if (reinterpret_cast<const void*>(this) != &pair) {
            u64 a = pair.a;
            u64 b = pair.b;
            Reset();
            StateRef() = 2;
            Pair().a = a;
            Pair().b = b;
        }
        return *this;
    }
};
