#pragma once

// The engine array (base::global::CRntVector's layout) of 16-byte type-erased values: a storage word and
// the value's function table, whose copy, move and destroy entries the array uses. The values are
// reflected values of any type (fn_7100ad32d0 returns a u32 or a CStrId as one, typed by its
// reflection type), and the callback array of a game link (CGameLink.h) is one. The names
// ErasedValue, ErasedValueOps, ErasedValueVector and OwnedErasedValueVector are inferred from that
// role: no RTTI, reflection string or mercury-engine-data-structures entry names any of them
// (they were UnkErasedValue_0x10, UnkErasedOps, UnkErasedVector and UnkOwnedErasedVector). The
// layout is what fn_710023b29c and its callers read. The table pointer is a union member: the
// original reloads the array's fields after storing it. ErasedValueVector itself has no
// constructor or destructor (fn_71007abba4 builds one field by field); the owning form the
// callback sets hold is OwnedErasedValueVector.

#include "base/global/CRntVector.h"
#include "types.h"

struct ErasedValue;

// Function table of a type-erased value; only the slots used here are named.
struct ErasedValueOps {
    void* field_0x0[6];
    void (*copy)(ErasedValue* dst, const ErasedValue* src);
    void (*move)(ErasedValue* dst, ErasedValue* src);
    void (*destroy)(ErasedValue* self);
};

struct ErasedValue {
    void* storage;
    union {
        ErasedValueOps* ops;
    };

    ErasedValue(ErasedValue&& other) {
        ops = other.ops;
        if (ops && ops->move)
            ops->move(this, &other);
        other.ops = nullptr;
    }
    ~ErasedValue() {
        if (ops) {
            ops->destroy(this);
            ops = nullptr;
        }
    }
};
static_assert(sizeof(ErasedValue) == 0x10, "ErasedValue layout");

struct ErasedValueVector {
    ErasedValue* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;  // CRntVector's grow_on_access by position; nothing reads it for this array
    u32 flags;
    base::IAllocator* allocator;
};
static_assert(sizeof(ErasedValueVector) == 0x28, "ErasedValueVector layout");

// The array as a callback set owns it: created empty with flags 0xf, destroyed with its values
// (the destructor's loop is written out; the element destructor inlined gives the same code).
struct OwnedErasedValueVector : ErasedValueVector {
    OwnedErasedValueVector() {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = 10;
        field_0x14 = true;
        flags = 0xf;
        allocator = GetDefaultAllocator();
    }
    ~OwnedErasedValueVector() {
        if (data) {
            for (u64 i = 0; i < count; ++i) {
                ErasedValue& v = data[i];
                if (v.ops) {
                    v.ops->destroy(&v);
                    v.ops = nullptr;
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

// Appends a copy of `value` (not matched yet; fn_710023b29c calls it).
void fn_710023b424(ErasedValueVector* self, const ErasedValue* value);

// Copy-assignment (src/game_lo/fn_710023b29c.cpp): destroys the current elements, grows the
// buffer to the other array's capacity if needed, then appends a copy of each element. Returns
// self.
ErasedValueVector* fn_710023b29c(ErasedValueVector* self, const ErasedValueVector* other);
