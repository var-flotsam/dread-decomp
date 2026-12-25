// CDropterAIComponent's unit (tools/tu_map.py unit 780): rebuilds a shape around the Dropter from two half
// circles, then fans triangles from the owner's position to each side of its first outline and hands the mesh to two
// scene objects.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    u8 closed;  // 0x2c

    // How many sides there are: one fewer than the points when the line is open.
    u32 SideCount() const { return count - (!closed & (count != 0)); }
};

// A CPolygonCollectionShape; its pool of outlines is at +0xa8.
struct UnkDropterShape_l4ed238 {
    void* vtable;
    u64 pad_0x8[35];

    UnkDropterShape_l4ed238() { fn_7100d62b04(this); }
    ~UnkDropterShape_l4ed238() { fn_7100d62bd8(this); }
};
static_assert(sizeof(UnkDropterShape_l4ed238) == 0x120, "layout");

struct UnkDropterParams_l4ed238 {
    u8 pad_0x0[0x524];
    f32 field_0x524;
};

struct UnkDropterOwner_l4ed238 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkDropterBlock_l4ed238 {
    UnkDropterParams_l4ed238* field_0x0;
    u8 pad_0x8[0x130];
    UnkSceneObject* field_0x138;
    UnkSceneObject* field_0x140;
    u8 pad_0x148[0x8];
    u32 field_0x150;
    u32 field_0x154;
};
static_assert(__builtin_offsetof(UnkDropterBlock_l4ed238, field_0x150) == 0x150, "layout");

struct UnkDropterAI_l4ed238 {
    u8 pad_0x0[0x30];
    UnkDropterOwner_l4ed238* owner;  // 0x30
    u8 pad_0x38[0x14738 - 0x38];
    UnkDropterParams_l4ed238* field_0x14738;
    u8 field_0x14740[0xa8];  // an UnkDropterShape_l4ed238, up to its pool of outlines
    u8 field_0x147e8[0x78];  // the pool

    UnkDropterBlock_l4ed238* Block() { return reinterpret_cast<UnkDropterBlock_l4ed238*>(&field_0x14738); }
};
static_assert(__builtin_offsetof(UnkDropterAI_l4ed238, field_0x14738) == 0x14738, "layout");
static_assert(__builtin_offsetof(UnkDropterAI_l4ed238, field_0x147e8) == 0x147e8, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71004ed238(UnkDropterAI_l4ecb8c* ai) {
    UnkDropterAI_l4ed238* self = reinterpret_cast<UnkDropterAI_l4ed238*>(ai);
    UnkDropterBlock_l4ed238* block = self->Block();
    f32 radius = block->field_0x0->field_0x524;
    Vector3 position = self->owner->xform.GetTranslation();

    {
        UnkDropterShape_l4ed238 empty;
        fn_7100d62cf4(self->field_0x14740, &empty);
    }
    UnkPool_0x48* outlines = reinterpret_cast<UnkPool_0x48*>(self->field_0x147e8);
    f32 step = 3.1415927f / 100.0f;
    Vector3 center1 = self->owner->xform.GetTranslation();
    Vector3 right1(1.0f, 0.0f, 0.0f);
    Vector3 up1(-0.0f, -1.0f, -0.0f);
    fn_7100c66c60(-1.5707964f, step, radius, 0.0f, &center1, &right1, &up1, 0x80409,
                  reinterpret_cast<UnkTileOutlines*>(self->field_0x14740), 100);
    UnkDropterOutline_l4ed238* outline =
        reinterpret_cast<UnkDropterOutline_l4ed238*>(ResolveHandleToPoolSlot(outlines, 0));
    UnkDropterShape_l4ed238 other_half;
    Vector3 center2 = self->owner->xform.GetTranslation();
    Vector3 right2(-1.0f, -0.0f, -0.0f);
    Vector3 up2(0.0f, 1.0f, 0.0f);
    fn_7100c66c60(1.5707964f, step, radius, 0.0f, &center2, &right2, &up2, 0x80409,
                  reinterpret_cast<UnkTileOutlines*>(&other_half), 100);
    fn_7100c66b50(reinterpret_cast<UnkPathOwner_b0255*>(self->field_0x14740),
                  reinterpret_cast<UnkPathOwner_b0255*>(&other_half));

    CRntVector<Vector3> points(0xf);
    Vector3 owner_position = self->owner->xform.GetTranslation();
    UnkVector4D center(owner_position.x, owner_position.y, owner_position.z, 1.0f);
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

    fn_71001be430(block->field_0x138->field_0x130, 0, false);
    fn_71001be430(block->field_0x138->field_0x130, 1, false);
    block->field_0x150 = block->field_0x150 == 0;
    fn_7100148148(block->field_0x138, block->field_0x150, UnkSceneSpan{points.data, points.count},
                  UnkSceneSpan{centers.data, centers.count});
    fn_7100148178(block->field_0x138, block->field_0x150, UnkSceneSpan{indices.data, indices.count}, 1);
    fn_71001be430(block->field_0x138->field_0x130, block->field_0x150, true);
    fn_7100149490(block->field_0x138, true);

    fn_71001be430(block->field_0x140->field_0x130, 0, false);
    fn_71001be430(block->field_0x140->field_0x130, 1, false);
    block->field_0x154 = block->field_0x154 == 0;
    fn_7100148148(block->field_0x140, block->field_0x154, UnkSceneSpan{points.data, points.count},
                  UnkSceneSpan{centers.data, centers.count});
    fn_7100148178(block->field_0x140, block->field_0x154, UnkSceneSpan{indices.data, indices.count}, 1);
    fn_71001be430(block->field_0x140->field_0x130, block->field_0x154, true);
    fn_7100149490(block->field_0x140, true);

    centers.Free();
    indices.Free();
    points.Free();
}
