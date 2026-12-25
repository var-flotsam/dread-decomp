// Unit 32: refreshes a transform node's record (+0x28) from its parent's owner, or from a fallback
// record when the owner has none, then applies the node's local matrix (+0x84) when it is attached.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkXformStaticZero32.h"
#include "types.h"

inline const UnkXformStaticZero32& UnkXformStaticZero() {
    static UnkXformStaticZero32 s_value asm("g_unk_7101d4ec40");
    return s_value;
}

// The complement of that zero's low four bits.
inline u32 UnkXformDefaultFlags() {
    static u32 s_mask asm("g_unk_7101d4ec30") = ~UnkXformStaticZero().value & 0xf;
    return s_mask;
}

// The fields of Transform (game/UnkXformNode.h), with its word-by-word assignment.
struct UnkXformRecord_l025df8 {
    f32 m[16];
    f32 angle[3];  // 0x40
    f32 scale[3];  // 0x4c
    u32 flags;     // 0x58

    // The identity: unit matrix, zero angles, unit scale.
    UnkXformRecord_l025df8() {
        for (int i = 0; i < 16; i++)
            m[i] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
        angle[0] = 0.0f;
        angle[1] = 0.0f;
        angle[2] = 0.0f;
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
        flags = UnkXformDefaultFlags();
    }

    // From a matrix alone: angles and scale are derived on first use.
    UnkXformRecord_l025df8(const base::math::Matrix44& matrix) {
        base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(m), matrix);
        angle[0] = 0.0f;
        angle[1] = 0.0f;
        angle[2] = 0.0f;
        scale[0] = 0.0f;
        scale[1] = 0.0f;
        scale[2] = 0.0f;
        flags = 8;
    }

    UnkXformRecord_l025df8& operator=(const UnkXformRecord_l025df8& o) {
        if (&o != this) {
            base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(m),
                                   *reinterpret_cast<const base::math::Matrix44*>(o.m));
            angle[0] = o.angle[0];
            angle[1] = o.angle[1];
            angle[2] = o.angle[2];
            scale[0] = o.scale[0];
            scale[1] = o.scale[1];
            scale[2] = o.scale[2];
            flags = o.flags;
        }
        return *this;
    }

    // Rebuilt first when it is not valid.
    const base::math::Matrix44& GetMatrix() {
        return fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(this));
    }
};
static_assert(sizeof(UnkXformRecord_l025df8) == 0x5c, "UnkXformRecord_l025df8 layout");

// What a node's parent belongs to: hands out the record of the child in a slot.
struct UnkXformOwner_l025df8 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual bool GetChildRecord(UnkXformRecord_l025df8* out, s32 slot);
};

struct UnkXformNode_l025df8 {
    UnkXformNode_l025df8* parent;    // 0x0
    u8 pad_0x8[0x18];
    UnkXformOwner_l025df8* owner;    // 0x20
    UnkXformRecord_l025df8 record;   // 0x28
    base::math::Matrix44 local;      // 0x84
    s32 slot;                        // 0xc4
    s32 count;                       // 0xc8
    bool attached;                   // 0xcc

    // The record placed by the local matrix under the current one.
    UnkXformRecord_l025df8 LocalRecord() {
        const base::math::Matrix44& offset = local;
        return UnkXformRecord_l025df8(fn_71000127c8(record.GetMatrix(), offset));
    }
};
static_assert(__builtin_offsetof(UnkXformNode_l025df8, attached) == 0xcc, "UnkXformNode_l025df8 layout");

void fn_7100025df8(UnkXformNode_l025df8* self, const UnkXformRecord_l025df8& fallback) {
    UnkXformRecord_l025df8 fromOwner;
    if (self->parent->owner->GetChildRecord(&fromOwner, self->slot))
        self->record = fromOwner;
    else
        self->record = fallback;
    if (self->attached)
        self->record = self->LocalRecord();
}
