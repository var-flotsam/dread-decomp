// Unit 2567 (the minimap's items): appends an icon cut in nine to the minimap's draw lists. Its corners keep
// their size while its edges and its middle stretch to the box.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkDashMesh.h"
#include "game/UnkMinimapDraw.h"
#include "game/UnkMinimapManagerView.h"
#include "types.h"

using base::global::CRntVector;

struct UnkMinimapIconDef;

// The four edges and the middle: quads over the corners' sixteen vertices, four of their indices each.
extern const u16 g_unk_710164be68[5][4] __attribute__((visibility("hidden")));

namespace {

// Where the icon's cell is in the 16 by 8 atlas, and how much of the cell each border takes.
struct IconCell {
    u8 pad_0x0[0x8];
    u32 row;     // 0x8
    u32 column;  // 0xc
    u8 pad_0x10[0xa4];
    f32 border_top;     // 0xb4
    f32 border_bottom;  // 0xb8
    f32 border_left;    // 0xbc
    f32 border_right;   // 0xc0
};
static_assert(__builtin_offsetof(IconCell, border_top) == 0xb4, "IconCell layout");

const f32 kIconSize = 500.0f;
const f32 kCellWidth = 0.0625f;
const f32 kCellHeight = 0.125f;

inline void PushVertex(CRntVector<UnkMeshVertex>* vertices, const UnkMeshVertex& v) {
    fn_7100149810(vertices, &v);
}

// `v` moved by (x, y).
inline UnkMeshVertex Offset(const UnkMinimapVec3& v, f32 x, f32 y) {
    return UnkMeshVertex(v.x + x, v.y + y, v.z + 0.0f);
}

}  // namespace

// CRntVector's PushBackCopy, with the endless loop for a list that can't grow as the other branch of the room test.
template <class T>
inline void PushCopy_lebaaa0(base::global::CRntVector<T>* list, const typename base::global::CRntVector<T>::value_type& value) {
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

void fn_7100ebaaa0(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1,
                   UnkMinimapDrawList* lists2, const UnkMinimapIconDef* icon, UnkMinimapVec3 pos,
                   UnkMinimapVec2 half_size, f32 size, UnkMinimapColor color) {
    CRntVector<UnkMeshVertex>* vertices = reinterpret_cast<CRntVector<UnkMeshVertex>*>(lists0);
    CRntVector<u16>* indices = reinterpret_cast<CRntVector<u16>*>(lists3);
    CRntVector<UnkMinimapColor>* colors = reinterpret_cast<CRntVector<UnkMinimapColor>*>(lists1);
    CRntVector<UnkMinimapVec2>* uvs = reinterpret_cast<CRntVector<UnkMinimapVec2>*>(lists2);
    const IconCell* cell = reinterpret_cast<const IconCell*>(icon);

    f32 scale = size * kIconSize;
    f32 border_top = cell->border_top;
    f32 border_bottom = cell->border_bottom;
    f32 border_left = cell->border_left;
    f32 border_right = cell->border_right;
    f32 inner_x = half_size.x;
    f32 inner_y = half_size.y;
    f32 top = scale * border_top + inner_y;
    f32 bottom = scale * border_bottom + inner_y;
    f32 left = scale * border_left + inner_x;
    f32 right = scale * border_right + inner_x;

    f32 u_left = cell->column * kCellWidth;
    f32 v_top = cell->row * kCellHeight;
    f32 u_right = u_left + kCellWidth;
    f32 v_bottom = v_top + kCellHeight;
    f32 u_inner_left = border_left * kCellWidth + u_left;
    f32 u_inner_right = u_right - border_right * kCellWidth;
    f32 v_inner_top = border_top * kCellHeight + v_top;
    f32 v_inner_bottom = v_bottom - border_bottom * kCellHeight;

    u16 first = (u16)vertices->count;
    // The corners, each from its top left vertex clockwise.
    PushVertex(vertices, Offset(pos, -left, top));
    PushVertex(vertices, Offset(pos, -inner_x, top));
    PushVertex(vertices, Offset(pos, -inner_x, inner_y));
    PushVertex(vertices, Offset(pos, -left, inner_y));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_left, v_top));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_left, v_top));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_left, v_inner_top));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_left, v_inner_top));

    PushVertex(vertices, Offset(pos, inner_x, top));
    PushVertex(vertices, Offset(pos, right, top));
    PushVertex(vertices, Offset(pos, right, inner_y));
    PushVertex(vertices, Offset(pos, inner_x, inner_y));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_right, v_top));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_right, v_top));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_right, v_inner_top));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_right, v_inner_top));

    PushVertex(vertices, Offset(pos, inner_x, -inner_y));
    PushVertex(vertices, Offset(pos, right, -inner_y));
    PushVertex(vertices, Offset(pos, right, -bottom));
    PushVertex(vertices, Offset(pos, inner_x, -bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_right, v_inner_bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_right, v_inner_bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_right, v_bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_right, v_bottom));

    PushVertex(vertices, Offset(pos, -left, -inner_y));
    PushVertex(vertices, Offset(pos, -inner_x, -inner_y));
    PushVertex(vertices, Offset(pos, -inner_x, -bottom));
    PushVertex(vertices, Offset(pos, -left, -bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_left, v_inner_bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_left, v_inner_bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_inner_left, v_bottom));
    PushCopy_lebaaa0(uvs, UnkMinimapVec2(u_left, v_bottom));

    for (u32 i = 0; i < 4; ++i) {
        u32 corner = first + i * 4;
        PushCopy_lebaaa0(indices, corner);
        PushCopy_lebaaa0(indices, corner + 3);
        PushCopy_lebaaa0(indices, corner + 1);
        PushCopy_lebaaa0(indices, corner + 1);
        PushCopy_lebaaa0(indices, corner + 3);
        PushCopy_lebaaa0(indices, corner + 2);
    }
    for (u64 i = 0; i < 5; ++i) {
        const u16* joint = g_unk_710164be68[i];
        PushCopy_lebaaa0(indices, joint[0] + first);
        PushCopy_lebaaa0(indices, joint[3] + first);
        PushCopy_lebaaa0(indices, joint[1] + first);
        PushCopy_lebaaa0(indices, joint[1] + first);
        PushCopy_lebaaa0(indices, joint[3] + first);
        PushCopy_lebaaa0(indices, joint[2] + first);
    }
    for (u32 i = 0; i < 16; ++i)
        PushCopy_lebaaa0(colors, color);
}
