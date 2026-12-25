// Unit 2550: takes the next marker from one of the two pools, places it facing a direction with a scale and
// a roll, sizes it and sets its two colours.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkTU220.h"
#include "game/UnkTU2550.h"
#include "game/UnkTU274.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector4D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkModel_dde3e4 {
    u8 pad_0x0[0x78];
    UnkMaterial_dde21c* field_0x78;
    f32 field_0x80;
    f32 field_0x84;
    u8 pad_0x88;
    bool field_0x89;
};

struct UnkMarker_dde3e4 {
    u8 pad_0x0[0x18];
    u8 field_0x18[0x110];
    UnkModel_dde3e4* field_0x128;
};
static_assert(__builtin_offsetof(UnkMarker_dde3e4, field_0x128) == 0x128, "layout");

struct UnkMarkerPools_dde3e4 {
    UnkMarker_dde3e4* pools[2][20];  // 0x0
    u32 next[2];                     // 0x140
};

struct UnkMarkerDesc_dde3e4 {
    u32 pool;                 // 0x0
    Vector3 position;         // 0x4
    Vector3 direction;        // 0x10
    Vector3 scale;            // 0x1c
    CVector4D color0;         // 0x28
    CVector4D color1;         // 0x38
    f32 roll;               // 0x48
    f32 size;                 // 0x4c
};


// Sets one of the marker's colours, with its alpha cleared.
inline void SetColor(UnkMarker_dde3e4* marker, u32 index, const CVector4D& rgb) {
    CVector4D color = rgb;
    color.w = 0.0f;
    fn_710019a3d8(marker->field_0x128->field_0x78, index, &color);
}

// The pools and the shard in this function's views.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkMarker_dde3e4* fn_7100dde3e4(UnkGameObject_0x150* object, const UnkIceShard_ovb0122* shard) {
    UnkMarkerPools_dde3e4* self = reinterpret_cast<UnkMarkerPools_dde3e4*>(object);
    const UnkMarkerDesc_dde3e4* desc = reinterpret_cast<const UnkMarkerDesc_dde3e4*>(shard);
    Matrix44 scale = fn_7100079138(desc->scale.x, desc->scale.y, desc->scale.z);

    Vector3 forward = desc->direction;
    Vector3 side(forward.y * -1.0f - forward.z * 0.0f, forward.z * 0.0f - forward.x * -1.0f,
                 forward.x * 0.0f - forward.y * 0.0f);
    Vector3 up(forward.y * side.z - forward.z * side.y, forward.z * side.x - forward.x * side.z,
               forward.x * side.y - forward.y * side.x);
    Vector3 position = desc->position;

    Matrix44 roll = MakeRotationMatrixZ(desc->roll);
    Matrix44 basis;
    fn_71000769f0(&basis, &side, &up, &forward, &position);
    Matrix44 transform = fn_71000127c8(fn_71000127c8(basis, roll), scale);

    UnkMarker_dde3e4* marker = self->pools[desc->pool][self->next[desc->pool]++];
    if (self->next[desc->pool] >= 20)
        self->next[desc->pool] = 0;

    UnkToggle* toggle = reinterpret_cast<UnkToggle*>(marker->field_0x18);
    fn_71001f4c94(toggle, true);
    fn_71001f4338(toggle, true);
    // The same node, as a transform node.
    fn_71001f4a60(reinterpret_cast<UnkXformNode*>(toggle), &transform);

    marker->field_0x128->field_0x89 = true;
    f32 size = desc->size > 0.0f ? desc->size : 2.0f;
    UnkModel_dde3e4* model = marker->field_0x128;
    model->field_0x84 = size;
    model->field_0x80 = size;

    SetColor(marker, 0, desc->color0);
    SetColor(marker, 1, desc->color1);
    return marker;
}
