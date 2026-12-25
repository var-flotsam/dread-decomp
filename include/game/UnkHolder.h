#pragma once

// UnkHolder: a value-or-reference holder of a string id and an array. Kind 1 holds them in place, kind 2
// points at them (UnkPairRef), kind 0 is empty. Name and layout are placeholders; the binary has two copies
// of its functions (CNavMeshItemComponent's and CBreakableTileGroupComponent's units).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "game/UnkArray_untyped.h"
#include "game/UnkPairRef.h"
#include "types.h"

// The id and array a holder of kind 1 keeps in place.
struct UnkHolderValue {
    UnkMovedId id;
    UnkArray array;
};

// Untyped storage for either form.
struct UnkHolder {
    alignas(8) u8 storage[0x30];
    u32 kind;

    UnkHolderValue& Value() { return *reinterpret_cast<UnkHolderValue*>(storage); }
    UnkPairRef& Ref() { return *reinterpret_cast<UnkPairRef*>(storage); }
    const UnkPairRef& Ref() const { return *reinterpret_cast<const UnkPairRef*>(storage); }

    UnkMovedId& Id() { return kind == 2 ? *Ref().id : Value().id; }
    UnkArray& Array() { return kind == 2 ? *Ref().array : Value().array; }

    void Reset() {
        if (kind == 1) {
            Value().~UnkHolderValue();
            kind = 0;
        } else if (kind == 2) {
            kind = 0;
        }
    }

    // Refers to `id` and `array` (kind 2), destroying what it held.
    void SetRef(UnkMovedId* id, UnkArray* array) {
        Reset();
        kind = 2;
        Ref().id = id;
        Ref().array = array;
    }

    UnkHolder& operator=(const UnkPairRef& ref) {
        if (static_cast<const void*>(this) != &ref)
            SetRef(ref.id, ref.array);
        return *this;
    }

    // Assignment from a holder that refers to its id and array (kind 2) or is empty.
    void AssignRef(const UnkHolder& other) {
        if (this != &other) {
            Reset();
            kind = other.kind;
            Ref() = other.Ref();
        }
    }

    // Move construction: the new holder always holds the id and array in place (kind 1).
    void MoveFrom(UnkHolder& other) {
        kind = 0;
        if (other.kind == 1) {
            kind = 1;
            new (&Value().id) UnkMovedId(static_cast<UnkMovedId&&>(other.Value().id));
            new (&Value().array) UnkArray(static_cast<UnkArray&&>(other.Value().array));
        } else if (other.kind == 2) {
            kind = 1;
            UnkMovedId& id = *other.Ref().id;
            UnkArray& array = *other.Ref().array;
            new (&Value().id) UnkMovedId(static_cast<UnkMovedId&&>(id));
            new (&Value().array) UnkArray(static_cast<UnkArray&&>(array));
        }
    }

    // Equality: the same id and the same array elements (compared as pointers).
    bool Equals(UnkHolder& other) {
        UnkMovedId& x = Id();
        UnkMovedId& y = other.Id();
        if (x.data != y.data)
            return false;
        UnkArray& a = Array();
        UnkArray& b = other.Array();
        if (a.count != b.count)
            return false;
        void** p = static_cast<void**>(a.data);
        void** q = static_cast<void**>(b.data);
        for (u64 n = a.count; n != 0; --n, ++p, ++q) {
            if (*q != *p)
                return false;
        }
        return true;
    }
};
