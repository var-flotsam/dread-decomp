// CGameBlackboard unit: its copy of the equality of two holders of an id and a keyed array of floats, held
// either in place or by reference (kind 2).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkKeyedFloats_laedb24 {
    f32* values;
    u64* keys;
    u32 count;
};

// The value of the key as the equality inlines it: a 64-bit index truncated to 32 bits, the arrays read once.
static inline const f32* FindWide(const UnkKeyedFloats_laedb24* self, const u64& key) {
    const f32* v = self->values;
    const u64* k = self->keys;
    for (u64 i = 0; i < self->count; ++i) {
        if (k[i] == key)
            return &v[(u32)i];
    }
    return &v[self->count];
}

struct UnkIdFloats_laedb24 {
    const void* id;
    UnkKeyedFloats_laedb24 floats;
};

struct UnkIdFloatsRef_laedb24 {
    const void** id;
    UnkKeyedFloats_laedb24* floats;
};

struct UnkIdFloatsHolder_laedb24 {
    alignas(8) u8 storage[0x30];
    u32 kind;

    UnkIdFloats_laedb24& Value() { return *reinterpret_cast<UnkIdFloats_laedb24*>(storage); }
    UnkIdFloatsRef_laedb24& Ref() { return *reinterpret_cast<UnkIdFloatsRef_laedb24*>(storage); }

    const void*& Id() { return kind == 2 ? *Ref().id : Value().id; }
    UnkKeyedFloats_laedb24& Floats() { return kind != 2 ? Value().floats : *Ref().floats; }
};

static inline bool Equal(UnkIdFloatsHolder_laedb24* self, UnkIdFloatsHolder_laedb24* other) {
    const void*& x = self->Id();
    const void*& y = other->Id();
    if (x != y)
        return false;
    UnkKeyedFloats_laedb24& a = self->Floats();
    UnkKeyedFloats_laedb24& b = other->Floats();
    if (a.count != b.count)
        return false;
    for (u32 i = 0; i < a.count; ++i) {
        const f32* v = FindWide(&b, a.keys[i]);
        if (v == &b.values[b.count])
            return false;
        if (*v != a.values[i])
            return false;
    }
    return true;
}

bool fn_7100aedb24(UnkIdFloatsHolder_laedb24* self, UnkIdFloatsHolder_laedb24* other) { return Equal(self, other); }
