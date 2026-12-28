// UnkTU811 (CEmmyAIComponent's unit): draws the E.M.M.I.'s fading diamond marker. Advances its timer up to two
// seconds, builds the diamond's points, colours and triangles for the draw layer not in use, places it 20 units
// below its position, scales it in and switches it on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "types.h"

using base::global::CRntVector;
using base::math::UnkVector4D;
using base::math::Vector3;

void fn_7100149488(UnkSceneObject* object, const base::math::Vector3* scale);
f32 fn_7100076840(f32 t);

struct UnkEmmyMarker_l543148 {
    UnkSceneObject* object;  // 0x0
    f32 time;                // 0x8
    Vector3 position;        // 0xc
};

struct UnkEmmyAI_l543148 {
    u8 pad_0x0[0x14bf0];
    UnkEmmyMarker_l543148 marker;  // 0x14bf0
    u8 pad_0x14c08[0x2a6b4 - 0x14c08];
    u32 markerLayer;  // 0x2a6b4, the draw layer in use
};
static_assert(__builtin_offsetof(UnkEmmyAI_l543148, markerLayer) == 0x2a6b4, "UnkEmmyAI_l543148 layout");

// The marker's four points.
struct UnkMarkerPoints_l543148 : base::UnkCountedArray<Vector3, 4> {
    UnkMarkerPoints_l543148(const Vector3& a, const Vector3& b, const Vector3& c, const Vector3& d) {
        count = 0;
        Push(a);
        Push(b);
        Push(c);
        Push(d);
    }

    void Push(const Vector3& point) {
        new (end()) Vector3(point);
        ++count;
    }
};

static inline f32 Clamp01(f32 value) {
    return !(value <= 0.0f) ? (!(value >= 1.0f) ? value : 1.0f) : 0.0f;
}

static inline Vector3 operator+(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline Vector3 Uniform(f32 value) {
    return Vector3(value, value, value);
}

static inline const Vector3* Addr(const Vector3& v) {
    return &v;
}

void fn_7100543148(UnkEmmyAI_l543148* self, f32 dt) {
    UnkEmmyMarker_l543148& marker = self->marker;
    fn_71001be430(marker.object->field_0x130, 0, false);
    fn_71001be430(marker.object->field_0x130, 1, false);
    fn_7100149490(marker.object, false);
    if (!(marker.time < 2.0f))
        return;

    f32 time = marker.time + dt;
    marker.time = !(time >= 2.0f) ? time : 2.0f;
    base::math::CVector4D color = {1.0f, 1.0f, 0.0f,
                                   fn_7100076840(1.0f - Clamp01((marker.time - 0.1f) / 1.9f)) * 0.75f};
    UnkMarkerPoints_l543148 points(Vector3(0.0f, 50.0f, 0.0f), Vector3(50.0f, 0.0f, 0.0f),
                                   Vector3(0.0f, -50.0f, 0.0f), Vector3(-50.0f, 0.0f, 0.0f));

    base::IAllocator* allocator = GetDefaultAllocator();
    CRntVector<UnkVector4D> colors(0xf);
    colors.Reserve(4);
    for (u32 i = 0; i < 4; ++i)
        fn_710007b518(fn_7100149230(&colors, i), &color);
    // The diamond as two triangles around its first point.
    u16* indices = static_cast<u16*>(allocator->Allocate(6 * sizeof(u16), 8, 0xf));
    indices[0] = 0;
    indices[1] = 1;
    indices[2] = 2;
    indices[3] = 0;
    indices[4] = 2;
    const u32 pointCount = points.count;
    indices[5] = 3;

    fn_71001be430(marker.object->field_0x130, 0, false);
    fn_71001be430(marker.object->field_0x130, 1, false);
    self->markerLayer = self->markerLayer == 0;
    fn_7100148148(marker.object, self->markerLayer, UnkSceneSpan{points.begin(), pointCount},
                  UnkSceneSpan{colors.data, colors.count});
    fn_7100148178(marker.object, self->markerLayer, UnkSceneSpan{indices, 6}, 1);

    fn_7100149460(marker.object, Addr(marker.position + Vector3(0.0f, -20.0f, 0.0f)));
    fn_7100149488(marker.object, Addr(Uniform(fn_7100076840(Clamp01(marker.time / 0.1f)) + 0.5f)));
    fn_71001be430(marker.object->field_0x130, self->markerLayer, true);
    fn_7100149490(marker.object, true);

    colors.Free();
    allocator->Free(indices);
}
