#pragma once

// The engine array (base::global::CRntVector's layout) of 16-byte type-erased values: a value of at most 8
// bytes held in place and its reflection type (base::reflection::CType), whose copy-construct, move-construct
// and destroy functions (CType+0x30, +0x38, +0x40) the array uses on the value. The values are reflected
// values of any type (fn_7100ad32d0 returns a u32 or a CStrId as one, typed by its reflection type;
// fn_7100ad370c compares the type with the u32 type), and the property path of a game link (CGameLink.h,
// resolved by fn_7100ad7cc0) is one. The layout of a value is base::reflection::InlineValue's
// (base/reflection/ReflectedAttributes.h). The names ErasedValue, ErasedValueVector and
// OwnedErasedValueVector are inferred from that role: no RTTI, reflection string or
// mercury-engine-data-structures entry names any of them (they were UnkErasedValue_0x10, UnkErasedVector and
// UnkOwnedErasedVector). The layout is what fn_710023b29c and its callers read. ErasedValueVector itself has
// no constructor or destructor (fn_71007abba4 builds one field by field); the owning form the game links hold
// is OwnedErasedValueVector.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct ErasedValue {
    void* storage;
    // The value's type: its functions construct and destroy the value in place (at `this`). It was a
    // placeholder table (UnkErasedOps, then ErasedValueOps) naming only the three slots used here.
    const base::reflection::CType* type;

    ErasedValue(ErasedValue&& other) {
        type = other.type;
        if (type && type->m_moveConstruct)
            type->m_moveConstruct(this, &other);
        other.type = nullptr;
    }
    ~ErasedValue() {
        if (type) {
            type->m_destroy(this);
            type = nullptr;
        }
    }
};
static_assert(sizeof(ErasedValue) == 0x10, "ErasedValue layout");

struct ErasedValueVector {
    ErasedValue* data;
    u32 count;
    u32 capacity;
    u32 step;
    // CRntVector's grow_on_access (base/global/CRntVector.h): the same member at the same offset, set
    // and copied as CRntVector's constructors do; no code found reads it on this array.
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;
};
static_assert(sizeof(ErasedValueVector) == 0x28, "ErasedValueVector layout");

// The array as a game link owns it: created empty with flags 0xf, destroyed with its values
// (the destructor's loop is written out; the element destructor inlined gives the same code).
struct OwnedErasedValueVector : ErasedValueVector {
    OwnedErasedValueVector() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        grow_on_access = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~OwnedErasedValueVector() {
        if (data) {
            for (u64 i = 0; i < count; ++i) {
                ErasedValue& v = data[i];
                if (v.type) {
                    v.type->m_destroy(&v);
                    v.type = nullptr;
                }
            }
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// Destroys the values and empties the array, keeping its buffer (src/base/ErasedValueVector.cpp).
void fn_7100ad3588(ErasedValueVector* self);

// Appends a copy of `value` (src/game/UnkTU341/fn_710023b424.cpp; fn_710023b29c calls it).
void fn_710023b424(ErasedValueVector* self, const ErasedValue* value);

// Copy-assignment (src/game_lo/fn_710023b29c.cpp): destroys the current elements, grows the
// buffer to the other array's capacity if needed, then appends a copy of each element. Returns
// self.
ErasedValueVector* fn_710023b29c(ErasedValueVector* self, const ErasedValueVector* other);
