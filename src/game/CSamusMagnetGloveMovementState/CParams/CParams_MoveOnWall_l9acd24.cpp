// CSamusMagnetGloveMovementState::CParams unit (tools/tu_map.py unit 1466): what happens when she moves on along a
// segment of a magnet wall. Moving away from where she is pushed she turns round; otherwise she goes on to the
// neighbouring surface, or runs off the end when nothing is there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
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
using base::math::operator-;

struct UnkMagnetState_l9aca44;
struct UnkMagnetState_l9ae110;
struct UnkTrackMovement_ovb0021;
bool fn_71009ae110(UnkMagnetState_l9ae110* self, const CVector2D* dir, ActionInsertRequest* request, u32* outHandle);
bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self, const base::reflection::CClass* cls, ActionInsertRequest* params,
                   bool forced);

struct UnkMagnetOwner_l9acd24 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkMagnetMovement_l9acd24 {
    u8 pad_0x0[0x3cc];
    u32 collision_mask;  // 0x3cc
};

struct UnkMagnetState_l9acd24 {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9acd24* owner;        // 0x30
    UnkMagnetMovement_l9acd24* movement;  // 0x38
    u8 pad_0x40[0x250 - 0x40];
    u32 handle;  // 0x250, the edge she is on
    u8 pad_0x254[0x260 - 0x254];
    CVector2D dir;  // 0x260, the way she moves
    u8 pad_0x268[0x278 - 0x268];
    u8 shape[8];  // 0x278, what the probe tests
};
static_assert(__builtin_offsetof(UnkMagnetState_l9acd24, shape) == 0x278, "state layout");

// What the update is given: the frame time and where she is.
struct UnkMagnetUpdate_l9acd24 {
    f32 dt;
    Transform placement;  // 0x4
};

// The tweak-turn track, which fills a request in.
struct UnkTurnTrack_l9acd24 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

// Fills the request in for a turn: from the animation's tweak-turn track, or else with the default turn.
static inline void FillTurnRequest(UnkMagnetState_l9acd24* self, ActionInsertRequest* request) {
    UnkTrackQuery query = {fn_7100d34868(), nullptr, -1.0f};
    fn_710117b08c(self->owner->animation, &query);
    if (query.result)
        reinterpret_cast<UnkTurnTrack_l9acd24*>(query.result)->vf_0x18(request);
    if (request->action == -1) {
        request->action = 0x97ce96259171ec79;
        if (fn_710117ae38(self->owner->animation, request->action, false))
            request->insertFlags.bits |= 2;
    }
}

// Lets the track of class `getter` fill the request in while the animation has a force-default track; a request left
// without an action gets `fallback`.
static inline void FillRequest(UnkMagnetState_l9acd24* self, const base::reflection::CClass* (*getter)(),
                               ActionInsertRequest* request, s64 fallback) {
    UnkAnimationComponent* animation = self->owner->animation;
    UnkMagnetMovement_l9acd24* movement = self->movement;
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
static inline bool IsBlocked(UnkMagnetState_l9acd24* self, const Vector3& position) {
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

// How far a direction points along the surface.
static inline f32 Along(const CVector2D& tangent, const CVector2D& v) {
    return tangent.x * v.x + tangent.y * v.y;
}

void fn_71009acd24(UnkMagnetState_l9aca44* state, f32, const UnkSegment2D* segment, const CVector2D* push,
                   bool can_turn_back, bool can_turn_on, const void* frame, ActionInsertRequest* request, bool* left,
                   bool* turned) {
    UnkMagnetState_l9acd24* self = reinterpret_cast<UnkMagnetState_l9acd24*>(state);
    const UnkMagnetUpdate_l9acd24* update = static_cast<const UnkMagnetUpdate_l9acd24*>(frame);

    const f32 with_push = base::math::Dot(self->dir, *push);
    CVector2D tangent = segment->end - segment->start;
    const f32 length = base::math::Length(tangent);
    if (length != 0.0f) {
        const f32 inverse = 1.0f / length;
        tangent.x *= inverse;
        tangent.y *= inverse;
    }

    if (with_push > 0.0f) {
        const bool can_turn =
            (can_turn_back && Along(tangent, self->dir) < 0.0f) || (can_turn_on && Along(tangent, self->dir) > 0.0f);
        const Vector3 position = update->placement.GetTranslation();
        const f32 rise = push->y * 0.0f;
        const Vector3 probe(position.x + push->x, position.y + rise, position.z + 0.0f);
        const bool blocked = IsBlocked(self, probe);
        if (can_turn || blocked) {
            *turned = can_turn && fn_71009ae110(reinterpret_cast<UnkMagnetState_l9ae110*>(self), &self->dir, request,
                                                &self->handle);
        } else {
            FillRequest(self, fn_7100d29268, request, 0x222d16fc5f418c4f);
            *left = true;
        }
    } else {
        FillTurnRequest(self, request);
    }
}
