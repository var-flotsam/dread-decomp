// Unit 2566 (minimap): equality of two holders of an id and a list of keyed positions, each held in place (kind 1)
// or by reference (kind 2): the same id and positions equal within a tolerance. Names and layouts are
// placeholders.
#include "base/math/UnkScaleTolerance.h"
#include "types.h"

struct UnkKeyedPos_leb0ad4 {
    u64 key;
    f32 x;
    f32 y;

    bool operator==(const UnkKeyedPos_leb0ad4& o) const {
        return key == o.key && x - g_unk_7101647774 <= o.x && g_unk_7101647774 + x >= o.x &&
               y - g_unk_7101647774 <= o.y && g_unk_7101647774 + y >= o.y;
    }
};

struct UnkId_leb0ad4 {
    u64 data;
};

struct UnkPosList_leb0ad4 {
    UnkKeyedPos_leb0ad4* data;
    u32 count;
};

struct UnkPair_leb0ad4 {
    UnkId_leb0ad4 id;
    UnkPosList_leb0ad4 list;
};

struct UnkPairRef_leb0ad4 {
    UnkId_leb0ad4* id;
    UnkPosList_leb0ad4* list;
};

// Untyped storage for either form.
struct UnkHolder_leb0ad4 {
    alignas(8) u8 storage[0x30];
    u32 kind;

    UnkPair_leb0ad4& Value() { return *reinterpret_cast<UnkPair_leb0ad4*>(storage); }
    UnkPairRef_leb0ad4& Ref() { return *reinterpret_cast<UnkPairRef_leb0ad4*>(storage); }

    UnkId_leb0ad4& Id() { return kind == 2 ? *Ref().id : Value().id; }
    UnkPosList_leb0ad4& List() { return kind == 2 ? *Ref().list : Value().list; }
};

static inline bool Equal(UnkHolder_leb0ad4* self, UnkHolder_leb0ad4* other) {
    UnkId_leb0ad4& x = self->Id();
    UnkId_leb0ad4& y = other->Id();
    if (x.data != y.data)
        return false;
    UnkPosList_leb0ad4& a = self->List();
    UnkPosList_leb0ad4& b = other->List();
    if (a.count != b.count)
        return false;
    for (u64 i = 0; i < a.count; i++) {
        if (!(b.data[i] == a.data[i]))
            return false;
    }
    return true;
}

bool fn_7100eb0ad4(UnkHolder_leb0ad4* self, UnkHolder_leb0ad4* other) {
    return Equal(self, other);
}
