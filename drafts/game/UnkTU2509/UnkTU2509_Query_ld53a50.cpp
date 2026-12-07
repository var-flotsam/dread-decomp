// Unit 2509: forwards a shape query to the owner's handler, with the position moved by this shape's
// offset and half the body height, and the two contact groups swapped when the shape is flipped.
// Names and layouts are placeholders.
#include "types.h"

struct UnkTU2509Group {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkTU2509QueryDesc {
    u32 field_0x0;
    f32 x;
    f32 y;
    f32 z;
    UnkTU2509Group first;
    UnkTU2509Group second;
    u32 field_0x28;
    u32 flags;
};
static_assert(sizeof(UnkTU2509QueryDesc) == 0x30, "");

struct UnkTU2509Body {
    u8 pad_0x0[0x28];
    f32 height;
};

struct UnkTU2509Query {
    UnkTU2509Body* body;
    UnkTU2509QueryDesc desc;
};

struct UnkTU2509Result {
    u32 status;
    u32 field_0x4;
    u64 field_0x8;
    u64 field_0x10;
};

struct UnkTU2509Handler {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkTU2509Result vf_0x10(const UnkTU2509QueryDesc* desc);
};

struct UnkTU2509Shape {
    u8 pad_0x0[0x8];
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;
    u16 shape_flags;
    u8 pad_0x16[0xa];
    UnkTU2509Handler* handler;
};
static_assert(__builtin_offsetof(UnkTU2509Shape, handler) == 0x20, "");

UnkTU2509Result fn_7100d53a50(UnkTU2509Shape* shape, const UnkTU2509Query* query) {
    UnkTU2509Handler* handler = shape->handler;
    if (handler == nullptr) {
        UnkTU2509Result result;
        result.status = 1;
        return result;
    }

    f32 x = query->desc.x + shape->offset_x;
    f32 y = query->desc.y + shape->offset_y;
    f32 z = query->desc.z + shape->offset_z;
    f32 halfHeight = query->body->height * 0.5f;

    const UnkTU2509QueryDesc& in = query->desc;
    bool flipped = (shape->shape_flags & 2) != 0;

    UnkTU2509QueryDesc desc;
    desc.field_0x0 = in.field_0x0;
    u32 first0 = in.first.field_0x0;
    u32 first4 = in.first.field_0x4;
    u32 first8 = in.first.field_0x8;
    u32 second0 = in.second.field_0x0;
    u32 second4 = in.second.field_0x4;
    u32 second8 = in.second.field_0x8;
    desc.first.field_0x0 = flipped ? second0 : first0;
    desc.first.field_0x4 = flipped ? second4 : first4;
    desc.first.field_0x8 = flipped ? second8 : first8;
    desc.second.field_0x0 = flipped ? first0 : second0;
    desc.second.field_0x4 = flipped ? first4 : second4;
    desc.second.field_0x8 = flipped ? first8 : second8;
    desc.field_0x28 = query->desc.field_0x28;
    desc.flags = query->desc.flags | 9;
    desc.x = x + 0.0f;
    desc.y = y + 0.0f;
    desc.z = z + halfHeight;
    return handler->vf_0x10(&desc);
}
