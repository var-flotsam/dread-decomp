// CGameBlackboard unit: equality of two holders of an id and a key/f32 map (held in place or by reference).
// Names and layouts are placeholders.
#include "types.h"

struct UnkKeyedFloats {
    f32* values;
    u64* keys;
    u32 count;
};

struct UnkEntryInPlace {
    u64 id;
    UnkKeyedFloats map;
};

struct UnkEntryRef {
    u64* id;
    UnkKeyedFloats* map;
};

struct UnkEntryHolder {
    alignas(8) u8 storage[0x30];
    u32 kind;

    UnkEntryInPlace& Value() { return *reinterpret_cast<UnkEntryInPlace*>(storage); }
    UnkEntryRef& Ref() { return *reinterpret_cast<UnkEntryRef*>(storage); }

    u64& Id() { return kind == 2 ? *Ref().id : Value().id; }
    UnkKeyedFloats& Map() { return kind == 2 ? *Ref().map : Value().map; }
};

bool fn_7100aed3a8(UnkEntryHolder* self, UnkEntryHolder* other) {
    if (self->Id() != other->Id())
        return false;
    UnkKeyedFloats& a = self->Map();
    UnkKeyedFloats& b = other->Map();
    u32 n = a.count;
    if (n != b.count)
        return false;
    f32* bv = b.values;
    u64* bk = b.keys;
    for (u64 i = 0; i != n; ++i) {
        u64 j = 0;
        while (bk[j] != a.keys[i]) {
            if (++j == n)
                return false;
        }
        if (static_cast<u32>(j) == n)
            return false;
        if (bv[static_cast<u32>(j)] != a.values[i])
            return false;
    }
    return true;
}
