// CGameBlackboard unit: its copy of the equality of two holders of an id and a keyed array of floats, held
// either in place or by reference (kind 2). Names and layouts are placeholders.
#include "types.h"

struct UnkKeyedFloats_laed3a8 {
    f32* values;
    u64* keys;
    u32 count;
};

// The value of the key as the equality inlines it: a 64-bit index truncated to 32 bits, the arrays read once.
static inline const f32* FindWide(const UnkKeyedFloats_laed3a8* self, const u64& key) {
    const f32* v = self->values;
    const u64* k = self->keys;
    for (u64 i = 0; i < self->count; ++i) {
        if (k[i] == key)
            return &v[(u32)i];
    }
    return &v[self->count];
}

struct UnkIdFloats_laed3a8 {
    const void* id;
    UnkKeyedFloats_laed3a8 floats;
};

struct UnkIdFloatsRef_laed3a8 {
    const void** id;
    UnkKeyedFloats_laed3a8* floats;
};

struct UnkIdFloatsHolder_laed3a8 {
    alignas(8) u8 storage[0x30];
    u32 kind;

    UnkIdFloats_laed3a8& Value() { return *reinterpret_cast<UnkIdFloats_laed3a8*>(storage); }
    UnkIdFloatsRef_laed3a8& Ref() { return *reinterpret_cast<UnkIdFloatsRef_laed3a8*>(storage); }

    const void*& Id() { return kind == 2 ? *Ref().id : Value().id; }
    UnkKeyedFloats_laed3a8& Floats() { return kind != 2 ? Value().floats : *Ref().floats; }
};

static inline bool Equal(UnkIdFloatsHolder_laed3a8* self, UnkIdFloatsHolder_laed3a8* other) {
    const void*& x = self->Id();
    const void*& y = other->Id();
    if (x != y)
        return false;
    UnkKeyedFloats_laed3a8& a = self->Floats();
    UnkKeyedFloats_laed3a8& b = other->Floats();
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

bool fn_7100aed3a8(UnkIdFloatsHolder_laed3a8* self, UnkIdFloatsHolder_laed3a8* other) { return Equal(self, other); }

// The same code as fn_7100aed3a8, at another address.
bool fn_7100aedb24(UnkIdFloatsHolder_laed3a8* self, UnkIdFloatsHolder_laed3a8* other) { return Equal(self, other); }
