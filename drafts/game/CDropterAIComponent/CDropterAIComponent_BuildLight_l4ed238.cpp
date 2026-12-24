// CDropterAIComponent's unit (tools/tu_map.py unit 780): rebuilds the area the Dropter lights. Casts two half
// circles around the owner into the area's outline, then fans triangles from the owner to each side of it and hands
// the mesh to the two scene objects that draw it. Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU109.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::global::CRntVector;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkDropterAI_l4ecb8c;
struct UnkPathOwner_b0255;

void fn_7100c66b50(UnkPathOwner_b0255* self, UnkPathOwner_b0255* other);
void fn_7100c66c60(f32 startAngle, f32 step, f32 radius, f32 offset, const Vector3* center,
                   const Vector3* axisA, const Vector3* axisB, u32 flags, UnkTileOutlines* out, u32 count);
void fn_7100d62cf4(void* self, void* other);  // The shape's assignment.

// One closed or open line of points in a shape.
struct UnkDropterOutline_l4ed238 {
    Vector3* points;
    u32 count;  // 0x8
    u8 pad_0xc[0x20];
    bool closed;  // 0x2c

    // How many points end a side: one fewer than there are when the line is open.
    u32 SideCount() const {
        bool open = !closed;
        u32 n = count;
        return n - (n != 0 && open);
    }
};

// A CPolygonCollectionShape; its pool of outlines is at +0xa8.
struct UnkDropterShape_l4ed238 {
    void* vtable;
    u64 pad_0x8[35];

    UnkDropterShape_l4ed238() { fn_7100d62b04(this); }
    ~UnkDropterShape_l4ed238() { fn_7100d62bd8(this); }
};
static_assert(sizeof(UnkDropterShape_l4ed238) == 0x120, "layout");

// Adds to `shape` the half circle around `center` that starts at `angle`, a hundred rays long.
static inline void CastHalfCircle_l4ed238(void* shape, f32 angle, f32 radius, Vector3 center, Vector3 right,
                                          Vector3 up) {
    fn_7100c66c60(angle, 3.1415927f / 100.0f, radius, 0.0f, &center, &right, &up, 0x80409,
                  static_cast<UnkTileOutlines*>(shape), 100);
}

struct UnkDropterParams_l4ed238 {
    u8 pad_0x0[0x524];
    f32 light_radius;  // 0x524
};

struct UnkDropterOwner_l4ed238 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkDropterBlock_l4ed238 {
    UnkDropterParams_l4ed238* params;
    u8 pad_0x8[0x130];
    UnkSceneObject* objects[2];  // 0x138: what draws the light
    u8 pad_0x148[0x8];
    u32 layers[2];  // 0x150: the layer each object shows, one of two
};
static_assert(__builtin_offsetof(UnkDropterBlock_l4ed238, layers) == 0x150, "layout");

struct UnkDropterAI_l4ed238 {
    u8 pad_0x0[0x30];
    UnkDropterOwner_l4ed238* owner;  // 0x30
    u8 pad_0x38[0x14738 - 0x38];
    UnkDropterParams_l4ed238* params;  // 0x14738
    u8 light_shape[0xa8];              // 0x14740: the lit area, an UnkDropterShape_l4ed238
    u8 light_outlines[0x78];           // 0x147e8: its pool of outlines

    // The block of the Dropter's own data, which starts at its parameters.
    UnkDropterBlock_l4ed238* Block() { return reinterpret_cast<UnkDropterBlock_l4ed238*>(&params); }
};
static_assert(__builtin_offsetof(UnkDropterAI_l4ed238, params) == 0x14738, "layout");
static_assert(__builtin_offsetof(UnkDropterAI_l4ed238, light_outlines) == 0x147e8, "layout");

template <class T>
static inline UnkSceneSpan Span_l4ed238(const CRntVector<T>& list) {
    return UnkSceneSpan{list.data, list.count};
}

void fn_71004ed238(UnkDropterAI_l4ecb8c* ai) {
    UnkDropterAI_l4ed238* self = reinterpret_cast<UnkDropterAI_l4ed238*>(ai);
    UnkDropterBlock_l4ed238* block = self->Block();
    f32 radius = block->params->light_radius;
    Vector3 position = self->owner->xform.GetTranslation();

    {
        UnkDropterShape_l4ed238 empty;
        fn_7100d62cf4(self->light_shape, &empty);
    }
    UnkPool_0x48* outlines = reinterpret_cast<UnkPool_0x48*>(self->light_outlines);
    CastHalfCircle_l4ed238(self->light_shape, -1.5707964f, radius, self->owner->xform.GetTranslation(),
                           Vector3(1.0f, 0.0f, 0.0f), Vector3(-0.0f, -1.0f, -0.0f));
    UnkDropterOutline_l4ed238* outline =
        reinterpret_cast<UnkDropterOutline_l4ed238*>(ResolveHandleToPoolSlot(outlines, 0));
    UnkDropterShape_l4ed238 other_half;
    CastHalfCircle_l4ed238(&other_half, 1.5707964f, radius, self->owner->xform.GetTranslation(),
                           Vector3(-1.0f, -0.0f, -0.0f), Vector3(0.0f, 1.0f, 0.0f));
    fn_7100c66b50(reinterpret_cast<UnkPathOwner_b0255*>(self->light_shape),
                  reinterpret_cast<UnkPathOwner_b0255*>(&other_half));

    CRntVector<Vector3> points(0xf);
    const UnkDropterOwner_l4ed238* owner = self->owner;
    UnkVector4D center(owner->xform.m[0][3], owner->xform.m[1][3], owner->xform.m[2][3], 1.0f);
    for (u32 i = 1; i < outline->SideCount(); ++i) {
        points.PushBackCopy(position);
        points.PushBackCopy(Vector3(outline->points[i - 1].x, outline->points[i - 1].y, 0.0f));
        points.PushBackCopy(Vector3(outline->points[i].x, outline->points[i].y, 0.0f));
    }

    CRntVector<u16> indices(0xf);
    CRntVector<UnkVector4D> centers(0xf);
    indices.Reserve(points.count);
    centers.Reserve(points.count);
    for (u32 i = 0; i < points.count; ++i) {
        indices.GrowAt(i) = i;
        fn_710007b518(fn_7100149230(&centers, i), &center);
    }

    for (u32 i = 0; i < 2; ++i) {
        fn_71001be430(block->objects[i]->field_0x130, 0, false);
        fn_71001be430(block->objects[i]->field_0x130, 1, false);
        block->layers[i] = block->layers[i] == 0;
        fn_7100148148(block->objects[i], block->layers[i], Span_l4ed238(points), Span_l4ed238(centers));
        fn_7100148178(block->objects[i], block->layers[i], Span_l4ed238(indices), 1);
        fn_71001be430(block->objects[i]->field_0x130, block->layers[i], true);
        fn_7100149490(block->objects[i], true);
    }

    centers.Free();
    indices.Free();
    points.Free();
}
