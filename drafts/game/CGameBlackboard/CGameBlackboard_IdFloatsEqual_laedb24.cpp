// CGameBlackboard unit: equality of two holders of an id and a keyed array of floats, held either in place or
// by reference (kind 2). Names and layouts are placeholders.
#include "types.h"

struct UnkKeyedFloats_laedb24 {
    f32* values;
    u64* keys;
    u32 count;

    // The index of the key as the equality inlines it: a 64-bit index truncated to 32 bits.
    u32 FindWide(const u64& key) const {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return (u32)i;
        }
        return count;
    }
};

struct UnkIdFloats_laedb24 {
    u64 id;
    UnkKeyedFloats_laedb24 floats;
};

struct UnkIdFloatsRef_laedb24 {
    u64* id;
    UnkKeyedFloats_laedb24* floats;
};

struct UnkIdFloatsHolder_laedb24 {
    alignas(8) u8 storage[0x30];
    u32 kind;

    UnkIdFloats_laedb24& Value() { return *reinterpret_cast<UnkIdFloats_laedb24*>(storage); }
    UnkIdFloatsRef_laedb24& Ref() { return *reinterpret_cast<UnkIdFloatsRef_laedb24*>(storage); }

    u64& Id() { return kind == 2 ? *Ref().id : Value().id; }
    UnkKeyedFloats_laedb24& Floats() { return kind == 2 ? *Ref().floats : Value().floats; }
};

static inline bool Equal(UnkIdFloatsHolder_laedb24* self, UnkIdFloatsHolder_laedb24* other) {
    u64& x = self->Id();
    u64& y = other->Id();
    if (x != y)
        return false;
    UnkKeyedFloats_laedb24& a = self->Floats();
    UnkKeyedFloats_laedb24& b = other->Floats();
    if (a.count != b.count)
        return false;
    UnkKeyedFloats_laedb24 bb = b;
    for (u64 i = 0, n = a.count; i < n; ++i) {
        u32 j = bb.FindWide(a.keys[i]);
        if (j == bb.count)
            return false;
        if (bb.values[j] != a.values[i])
            return false;
    }
    return true;
}

bool fn_7100aedb24(UnkIdFloatsHolder_laedb24* self, UnkIdFloatsHolder_laedb24* other) { return Equal(self, other); }
