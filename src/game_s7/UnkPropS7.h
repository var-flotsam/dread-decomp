#pragma once

// A named setting passed to an object's property handler: the handler compares the property's
// name with keys from the id table built by fn_7100031894, then reads the value from the
// property's stream or writes it there. Handlers return a u32 flag (whether the property was
// handled): with bool, returning the base handler's result would mask it first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"

namespace unk_prop {

using base::global::CStrId;

// The string data behind a key, seen as a shared name. The use count is a union member, so the
// key's pointer is reloaded after the increment.
struct UnkKeyName {
    u8 unk_0x0[0x30];
    u64 hash;
    u8 unk_0x38[0xc];
    union {
        u32 use_count;
    };
};

// The same data behind the property's name. Here the count is a plain member and the property's
// pointer a union member: the key's pointer is read before the name's count is stored, and the
// property's pointer after.
struct UnkPropName {
    u8 unk_0x0[0x30];
    u64 hash;
    u8 unk_0x38[0xc];
    u32 use_count;
};

struct UnkProp {
    u8 unk_0x0[0x8];
    union {
        UnkPropName* name;
    };
    u8 unk_0x10[0x28];
    u8 stream[0x40];
    bool set;  // true: store the stream's value in the object; false: write the value out
};

// The keys are slots of the id table, GameManagerIdTable() (game/UnkGameManagerIdTable.h).

inline UnkKeyName* KeyName(const CStrId& key) {
    return reinterpret_cast<UnkKeyName*>(key.data);
}

// Whether the property is named `key`; counts a use of both names.
inline bool Is(UnkProp* p, const CStrId& key) {
    ++KeyName(key)->use_count;
    UnkKeyName* k = KeyName(key);
    ++p->name->use_count;
    return p->name->hash == k->hash;
}

// Whether the property is named `name` (a string built for the comparison); counts a use of
// the property's name only.
inline bool IsName(UnkProp* p, const base::global::CRntString& name) {
    ++p->name->use_count;
    return p->name->hash == (u64)name.key;
}

}  // namespace unk_prop

// Formatted stream access ("i" integer, "b" bool, "f" float, "s" string; reads take pointers).
