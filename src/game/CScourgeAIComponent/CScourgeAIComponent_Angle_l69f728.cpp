// CScourgeAIComponent's unit (tools/tu_map.py): finds the target point (fn_710069f92c) and writes its
// distance from a position and its signed angle in degrees from an axis (signed by a second axis,
// clamped to a half turn).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector3D;

struct UnkScourgeAI_b66a4;
struct UnkScourgeAI_710069f92c;

struct UnkScourgeAimDefaults_l69f728 {
    f32 angle;
    f32 distance;
};

struct UnkScourgeAI_l69f728 {
    u8 pad_0x0[0x14740];
    UnkScourgeAimDefaults_l69f728 aimDefaults;  // 0x14740
};

bool fn_710069f92c(UnkScourgeAI_710069f92c* self, base::math::CVector3D* out);

static inline f32 LengthSq_l69f728(const CVector3D& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

bool fn_710069f728(UnkScourgeAI_b66a4* self, const CVector3D* pos, const CVector3D* axisA, const CVector3D* axisB,
                   void* a, void* b) {
    UnkScourgeAI_l69f728* ai = reinterpret_cast<UnkScourgeAI_l69f728*>(self);
    f32* angleOut = static_cast<f32*>(a);
    f32* distOut = static_cast<f32*>(b);
    const UnkScourgeAimDefaults_l69f728& defaults = ai->aimDefaults;
    *angleOut = defaults.angle;
    *distOut = defaults.distance;

    CVector3D target;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    if (!fn_710069f92c(reinterpret_cast<UnkScourgeAI_710069f92c*>(self), &target))
        return false;

    CVector3D d;
    d.x = target.x - pos->x;
    d.y = target.y - pos->y;
    d.z = target.z - pos->z;
    *distOut = sqrtf(LengthSq_l69f728(d));

    f32 dot = d.x * axisA->x + d.y * axisA->y + d.z * axisA->z;
    f32 cosine = dot / (sqrtf(LengthSq_l69f728(d)) * sqrtf(axisA->x * axisA->x + axisA->y * axisA->y + axisA->z * axisA->z));
    f32 angle;
    if (cosine >= 1.0f)
        angle = 0.0f;
    else if (cosine <= -1.0f)
        angle = 180.0f;
    else
        angle = acosf(cosine) * 57.29578f;
    *angleOut = angle;

    if (d.x * axisB->x + d.y * axisB->y + d.z * axisB->z < 0.0f) {
        angle = -angle;
        *angleOut = angle;
    }
    if (!(angle >= -180.0f && angle <= 180.0f))
        *angleOut = !(angle <= -180.0f) ? (!(angle >= 180.0f) ? angle : 180.0f) : -180.0f;
    return true;
}
