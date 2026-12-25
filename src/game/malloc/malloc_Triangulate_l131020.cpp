// Unit 110 (2D geometry): triangulates every polygon of a list (fn_7100131370) and appends the
// vertices and the triangle indices, rebased onto the vertices already there, to two arrays.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// The caller's view of the vertex array (src/game/UnkTU2563/UnkTU2563_Records_ovb0223.cpp).
struct UnkBoundsRec_b0223 {
    CVector3D* points;  // 0x0
    u32 count;          // 0x8
    u8 unk_0xc[0x1c];
    u8 field_0x28[0x28];
    CVector2D min;  // 0x50
    CVector2D max;  // 0x58
};

// A polygon of the list (0x48 bytes).
struct UnkPolygonShape {
    u8 pad_0x0[0x48];
};

// Triangulates one polygon into a vertex array and a u16 index array.
void fn_7100131370(const UnkPolygonShape* polygon, CRntVector<Vector3>* vertices, CRntVector<u16>* indices,
                   bool flag);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100131020(void* shape, UnkBoundsRec_b0223* rec, void* v, bool flag) {
    CRntVector<UnkPolygonShape>* polygons = static_cast<CRntVector<UnkPolygonShape>*>(shape);
    CRntVector<Vector3>* vertices = reinterpret_cast<CRntVector<Vector3>*>(rec);
    CRntVector<u16>* indices = static_cast<CRntVector<u16>*>(v);

    CRntVector<Vector3> polygonVertices(0xf);
    CRntVector<u16> polygonIndices(0xf);
    if (polygons->count != 0) {
        u16 base = vertices->count;
        const UnkPolygonShape* end = polygons->data + polygons->count;
        for (const UnkPolygonShape* polygon = polygons->data; polygon != end; ++polygon) {
            polygonVertices.Clear();
            polygonIndices.Clear();
            fn_7100131370(polygon, &polygonVertices, &polygonIndices, flag);
            for (const Vector3* p = polygonVertices.data, *e = p + polygonVertices.count; p != e; ++p)
                vertices->PushBackCopy(*p);
            for (const u16* p = polygonIndices.data, *e = p + polygonIndices.count; p != e; ++p)
                indices->PushBack((u16)(*p + base));
            base += (u16)polygonVertices.count;
        }
    }
    polygonIndices.Free();
    polygonVertices.Free();
}
