// Unit 2567 (the minimap's meshes): adds a rectangle to three draw lists: its four corners to the vertices, its
// indices (two triangles when filled, else the four edges as lines) and its colour once per corner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkDashMesh.h"
#include "game/UnkMinimapDraw.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;

// CRntVector's PushBackCopy, declared inline here: the original has it inlined at each call.
template <class T>
inline void PushCopy_leb8cf0(CRntVector<T>* list, const T& value) {
    u32 n = list->count;
    u32 old_capacity = list->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list->step != 0)
        new_capacity = list->GrownCapacity(n);
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    list->Reserve(new_capacity);
    n = list->count;
    new (&list->data[n]) T(value);
    ++list->count;
}

// CRntVector's PushBack, except that the count is read again after the grown array is set.
inline void PushIndex_leb8cf0(CRntVector<u16>* list, const u16& value) {
    u32 n = list->count;
    u32 old_capacity = list->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list->step != 0)
        new_capacity = list->GrownCapacity(n);
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    u16* p;
    if (old_capacity < new_capacity) {
        p = static_cast<u16*>(list->allocator->Allocate((u64)new_capacity * sizeof(u16), 8, list->flags));
        if (list->data) {
            __builtin_memcpy(p, list->data, (u64)list->count * sizeof(u16));
            list->allocator->Free(list->data);
        }
        list->data = p;
        list->capacity = new_capacity;
        n = list->count;
    } else {
        p = list->data;
    }
    p[n] = value;
    ++list->count;
}

// The centre plus an offset.
static inline UnkMeshVertex Offset(const UnkMeshVertex& center, f32 dx, f32 dy, f32 dz) {
    return UnkMeshVertex(center.x + dx, center.y + dy, center.z + dz);
}

// `shape` is min x, min y, max x, max y; `size` is the corners' z.
void fn_7100eb8cf0(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1,
                   const void* shape, UnkMinimapColor color, bool filled, f32 size) {
    auto* vertices = reinterpret_cast<CRntVector<UnkMeshVertex>*>(lists0);
    auto* indices = reinterpret_cast<CRntVector<u16>*>(lists3);
    auto* colors = reinterpret_cast<CRntVector<UnkMinimapColor>*>(lists1);
    const f32* rect = static_cast<const f32*>(shape);
    const f32 left = rect[0];
    const f32 bottom = rect[1];
    const f32 top = rect[3];
    const f32 right = rect[2];
    const CVector2D low = {left, bottom};
    const CVector2D high = {right, top};

    const u16 base = vertices->count;
    PushIndex_leb8cf0(indices, base);
    if (filled) {
        // Two triangles.
        PushIndex_leb8cf0(indices, base + 3);
        PushIndex_leb8cf0(indices, base + 1);
        PushIndex_leb8cf0(indices, base + 1);
        PushIndex_leb8cf0(indices, base + 3);
        PushIndex_leb8cf0(indices, base + 2);
    } else {
        // The four edges as lines.
        PushIndex_leb8cf0(indices, base + 1);
        PushIndex_leb8cf0(indices, base + 1);
        PushIndex_leb8cf0(indices, base + 2);
        PushIndex_leb8cf0(indices, base + 2);
        PushIndex_leb8cf0(indices, base + 3);
        PushIndex_leb8cf0(indices, base + 3);
        PushIndex_leb8cf0(indices, base);
    }

    const CVector2D middle = (low + high) * 0.5f;
    const CVector2D half = (high - low) * 0.5f;
    const UnkMeshVertex center(middle.x, middle.y, size);
    UnkMeshVertex v = Offset(center, -half.x, half.y, 0.0f);
    fn_7100149810(vertices, &v);
    v = Offset(center, half.x, half.y, 0.0f);
    fn_7100149810(vertices, &v);
    v = Offset(center, half.x, -half.y, 0.0f);
    fn_7100149810(vertices, &v);
    v = Offset(center, -half.x, -half.y, 0.0f);
    fn_7100149810(vertices, &v);

    PushCopy_leb8cf0(colors, color);
    PushCopy_leb8cf0(colors, color);
    PushCopy_leb8cf0(colors, color);
    PushCopy_leb8cf0(colors, color);
}
