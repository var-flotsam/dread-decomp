#pragma once

// A bag of values written under string ids: a component function's parameters (ComponentFunction::params),
// and what objects, menus and scripts fill to describe a state and hand on (fn_71010e560c). Each value is
// written to the bag's stream under its id's 64-bit key, with a record of where it is and a kind letter
// for its type ('f' float, 'b' bool, 'i' integer, 'u' unsigned, 's' string, 'v' vector, among others; the
// reader fn_71011adbb8 takes the letters from a character class file). The ids written are kept as well.
//
// The type's name and its members' names are inferred from what the code does: mercury-engine-data-structures
// reads the same parameters (a component function's "params", by name) and gives the type no name. 0x88 bytes;
// destroyed by fn_710050e8e4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkHashStream.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "types.h"

// Where one value is: its position in the bag's stream, its id's key and its kind letter.
struct PropertyRecord {
    u64 position;  // 0x0
    u64 key;       // 0x8: the 64-bit key of the value's string id
    u32 kind;      // 0x10: a letter for the value's type

    PropertyRecord(u64 position, u64 key, u32 kind) : position(position), key(key), kind(kind) {}
    PropertyRecord(const PropertyRecord& other) : position(other.position), key(other.key), kind(other.kind) {}
};
static_assert(sizeof(PropertyRecord) == 0x18, "PropertyRecord size");

struct PropertyBag;
void fn_710050e8e4(PropertyBag* bag);  // the destructor

struct PropertyBag {
    // One record per value written, in the order they were first written.
    base::global::CRntVector<PropertyRecord> records{0x3d};
    // The values themselves, built with the bag's allocation flags.
    base::global::CRntFile stream = NewStream();
    // The ids written.
    base::global::CRntVector<base::global::CStrId> names{0x3d};

    ~PropertyBag() { fn_710050e8e4(this); }

private:
    static base::global::CRntFile NewStream() {
        base::global::CRntFile stream;
        fn_710007be8c(&stream, 0x3d, nullptr);
        return stream;
    }
};
static_assert(sizeof(PropertyBag) == 0x88, "PropertyBag size");
static_assert(__builtin_offsetof(PropertyBag, stream) == 0x28, "PropertyBag::stream");
static_assert(__builtin_offsetof(PropertyBag, names) == 0x60, "PropertyBag::names");

// The writers, one per value type, each compiled into the unit that first uses it.
void fn_710033187c(PropertyBag* bag, const base::global::CStrId& key, f32 value);
void fn_710050f4ac(PropertyBag* bag, const base::global::CStrId& key, bool value);
void fn_710050e4dc(PropertyBag* bag, const base::global::CStrId& key, const char* value);
void fn_7100aa3b9c(PropertyBag* bag, const base::global::CStrId& key, u32 value);
void fn_7101076a90(PropertyBag* bag, const base::global::CStrId& key, const base::math::CVector3D& value);
