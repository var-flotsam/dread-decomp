// Copy-assignments of polymorphic records of string ids and plain values (the vtable is not
// copied): a value, then ids each followed by plain data, or two ids then a 0x20-byte block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

using namespace base::global;

struct UnkIdValueRecord {
    void* vtable;
    u32 field_0x8;
    CStrId id_0x10;
    u64 field_0x18;
    CStrId id_0x20;
    u64 field_0x28;

    inline UnkIdValueRecord& operator=(const UnkIdValueRecord& other) {
        if (this != &other) {
            field_0x8 = other.field_0x8;
            id_0x10 = other.id_0x10;
            field_0x18 = other.field_0x18;
            id_0x20 = other.id_0x20;
            field_0x28 = other.field_0x28;
        }
        return *this;
    }
};

UnkIdValueRecord* fn_7100bd0260(UnkIdValueRecord* self, const UnkIdValueRecord* other) { return &(*self = *other); }
UnkIdValueRecord* fn_7100bd0364(UnkIdValueRecord* self, const UnkIdValueRecord* other) { return &(*self = *other); }

struct UnkIdPairBlockRecord {
    virtual ~UnkIdPairBlockRecord();
    u32 field_0x8;
    CStrId sFXId;  // 0x10
    CStrId sMaterialName;
    s32 ePropertyName;
    s32 eStage;
    f32 fColorR;
    f32 fColorG;
    f32 fColorB;
    f32 fColorA;
    f32 fHDR;
    f32 fTime;
};

UnkIdPairBlockRecord* fn_7100cc1e10(UnkIdPairBlockRecord* self, const UnkIdPairBlockRecord* other) {
    if (self != other)
        *self = *other;
    return self;
}
UnkIdPairBlockRecord* fn_7100cc1f14(UnkIdPairBlockRecord* self, const UnkIdPairBlockRecord* other) {
    if (self != other)
        *self = *other;
    return self;
}

// One or two ids then Bytes bytes of plain values.
template <u32 NumIds, u32 Bytes>
struct UnkIdsBlockRecord;

template <>
struct UnkIdsBlockRecord<1, 0x2d> {
    virtual ~UnkIdsBlockRecord();
    u32 field_0x8;
    CStrId sAction;  // 0x10
    f32 fProbability;
    bool bPlayerOnViewDir;
    bool bCheckPlayerNotInvulnerable;
    bool bCheckPlayerInvulnerable;
    f32 fCheckPlayerMaxDistance;  // 0x20
    f32 fCheckPlayerMinDistance;
    f32 fCheckPlayerMinUpDistance;
    f32 fCheckPlayerMaxUpDistance;
    f32 fCheckNavPathMaxDistance;
    f32 fCheckNavPathMinDistance;
    s32 iFrame;
    s32 iBehaviorPresetMin;
    s32 iBehaviorPresetMax;
    bool bCheckInCombat;  // 0x44
};

template <>
struct UnkIdsBlockRecord<2, 0x1c> {
    virtual ~UnkIdsBlockRecord();
    u32 field_0x8;
    CStrId sFXId;  // 0x10
    CStrId sMaterialName;
    s32 ePropertyName;
    s32 eStage;
    f32 fColorR;
    f32 fColorG;
    f32 fColorB;
    f32 fColorA;
    f32 fHDR;
};

using UnkIdsBlockRecord_1_2d = UnkIdsBlockRecord<1, 0x2d>;
using UnkIdsBlockRecord_2_1c = UnkIdsBlockRecord<2, 0x1c>;

UnkIdsBlockRecord_1_2d* fn_7100caca2c(UnkIdsBlockRecord_1_2d* self, const UnkIdsBlockRecord_1_2d* other) {
    if (self != other)
        *self = *other;
    return self;
}
UnkIdsBlockRecord_1_2d* fn_7100cacae8(UnkIdsBlockRecord_1_2d* self, const UnkIdsBlockRecord_1_2d* other) {
    if (self != other)
        *self = *other;
    return self;
}
UnkIdsBlockRecord_2_1c* fn_7100cc0880(UnkIdsBlockRecord_2_1c* self, const UnkIdsBlockRecord_2_1c* other) {
    if (self != other)
        *self = *other;
    return self;
}
UnkIdsBlockRecord_2_1c* fn_7100cc098c(UnkIdsBlockRecord_2_1c* self, const UnkIdsBlockRecord_2_1c* other) {
    if (self != other)
        *self = *other;
    return self;
}

// A value, three blocks of plain words, an id, plain data, an id and a final value.
struct UnkWords0x10 {
    u32 words[4];
};
struct UnkWords0x20 {
    u32 words[8];
};
struct UnkWords0x1c {
    u32 words[7];
};

struct UnkWordsRecord {
    void* vtable;
    u32 field_0x8;
    UnkWords0x10 field_0xc;
    UnkWords0x20 field_0x1c;
    UnkWords0x1c field_0x3c;

    UnkWordsRecord& operator=(const UnkWordsRecord& other) {
        field_0x8 = other.field_0x8;
        field_0xc = other.field_0xc;
        field_0x1c = other.field_0x1c;
        field_0x3c = other.field_0x3c;
        return *this;
    }
};

struct UnkWordsIdsRecord : UnkWordsRecord {
    CStrId sNode;  // 0x58
    f32 fOffsetX;
    f32 fOffsetY;
    f32 fOffsetZ;
    f32 fRawOffsetX;
    f32 fRawOffsetY;
    f32 fRawOffsetZ;
    CStrId sDirection;  // 0x78
    u32 field_0x80;
};
static_assert(sizeof(UnkWordsIdsRecord) == 0x88, "");

UnkWordsIdsRecord* fn_7100cb55d8(UnkWordsIdsRecord* self, const UnkWordsIdsRecord* other) {
    if (self != other)
        *self = *other;
    return self;
}
UnkWordsIdsRecord* fn_7100cb5734(UnkWordsIdsRecord* self, const UnkWordsIdsRecord* other) {
    if (self != other)
        *self = *other;
    return self;
}
