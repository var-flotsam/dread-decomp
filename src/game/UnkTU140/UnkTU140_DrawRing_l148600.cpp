// Unit 140: builds a flat ring centred on the origin, a pair of vertices (one on each radius, each with its
// colour) for every segment and two triangles between neighbouring pairs, and hands it to the object's
// renderer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTrailColor_ovb0137.h"
#include "types.h"

using base::math::Vector3;

struct UnkVec3_148190 {
    f32 x;
    f32 y;
    f32 z;
};

template <typename T>
struct UnkSpan_148190 {
    UnkSpan_148190(const T* data_, u64 count_) : data(data_), count(count_) {}

    const T* data;
    u64 count;
};

bool fn_71001be46c(UnkSceneObjectSub* renderer, u32 kind, u32 primitive,
                   UnkSpan_148190<UnkVec3_148190>* vertices,
                   UnkSpan_148190<UnkTrailColor_ovb0137>* colors, UnkSpan_148190<u8>* indices);

// Passed by value but in memory, so its copy constructor is user-provided.
struct UnkColor_710050f26c {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    UnkColor_710050f26c(const UnkColor_710050f26c& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
};

// A local array, freed when it goes out of scope.
template <class T>
struct UnkLocalVector_l148600 : base::global::CRntVector<T> {
    UnkLocalVector_l148600() : base::global::CRntVector<T>(0xf) {}
    ~UnkLocalVector_l148600() { this->Free(); }
};

// CRntVector's PushBackCopy, with the endless loop for a list that can't grow as the other branch of the room test.
template <class T>
inline void PushCopy_l148600(base::global::CRntVector<T>* list, const typename base::global::CRntVector<T>::value_type& value) {
    const u32 n = list->count;
    u32 new_capacity = list->capacity;
    if (new_capacity <= n && list->step != 0)
        new_capacity = list->GrownCapacity(n);
    if ((s32)n < (s32)new_capacity) {
        list->Reserve(new_capacity);
    } else {
        for (;;) {
        }
    }
    new (&list->data[list->count]) T(value);
    ++list->count;
}

bool fn_7100148600(UnkSceneObject* self, u32 kind, f32 first_radius, f32 second_radius, u16 segments,
                   UnkColor_710050f26c first_color, UnkColor_710050f26c second_color) {
    if (first_radius <= 0.0f || second_radius <= 0.0f || segments < 2)
        return false;

    UnkLocalVector_l148600<Vector3> vertices;
    UnkLocalVector_l148600<UnkColor_710050f26c> colors;
    vertices.Reserve(segments * 2);
    colors.Reserve(segments * 2);
    f32 step = 6.283185307179586 / segments;
    for (u16 i = 0; i <= segments; ++i) {
        f32 angle = step * i;
        f32 x = sinf(angle);
        f32 y = cosf(angle);
        Vector3 position(x * first_radius, y * first_radius, 0.0f);
        PushCopy_l148600(&vertices, position);
        PushCopy_l148600(&colors, first_color);
        position.x = x * second_radius;
        position.y = y * second_radius;
        PushCopy_l148600(&vertices, position);
        PushCopy_l148600(&colors, second_color);
    }

    UnkLocalVector_l148600<u16> indices;
    indices.Reserve(segments * 6);
    for (u16 i = 0; i < segments; ++i) {
        indices.PushBack(i * 2);
        indices.PushBack(i * 2 + 1);
        s32 next = (i + 1) % segments;
        indices.PushBack(next * 2 + 1);
        indices.PushBack(next * 2 + 1);
        indices.PushBack(next * 2);
        indices.PushBack(i * 2);
    }

    UnkSpan_148190<UnkVec3_148190> vertex_span(reinterpret_cast<UnkVec3_148190*>(vertices.data), vertices.count);
    UnkSpan_148190<UnkTrailColor_ovb0137> color_span(reinterpret_cast<UnkTrailColor_ovb0137*>(colors.data),
                                                     colors.count);
    UnkSpan_148190<u8> index_span(reinterpret_cast<u8*>(indices.data), indices.count);
    return fn_71001be46c(self->field_0x130, kind, 1, &vertex_span, &color_span, &index_span);
}
