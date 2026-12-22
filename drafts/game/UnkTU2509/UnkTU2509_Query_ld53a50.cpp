// Unit 2509: forwards a shape query to the shape's handler, with the position moved by the shape's offset
// and half the body height, and the two contact groups swapped when the shape is flipped.
// Names and layouts are placeholders.
#include <utility>

#include "base/math/CVectorOps.h"
#include "types.h"

struct UnkTU2509Group {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
};

struct UnkTU2509QueryDesc {
    u32 kind;
    base::math::CVector3D position;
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
    base::math::CVector3D offset;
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

    UnkTU2509QueryDesc desc = query->desc;
    desc.position = desc.position + shape->offset +
                    base::math::CVector3D{0.0f, 0.0f, query->body->height * 0.5f};
    if (shape->shape_flags & 2) {
        std::swap(desc.first, desc.second);
    }
    desc.flags |= 9;
    return handler->vf_0x10(&desc);
}
