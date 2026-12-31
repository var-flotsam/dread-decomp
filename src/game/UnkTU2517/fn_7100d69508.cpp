// Unit 2517 of tools/tu_map.py (a 2D segment collision shape): a clone: a new 0xc0-byte shape (operator new,
// fn_7100083b60) built by the shape base constructor from the source's transform (fn_7100d6c034, from +0x8),
// the class's vtable, an empty segment (+0xa8, its length unset) assigned the source's (fn_7100125b44) and a
// cleared flag (+0xbc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/logic/collision/CShape.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// The segment as the shape keeps it: its two points and the cached length (-1 until computed).
struct UnkShapeSegment_ld69508 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkShapeSegment_ld69508() : start{0.0f, 0.0f}, end{0.0f, 0.0f}, length(-1.0f) {}
    UnkShapeSegment_ld69508& operator=(const UnkShapeSegment_ld69508& other) {
        fn_7100125b44(reinterpret_cast<UnkSegment2D*>(this), reinterpret_cast<const UnkSegment2D*>(&other));
        return *this;
    }
};

struct UnkSegmentShape_ld69508 {  // vtable g_unk_7101aa8ce0
    virtual void vf_0x0();

    // The shape base (its transform) is built already.
    explicit UnkSegmentShape_ld69508(const UnkShapeSegment_ld69508& source_segment) {
        segment = source_segment;
        field_0xbc = false;
    }

    u8 transform[0xa0];               // 0x8
    UnkShapeSegment_ld69508 segment;  // 0xa8
    bool field_0xbc;
};
static_assert(__builtin_offsetof(UnkSegmentShape_ld69508, field_0xbc) == 0xbc, "layout");

UnkSegmentShape_ld69508* fn_7100d69508(const UnkSegmentShape_ld69508* other) {
    void* self = __builtin_operator_new(sizeof(UnkSegmentShape_ld69508));
    const u8* transform = other->transform;
    const UnkShapeSegment_ld69508& segment = other->segment;
    fn_7100d6c034(static_cast<UnkShape2D_b46a3*>(self), transform);
    return new (self) UnkSegmentShape_ld69508(segment);
}
