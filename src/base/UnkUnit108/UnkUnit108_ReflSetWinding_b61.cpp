// Unit 108 (tools/tu_map.py, no name hint): a reflected function's invoker (fn_710011e40c) that sets
// a polygon's winding from a bool argument (state at +0x40: 1 one way, 2 the other). When the state
// changes and the polygon is flagged at +0x2c, the signed area of its 12-byte points (x at +0, y at
// +4) decides whether they are reversed first (fn_7100118c78). Answers the empty status {0, 0, 2, 1}.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU108.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkPoint_b61 {
    float x;
    float y;
    float z;
};

struct UnkPolygon_b61 {
    UnkPoint_b61* points;
    u32 count;
    u8 pad_0xc[0x20];
    bool field_0x2c;
    u8 pad_0x2d[0x13];
    u32 winding;  // 0x40

    float SignedArea() const {
        float area = 0.0f;
        for (u32 i = 0; i < count; ++i) {
            u32 j = i < count - 1 ? i + 1 : 0;
            UnkPoint_b61 p = points[i];
            UnkPoint_b61 q = points[j];
            area += (q.x - p.x) * 0.5f * (p.y + q.y);
        }
        return area;
    }
};

static inline void* ArgPtr_b61(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_710011e40c(void* data, void* object, base::reflection::FunctionArguments* args) {
    UnkReflValue* a = args->values;
    auto* self = static_cast<UnkPolygon_b61*>(static_cast<base::reflection::UnkReflTypedPtr*>(object)->ptr);
    u8 ccw = *static_cast<const u8*>(ArgPtr_b61(&a[0]));
    if (ccw ? self->winding != 2 : self->winding != 1) {
        if (self->field_0x2c) {
            if ((ccw != 0) != (self->SignedArea() >= 0.0f))
                ReversePolygonVertexXYOrder(self);
        }
        self->winding = ccw ? 2 : 1;
    }
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
