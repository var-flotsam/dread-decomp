// In unit 2567 of tools/tu_map.py (the minimap's items): appends an icon's quad to the four draw lists: two
// triangles' indices, four corners around `pos` (scaled by `size`, offset by the icon's pivot, rotated by
// `angle`), the colour and the icon's cell of the atlas.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <utility>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkDashMesh.h"
#include "game/UnkMinimapDraw.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkMinimapIconDef;

// What this function reads of an icon definition: its kind, its cell in the atlas (8 rows of 16
// columns) and its pivot.
struct UnkMinimapIconView_leb9b90 {
    CStrId kind;
    u32 row;     // 0x8
    u32 column;  // 0xc
    u8 pad_0x10[0x98];
    UnkMinimapVec2 pivot;  // 0xa8
};
static_assert(__builtin_offsetof(UnkMinimapIconView_leb9b90, pivot) == 0xa8, "layout");

extern CStrId g_unk_71727c8070;

// Appends a copy of `value`, growing as CRntVector::PushBackCopy does (including its hang).
template <class T>
inline void Append(CRntVector<T>* array, const T& value) {
    u32 n = array->count;
    u32 capacity = array->capacity;
    u32 grown = capacity;
    if (capacity <= n && array->step != 0)
        grown = (n / array->step + 1) * array->step;
    if ((s32)n >= (s32)grown)
        for (;;) {
        }
    array->Reserve(grown);
    new (&array->data[array->count]) T(value);
    ++array->count;
}

// Appends the vertex (x, y) away from `pos`.
inline void AddIconCorner(CRntVector<UnkMeshVertex>* positions, const UnkMinimapVec3& pos, f32 x, f32 y) {
    UnkMeshVertex vertex(x + pos.x, y + pos.y, 0.0f + pos.z);
    fn_7100149810(positions, &vertex);
}

void fn_7100eb9b90(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1,
                   UnkMinimapDrawList* lists2, const UnkMinimapIconDef* icon, UnkMinimapVec3 pos,
                   f32 size, UnkMinimapColor color, f32 angle, bool flip_u, bool flipped) {
    auto* positions = reinterpret_cast<CRntVector<UnkMeshVertex>*>(lists0);
    auto* indices = reinterpret_cast<CRntVector<u16>*>(lists3);
    auto* colors = reinterpret_cast<CRntVector<UnkMinimapColor>*>(lists1);
    auto* uvs = reinterpret_cast<CRntVector<UnkMinimapVec2>*>(lists2);
    const auto* view = reinterpret_cast<const UnkMinimapIconView_leb9b90*>(icon);

    u16 first = positions->count;
    indices->PushBackCopy(first);
    indices->PushBackCopy(first + 3);
    indices->PushBackCopy(first + 1);
    indices->PushBackCopy(first + 1);
    indices->PushBackCopy(first + 3);
    indices->PushBackCopy(first + 2);

    UnkMinimapVec2 pivot(view->pivot.x, view->pivot.y);
    if (flipped)
        pivot.y = -pivot.y;
    f32 center_x = pivot.x * size;
    f32 left = center_x - size;
    f32 right = center_x + size;
    f32 center_y = pivot.y * size;
    f32 top = center_y + size;
    f32 bottom = center_y - size;

    f32 y0 = top, x0 = left;
    f32 y1 = top, x1 = right;
    f32 y3 = bottom, x3 = left;
    f32 y2 = bottom, x2 = right;
    if (angle != 0.0f) {
        f32 s = sinf(angle);
        f32 c = cosf(angle);
        x0 = left * c - top * s;
        y0 = left * s + top * c;
        x1 = right * c - top * s;
        y1 = right * s + top * c;
        x3 = left * c - bottom * s;
        y3 = left * s + bottom * c;
        x2 = right * c - bottom * s;
        y2 = right * s + bottom * c;
    }
    AddIconCorner(positions, pos, x0, y0);
    AddIconCorner(positions, pos, x1, y1);
    AddIconCorner(positions, pos, x2, y2);
    AddIconCorner(positions, pos, x3, y3);

    Append(colors, color);
    Append(colors, color);
    Append(colors, color);
    Append(colors, color);

    f32 v0 = (f32)view->row * 0.125f;
    f32 u0 = (f32)view->column * 0.0625f;
    f32 u1 = u0 + 0.0625f;
    f32 v1 = v0 + 0.125f;
    UnkMinimapVec2 top_left(u0, v0);
    UnkMinimapVec2 top_right(u1, v0);
    UnkMinimapVec2 bottom_right(u1, v1);
    UnkMinimapVec2 bottom_left(u0, v1);
    // Inset the cell vertically, except for two kinds of icon.
    bool inset = view->kind.data != g_unk_71727c8390.data && view->kind.data != g_unk_71727c8070.data;
    if (inset) {
        top_left.y += 0.0025f;
        top_right.y += 0.0025f;
        bottom_right.y -= 0.0025f;
        bottom_left.y -= 0.0025f;
    }
    if (flip_u) {
        std::swap(top_left, top_right);
        std::swap(bottom_left, bottom_right);
    }
    if (flipped) {
        std::swap(top_left, bottom_left);
        std::swap(top_right, bottom_right);
    }
    Append(uvs, top_left);
    Append(uvs, top_right);
    Append(uvs, bottom_right);
    Append(uvs, bottom_left);
}
