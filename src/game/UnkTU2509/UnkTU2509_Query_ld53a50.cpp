// Unit 2509: forwards a shape query to the shape's handler, with the position moved by the shape's offset
// and half the body's height, and the two contact groups exchanged when the shape is flipped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "types.h"

using base::math::CVector3D;

struct UnkContactGroup_ld53a50 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;

    UnkContactGroup_ld53a50() {}
    UnkContactGroup_ld53a50(const UnkContactGroup_ld53a50& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8) {}
    UnkContactGroup_ld53a50& operator=(const UnkContactGroup_ld53a50& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        field_0x8 = other.field_0x8;
        return *this;
    }
};

struct UnkQueryDesc_ld53a50 {
    u32 kind;
    CVector3D position;             // 0x4
    UnkContactGroup_ld53a50 own;    // 0x10
    UnkContactGroup_ld53a50 other;  // 0x1c
    u32 field_0x28;
    u32 flags;  // 0x2c

    UnkQueryDesc_ld53a50() {}
    UnkQueryDesc_ld53a50(const UnkQueryDesc_ld53a50& o)
        : kind(o.kind), position(o.position), own(o.own), other(o.other), field_0x28(o.field_0x28), flags(o.flags) {}
};
static_assert(sizeof(UnkQueryDesc_ld53a50) == 0x30, "UnkQueryDesc_ld53a50 layout");

struct UnkQueryBody_ld53a50 {
    u8 pad_0x0[0x28];
    f32 height;  // 0x28
};

struct UnkQuery_ld53a50 {
    UnkQueryBody_ld53a50* body;
    UnkQueryDesc_ld53a50 desc;  // 0x8
};

struct UnkQueryResult_ld53a50 {
    u32 status;  // 1: nothing answered
    u32 field_0x4;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkQueryHandler_ld53a50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkQueryResult_ld53a50 Query(UnkQueryDesc_ld53a50 desc);  // 0x10
};

struct UnkQueryShape_ld53a50 {
    u8 pad_0x0[8];
    CVector3D offset;  // 0x8
    u16 flags;         // 0x14: bit 1 is set on a flipped shape
    u8 pad_0x16[0xa];
    UnkQueryHandler_ld53a50* handler;  // 0x20
};
static_assert(__builtin_offsetof(UnkQueryShape_ld53a50, handler) == 0x20, "UnkQueryShape_ld53a50 layout");

// The same query with its two contact groups exchanged.
static inline UnkQueryDesc_ld53a50 Flipped(const UnkQueryDesc_ld53a50& desc) {
    UnkQueryDesc_ld53a50 flipped = desc;
    flipped.own = desc.other;
    flipped.other = desc.own;
    return flipped;
}

UnkQueryResult_ld53a50 fn_7100d53a50(UnkQueryShape_ld53a50* shape, const UnkQuery_ld53a50* query) {
    if (UnkQueryHandler_ld53a50* handler = shape->handler) {
        CVector3D position = query->desc.position;
        position = position + shape->offset;
        UnkQueryDesc_ld53a50 desc;
        desc.own = query->desc.own;
        desc.other = query->desc.other;
        desc.field_0x28 = query->desc.field_0x28;
        desc.flags = query->desc.flags;
        desc.kind = query->desc.kind;
        const bool flipped = (shape->flags & 2) != 0;
        desc.position = position + CVector3D{0.0f, 0.0f, query->body->height * 0.5f};
        if (flipped)
            desc = Flipped(desc);
        desc.flags |= 9;
        return handler->Query(desc);
    }
    UnkQueryResult_ld53a50 result;
    result.status = 1;
    return result;
}
