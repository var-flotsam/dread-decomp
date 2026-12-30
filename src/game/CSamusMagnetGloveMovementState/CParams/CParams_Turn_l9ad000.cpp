// CSamusMagnetGloveMovementState (unit 1466): what happens when she moves on along a segment of a magnet surface.
// Pushing down, within a sector set by the side it faces, she falls off; pushing into it she stays. The way
// she faces she runs along it or, at its end or when something blocks her, goes on to the next surface; the other way
// she turns round.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassForceDefaultActionTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkMagnetFallState_ovb0082;
struct UnkTrackMovement_ovb0021;
void fn_71009a9434(UnkMagnetFallState_ovb0082* self);
bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self, const base::reflection::CClass* cls, ActionInsertRequest* params,
                   bool forced);

struct UnkMagnetMovement_l9ad000 {
    u8 pad_0x0[0x3cc];
    u32 collision_mask;  // 0x3cc
};

struct UnkMagnetState_l9ad000 {
    u8 pad_0x0[0x30];
    UnkActor* owner;        // 0x30
    UnkMagnetMovement_l9ad000* movement;  // 0x38
    u8 pad_0x40[0x250 - 0x40];
    u8 field_0x250[4];
    bool field_0x254;
    u8 pad_0x255[0x260 - 0x255];
    u8 field_0x260[0x278 - 0x260];
    u8 shape[8];  // 0x278, what the probe tests
};
static_assert(__builtin_offsetof(UnkMagnetState_l9ad000, shape) == 0x278, "state layout");

// What the update is given: the frame time and where she is.
struct UnkMagnetUpdate_l9ad000 {
    f32 dt;
    Transform placement;  // 0x4
};

struct UnkMagnetState_l9ae460;
bool fn_71009ae460(UnkMagnetState_l9ae460* self, const CVector2D* dir, ActionInsertRequest* request, u32* outHandle);

// Lets the track of class `getter` fill the request in while the animation has a force-default track; a request left
// without an action gets `fallback`.
static inline void FillRequest(UnkMagnetState_l9ad000* self, const base::reflection::CClass* (*getter)(),
                               ActionInsertRequest* request, s64 fallback) {
    UnkMagnetMovement_l9ad000* movement = self->movement;
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    UnkTrackQuery query = {fn_7100cfabc8(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    if (query.result) {
        bool run = static_cast<CCharClassForceDefaultActionTrack*>(query.result)->brun;
        CCharacterMovement_BuildRequestParamsFromRecordOfClass(reinterpret_cast<UnkTrackMovement_ovb0021*>(movement),
                                                               getter(), request, run);
    }
    if (request->action == -1)
        request->action = fallback;
}

// Whether something solid is where the state's shape ends up at `position`.
static inline bool IsBlocked(UnkMagnetState_l9ad000* self, const Vector3& position) {
    const u32 mask = self->movement->collision_mask;
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    if (!collision)
        return false;
    UnkTree* tree = static_cast<UnkTree*>(collision->field_0x820);
    UnkShape* shape = reinterpret_cast<UnkShape*>(self->shape);
    UnkMatrix44_7100078c9c placement = BuildTranslationMatrixFromVec3(position);
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, shape,
                                                         reinterpret_cast<const UnkMtx44*>(&placement), nullptr, 0);
}

// How far a vector points to the right.
static inline f32 Rightward(const UnkVec2Result& v) {
    return v.x + v.y * 0.0f;
}

// How far a direction points along the surface.
static inline f32 Along(const CVector2D& tangent, const UnkVec2Result& v) {
    return tangent.x * v.x + tangent.y * v.y;
}

bool fn_71009ad000(UnkMagnetState_l9ad000* self, const CVector2D* direction, const UnkSegment2D* segment,
                   const CVector2D* push, bool can_turn_back, bool can_turn_on, const UnkMagnetUpdate_l9ad000* update,
                   ActionInsertRequest* request, bool* left, bool* turned) {
    const UnkVec2Result normal = fn_7100125e78(segment);
    CVector2D tangent = segment->end - segment->start;
    const f32 length = base::math::Length(tangent);
    if (length != 0.0f) {
        const f32 inverse = 1.0f / length;
        tangent.x *= inverse;
        tangent.y *= inverse;
    }

    const f32 angle = atan2f(direction->y, direction->x);
    const f32 side = Rightward(normal);
    const f32 low = side > 0.0f ? -1.9547688f : -2.7488935f;
    const f32 high = side > 0.0f ? -0.38397244f : -1.1780972f;
    if (angle >= low && angle <= high && !self->field_0x254) {
        fn_71009a9434(reinterpret_cast<UnkMagnetFallState_ovb0082*>(self));
        return false;
    }

    const f32 dot = normal.x * direction->x + normal.y * direction->y;
    const f32 normal_length = sqrtf(normal.x * normal.x + normal.y * normal.y);
    const f32 direction_length = sqrtf(direction->x * direction->x + direction->y * direction->y);
    if (!(acosf(dot / (normal_length * direction_length)) < 2.7488935f))
        return true;

    const f32 along = base::math::Dot(tangent, *direction);
    const f32 push_side = Rightward(reinterpret_cast<const UnkVec2Result&>(*push));
    const bool against = (along > 0.0f && push_side < 0.0f) || (along < 0.0f && push_side > 0.0f);
    const bool up = (side > 0.0f && along < 0.0f) || (!(side > 0.0f) && along > 0.0f);
    if (against) {
        const auto& way = reinterpret_cast<const UnkVec2Result&>(*direction);
        const bool can_turn =
            (can_turn_back && Along(tangent, way) < 0.0f) || (can_turn_on && Along(tangent, way) > 0.0f);
        if (!can_turn) {
            const f32 diagonal = 0.70710677f;
            const f32 slope = up ? diagonal : -diagonal;
            const Vector3 position = update->placement.GetTranslation();
            const f32 rise = slope * push->y;
            const Vector3 probe(position.x + push->x * diagonal, position.y + rise, position.z + 0.0f);
            if (!IsBlocked(self, probe)) {
                if (up)
                    FillRequest(self, fn_7100c3b9dc, request, 0xd473711026228185);
                else
                    FillRequest(self, fn_7100c3b47c, request, 0x3227e157fcc4a8e7);
                *left = true;
                return true;
            }
        }
        *turned = fn_71009ae460(reinterpret_cast<UnkMagnetState_l9ae460*>(self),
                                reinterpret_cast<const CVector2D*>(self->field_0x260), request,
                                reinterpret_cast<u32*>(self->field_0x250));
    } else {
        request->action = up ? 0x60f368725a6a95a6 : 0xad5f5713df805081;
    }
    return true;
}
