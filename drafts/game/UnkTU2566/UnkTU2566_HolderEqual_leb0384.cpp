// Unit 2566 (minimap): equality of two holders of an id and a list of keyed positions, each held in place (kind 1)
// or by reference (kind 2): the same id and positions equal within a tolerance. Names and layouts are
// placeholders.
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

struct UnkKeyedPos_leb0384 {
    u64 key;
    f32 x;
    f32 y;

    bool operator==(const UnkKeyedPos_leb0384& o) const {
        return key == o.key && x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x &&
               y - g_unk_7101647774 <= o.y && g_unk_7101647774 + y >= o.y;
    }
};

struct UnkId_leb0384 {
    u64 data;
};

struct UnkPosList_leb0384 {
    UnkKeyedPos_leb0384* data;
    u32 count;
};

struct UnkPair_leb0384 {
    UnkId_leb0384 id;
    UnkPosList_leb0384 list;
};

struct UnkPairRef_leb0384 {
    UnkId_leb0384* id;
    UnkPosList_leb0384* list;
};

// Untyped storage for either form.
struct UnkHolder_leb0384 {
    alignas(8) u8 storage[0x30];
    u32 kind;

    UnkPair_leb0384& Value() { return *reinterpret_cast<UnkPair_leb0384*>(storage); }
    UnkPairRef_leb0384& Ref() { return *reinterpret_cast<UnkPairRef_leb0384*>(storage); }

    UnkId_leb0384& Id() { return kind == 2 ? *Ref().id : Value().id; }
    UnkPosList_leb0384& List() { return kind != 2 ? Value().list : *Ref().list; }
};

static inline bool Equal(UnkHolder_leb0384* self, UnkHolder_leb0384* other) {
    UnkId_leb0384& x = self->Id();
    UnkId_leb0384& y = other->Id();
    if (x.data != y.data)
        return false;
    UnkPosList_leb0384& a = self->List();
    UnkPosList_leb0384& b = other->List();
    if (a.count != b.count)
        return false;
    if (a.count == 0)
        return true;
    u64 i = 0;
    do {
        if (!(b.data[i] == a.data[i]))
            return false;
    } while (++i < a.count);
    return true;
}

bool fn_7100eb0384(UnkHolder_leb0384* self, UnkHolder_leb0384* other) {
    return Equal(self, other);
}
