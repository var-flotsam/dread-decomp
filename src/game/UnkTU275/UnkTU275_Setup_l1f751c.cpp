// Unit 275: sets up a ribbon trail for a length, a width and a distance between its points: drops the first
// point at the current position and fills both buffers of its model with a strip collapsed onto that point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU275.h"
#include "types.h"

using base::color::CColor4F;
using base::math::UnkVector4D;
using base::math::Vector3;

void fn_71001f751c(UnkMarkerShape_lab8b88* shape, f32 length, f32 width, f32 spacing) {
    UnkTrail275* self = reinterpret_cast<UnkTrail275*>(shape);
    self->max_points = (u32)(length / spacing);
    self->facing = 0.0f;
    self->length = length;
    self->width = width;
    self->spacing = spacing;
    self->travelled = 0.0f;
    self->points.Clear();
    Vector3 position = self->Position();
    self->points.PushBackCopy(UnkTrailPoint275(0.0f, position));

    UnkScopedVector275<Vector3> vertices(self->max_points * 2);
    UnkScopedVector275<UnkVector4D> colors(self->max_points * 2);
    UnkScopedVector275<UnkTexCoord275> texcoords(self->max_points * 2);
    CColor4F blank(0.0f, 1.0f, 1.0f, 1.0f);
    for (u32 i = 0; i < self->max_points; ++i) {
        vertices.PushBackCopy(position);
        vertices.PushBackCopy(position);
        colors.PushBackCopy(fn_7100030878(&blank));
        colors.PushBackCopy(fn_7100030878(&blank));
        texcoords.PushBackCopy(TexCoordOrigin275());
        texcoords.PushBackCopy(TexCoordOrigin275());
    }

    self->layer = 0;
    fn_71001be430(reinterpret_cast<UnkSceneObjectSub*>(self->model), 0, false);
    fn_71001be430(reinterpret_cast<UnkSceneObjectSub*>(self->model), 1, false);
    self->model->state->mode = 4;
    fn_71001bf158(reinterpret_cast<UnkSceneObjectSub*>(self->model), 0, 2, UnkSceneSpan{vertices.data, vertices.count},
                  UnkSceneSpan{colors.data, colors.count}, UnkSceneSpan{texcoords.data, texcoords.count},
                  UnkSceneSpan{nullptr, 0});
    fn_71001bf158(reinterpret_cast<UnkSceneObjectSub*>(self->model), 1, 2, UnkSceneSpan{vertices.data, vertices.count},
                  UnkSceneSpan{colors.data, colors.count}, UnkSceneSpan{texcoords.data, texcoords.count},
                  UnkSceneSpan{nullptr, 0});
}
