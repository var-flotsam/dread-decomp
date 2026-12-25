// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "base/UnkPooledStrId.h"

struct Unk3_710061bf24 {
    u64 field_0x0;  // 0x0
    u64 field_0x8;  // 0x8
};

struct Unk0_710061bf24 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    base::global::CStrId field_0x8;  // 0x8
    Unk3_710061bf24 field_0x10;  // 0x10
};

// The holder when its kind is 2: it refers to a key and an entry elsewhere.
struct Unk1_710061bf24 {
    u32* field_0x0;                  // 0x0
    Unk0_710061bf24* field_0x8;  // 0x8
};

// The holder when its kind is 1: it holds the key and the entry itself.
struct Unk2_710061bf24 {
    u32 field_0x0;                  // 0x0
    Unk0_710061bf24 field_0x8;  // 0x8
    u32 field_0x28;                 // 0x28

    u32& Key() { return field_0x28 == 2 ? *reinterpret_cast<Unk1_710061bf24*>(this)->field_0x0 : field_0x0; }
    Unk0_710061bf24& Value() { return field_0x28 == 2 ? *reinterpret_cast<Unk1_710061bf24*>(this)->field_0x8 : field_0x8; }
};

Unk2_710061bf24* fn_710061bf24(Unk2_710061bf24* self, const Unk2_710061bf24* other) {
    switch (other->field_0x28) {
    case 1:
        self->Key() = other->field_0x0;
        self->Value() = other->field_0x8;
        break;
    case 2: {
        const Unk1_710061bf24* ref = reinterpret_cast<const Unk1_710061bf24*>(other);
        self->Key() = *ref->field_0x0;
        self->Value() = *ref->field_0x8;
        break;
    }
    default:
        break;
    }
    return self;
}
