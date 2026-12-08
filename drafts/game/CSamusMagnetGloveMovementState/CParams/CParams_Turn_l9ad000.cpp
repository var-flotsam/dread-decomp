// In the CSamusMagnetGloveMovementState::CParams unit: fn_71009ad000 checks a turn along a magnet surface
// segment against the input direction and picks the action (or falls off the surface).
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "reflected/CCharClassForceDefaultActionTrack.h"
#include "types.h"

#include <math.h>

struct UnkMagnetFallState_ovb0082;
struct UnkTrackMovement_ovb0021;

const base::reflection::CClass* fn_7100cfabc8();  // CCharClassForceDefaultActionTrack::refl_GetClass
void fn_71009a9434(UnkMagnetFallState_ovb0082* self);
bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self, const base::reflection::CClass* cls, ActionInsertRequest* params,
                   bool forced);

struct UnkMagnetOwner_l9ad000 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkMagnetMover_l9ad000 {
    u8 pad_0x0[0x3cc];
    u32 collision_mask;  // 0x3cc
};

struct UnkMagnetState_l9ad000 {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9ad000* owner;    // 0x30
    UnkMagnetMover_l9ad000* mover;    // 0x38
    u8 pad_0x40[0x210];
    u8 field_0x250[4];                // 0x250
    bool field_0x254;                 // 0x254
    u8 pad_0x255[0xb];
    u8 field_0x260[0x18];             // 0x260
    u8 field_0x278[8];                // 0x278: the probe shape
};

// The surface's frame: its origin column.
struct UnkMagnetFrame_l9ad000 {
    u8 pad_0x0[0x10];
    f32 x;  // 0x10
    u8 pad_0x14[0xc];
    f32 y;  // 0x20
    u8 pad_0x24[0xc];
    f32 z;  // 0x30
};

bool fn_71009ae460(UnkMagnetState_l9ad000* self, void* a, ActionInsertRequest* request, void* b);

// Looks up the force-default track; when there is one, lets the record of `getter`'s class fill the request
// in. With no action then, takes `fallback`.
static inline void PickTrackAction(UnkMagnetState_l9ad000* self, const base::reflection::CClass* (*getter)(),
                                   ActionInsertRequest* request, s64 fallback) {
    UnkMagnetMover_l9ad000* mover = self->mover;
    UnkAnimationComponent* animation = self->owner->animation;
    UnkTrackQuery query = {fn_7100cfabc8(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    if (query.result) {
        bool run = static_cast<CCharClassForceDefaultActionTrack*>(query.result)->brun;
        CCharacterMovement_BuildRequestParamsFromRecordOfClass(reinterpret_cast<UnkTrackMovement_ovb0021*>(mover), getter(), request,
                                                               run);
    }
    if (request->action == -1)
        request->action = fallback;
}

bool fn_71009ad000(UnkMagnetState_l9ad000* self,const base::math::CVector2D* dir, const UnkSegment2D* seg,
                   const base::math::CVector2D* push, bool allowBack, bool allowForward,
                   const UnkMagnetFrame_l9ad000* frame, ActionInsertRequest* request, bool* fell, bool* turned) {
    UnkVec2Result normal = fn_7100125e78(seg);
    f32 tx = seg->end.x - seg->start.x;
    f32 ty = seg->end.y - seg->start.y;
    f32 len = sqrtf(tx * tx + ty * ty);
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        tx *= inv;
        ty *= inv;
    }

    f32 angle = atan2f(dir->y, dir->x);
    f32 side = normal.x + normal.y * 0.0f;
    f32 lo = side > 0.0f ? -1.9547688f : -2.7488935f;
    f32 hi = side > 0.0f ? -0.38397244f : -1.1780972f;
    if (angle >= lo && angle <= hi && !self->field_0x254) {
        fn_71009a9434(reinterpret_cast<UnkMagnetFallState_ovb0082*>(self));
        return false;
    }

    f32 dot = normal.x * dir->x + normal.y * dir->y;
    f32 normalLen = sqrtf(normal.x * normal.x + normal.y * normal.y);
    f32 dirLen = sqrtf(dir->x * dir->x + dir->y * dir->y);
    if (!(acosf(dot / (normalLen * dirLen)) < 2.7488935f))
        return true;

    f32 along = tx * dir->x + ty * dir->y;
    f32 pushSide = push->x + push->y * 0.0f;
    bool against = (along > 0.0f && pushSide < 0.0f) || (along < 0.0f && pushSide > 0.0f);
    bool up = (side > 0.0f && along < 0.0f) || (along > 0.0f && side <= 0.0f);
    if (!against) {
        request->action = up ? 0x60f368725a6a95a6 : (s64)0xad5f5713df805081;
        return true;
    }

    bool forward = allowForward && along > 0.0f;
    bool canTurn = allowBack ? (along < 0.0f || forward) : forward;
    if (!canTurn) {
        const f32 k = 0.70710677f;
        base::math::Vector3 probe(frame->x + push->x * k, frame->y + (up ? k : -k) * push->y, frame->z + 0.0f);
        UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
        bool hit = false;
        if (sub) {
            void* tracker = sub->field_0x820;
            u32 mask = self->mover->collision_mask;
            UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(probe);
            hit = QueryCollisionTreeForTransformedShapeOverlaps(static_cast<UnkTree*>(tracker), mask,
                                                                reinterpret_cast<UnkShape*>(self->field_0x278),
                                                                reinterpret_cast<const UnkMtx44*>(&xf), nullptr, 0);
        }
        if (!hit) {
            if (up)
                PickTrackAction(self, fn_7100c3b9dc, request, (s64)0xd473711026228185);
            else
                PickTrackAction(self, fn_7100c3b47c, request, 0x3227e157fcc4a8e7);
            *fell = true;
            return true;
        }
    }

    *turned = fn_71009ae460(self, self->field_0x260, request, self->field_0x250);
    return true;
}
