// CObsydomithonAIComponent's unit: rebuilds the outline of what the tail reaches along the component's path.
// Two sampled swings of the tail bone, turned about y and moved to the path's ends, give the outline's points:
// 0 to 90 degrees at the far end, 90 to 270 at the near one, 270 to 360 at the far one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkTU108.h"
#include "game/UnkTU54.h"
#include "game/UnkTileOutline.h"
#include "game/UnkTilePoint.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

// One sample of a swing: the angle and the bone's matrix.
struct UnkSwingSample_l62d098 {
    f32 angle;
    Matrix44 matrix;

    UnkSwingSample_l62d098() : angle(0.0f), matrix() {
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
    }
    UnkSwingSample_l62d098(const UnkSwingSample_l62d098& other) : angle(other.angle) {
        base::math::CopyMatrix(&matrix, other.matrix);
    }
};
static_assert(sizeof(UnkSwingSample_l62d098) == 0x44, "layout");

// Appends a copy of `sample`.
struct UnkAimSamples_b8fb48;
struct UnkAimSample_b8fb48;
void fn_710062fe68(UnkAimSamples_b8fb48* self, const UnkAimSample_b8fb48* sample);

struct UnkSwing_l62d098 : base::global::CRntVector<UnkSwingSample_l62d098> {
    inline UnkSwing_l62d098(const UnkSwing_l62d098& other) : CRntVector(SettingsOf(), other) {
        Reserve(other.capacity);
        if (other.count != 0) {
            const UnkSwingSample_l62d098* last = other.data + other.count;
            for (const UnkSwingSample_l62d098* p = other.data; p != last; ++p)
                fn_710062fe68(reinterpret_cast<UnkAimSamples_b8fb48*>(this),
                              reinterpret_cast<const UnkAimSample_b8fb48*>(p));
        }
    }
    ~UnkSwing_l62d098() { Free(); }
};

// The two sampled swings.
const UnkSwing_l62d098& fn_71006286a8(void* swings);
const UnkSwing_l62d098& fn_71006286b4(void* swings);

// How many samples each step along a swing skips.
extern u32 g_unk_7101a576f0;

struct UnkReachShape_l62d098 {
    u8 pad_0x0[0x98];
    bool field_0x98;  // set once the outlines changed
};

struct UnkObsydomithonAI_l62d098 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x30];
    UnkTilePoint* path;  // 0x68
    u32 path_count;      // 0x70
    u8 pad_0x74[0x20];
    bool path_closed;  // 0x94
    u8 pad_0x95[0x146c8 - 0x95];
    u8 swings[0xa0];  // 0x146c8
    f32 tail_length;  // 0x14768

    // An open path has one segment fewer than points.
    u32 SegmentCount() const { return path_count - (!path_closed && path_count != 0); }
    // Segment `i`: from point i to the next one, the last wrapping round to the first.
    UnkSegment2D Segment(u32 i) const {
        const UnkTilePoint* start = &path[i];
        const UnkTilePoint* end = i + 1 == path_count ? &path[0] : &path[i + 1];
        return UnkSegment2D(*reinterpret_cast<const CVector2D*>(start), *reinterpret_cast<const CVector2D*>(end));
    }
};
static_assert(__builtin_offsetof(UnkObsydomithonAI_l62d098, tail_length) == 0x14768, "layout");

// A copy of `point`, made component by component.
static inline UnkVec2Result Copy(const CVector2D& point) {
    return UnkVec2Result(reinterpret_cast<const UnkVec2Result&>(point));
}

static inline f32 StepHeight(const UnkObsydomithonAI_l62d098* self) {
    return fn_7100977bec(static_cast<UnkFlagged*>(self->owner->field_0x1f8));
}

// Turns `matrix` half round about y.
static inline void TurnRound(Matrix44* matrix) {
    base::math::CopyMatrix(matrix, fn_71000127c8(fn_7100078e54(0.0f, 3.1415927f, 0.0f), *matrix));
}

static inline void MoveBy(Matrix44* matrix, const Vector3& offset) {
    matrix->m[3] = offset.x + matrix->m[3];
    matrix->m[7] = offset.y + matrix->m[7];
    matrix->m[11] = offset.z + matrix->m[11];
}

// The point `length` along the matrix's x axis from its position.
static inline CVector3D GetTip(const Matrix44& matrix, f32 length) {
    CVector3D tip;
    tip.x = matrix.m[3] + length * matrix.m[0];
    tip.y = matrix.m[7] + length * matrix.m[4];
    tip.z = matrix.m[11] + length * matrix.m[8];
    return tip;
}

static inline void AddPoint(UnkTileOutline* outline, UnkTilePoint* point) {
    fn_7100118b94(outline, reinterpret_cast<UnkVec3_71003e6530*>(point));
}

bool fn_710062d098(UnkObsydomithonAI_l62d098* self, UnkTileOutline* outline, UnkReachShape_l62d098* shape) {
    outline->points.Clear();
    outline->field_0x28 = 0.0f;
    outline->field_0x2c = false;
    outline->field_0x2d = true;
    UnkTileOutlines* outlines = reinterpret_cast<UnkTileOutlines*>(shape);
    fn_7100d633ec(outlines);
    if (!self->owner->field_0x1f8 || self->SegmentCount() == 0)
        return false;

    UnkSwing_l62d098 near_swing(fn_71006286a8(self->swings));
    UnkSwing_l62d098 far_swing(fn_71006286b4(self->swings));

    UnkSegment2D first = self->Segment(0);
    UnkSegment2D last = self->Segment(self->SegmentCount() - 1);
    UnkVec2Result near_end = Copy(first.start);
    UnkVec2Result far_end = Copy(last.end);
    near_end.y += StepHeight(self);
    far_end.y += StepHeight(self);

    for (u32 i = 0; i < far_swing.count; i += g_unk_7101a576f0) {
        if (far_swing.data[i].angle >= 0.0f && far_swing.data[i].angle <= 90.0f) {
            Matrix44 matrix;
            base::math::CopyMatrix(&matrix, far_swing.GrowAt(i).matrix);
            TurnRound(&matrix);
            MoveBy(&matrix, Vector3(far_end.x, far_end.y, 0.0f));
            CVector3D tip = GetTip(matrix, self->tail_length + 20.0f);
            CVector2D flat;
            fn_710007b430(&flat, &tip);
            UnkTilePoint point = {flat.x, flat.y, 0.0f};
            AddPoint(outline, &point);
        }
    }
    for (u32 i = 0; i < near_swing.count; i += g_unk_7101a576f0) {
        if (near_swing.data[i].angle >= 90.0f && near_swing.data[i].angle <= 270.0f) {
            Matrix44 matrix;
            base::math::CopyMatrix(&matrix, near_swing.GrowAt(i).matrix);
            TurnRound(&matrix);
            MoveBy(&matrix, Vector3(near_end.x, near_end.y, 0.0f));
            CVector3D tip = GetTip(matrix, self->tail_length + 20.0f);
            CVector2D flat;
            fn_710007b430(&flat, &tip);
            UnkTilePoint point = {flat.x, flat.y, 0.0f};
            AddPoint(outline, &point);
        }
    }
    for (u32 i = 0; i < far_swing.count; i += g_unk_7101a576f0) {
        if (far_swing.data[i].angle >= 270.0f && far_swing.data[i].angle <= 360.0f) {
            Matrix44 matrix;
            base::math::CopyMatrix(&matrix, far_swing.GrowAt(i).matrix);
            TurnRound(&matrix);
            MoveBy(&matrix, Vector3(far_end.x, far_end.y, 0.0f));
            CVector3D tip = GetTip(matrix, self->tail_length + 20.0f);
            CVector2D flat;
            fn_710007b430(&flat, &tip);
            UnkTilePoint point = {flat.x, flat.y, 0.0f};
            AddPoint(outline, &point);
        }
    }

    fn_7100119f98(outline, true);
    fn_7100d62d40(outlines, outline);
    shape->field_0x98 = true;
    return true;
}
