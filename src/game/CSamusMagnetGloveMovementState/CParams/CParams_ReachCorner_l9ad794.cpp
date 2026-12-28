// CSamusMagnetGloveMovementState::CParams' unit (tools/tu_map.py unit 1466): Samus climbs to the end of a magnet wall
// and runs on, moves to its next segment, falls (going down) or hangs (going up). Returns whether they stay in the
// state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassForceDefaultActionTrack.h"
#include "reflected/CCharClassToRunTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkMagnetFallState_ovb0082;
struct UnkGloveParams_l9a9784;
struct UnkGloveInput_l9a9784;
struct UnkMagnetState_l9ade14;
struct UnkMagnetSurface_l9ade14;
struct UnkTrackMovement_ovb0021;
struct UnkMove_b152;

void fn_71009a9434(UnkMagnetFallState_ovb0082* self);
bool fn_71009a9784(UnkGloveParams_l9a9784* self, void* arg1, UnkGloveInput_l9a9784* input, ActionInsertRequest* out,
                   bool* morphed);
bool fn_71009ade14(UnkMagnetState_l9ade14* self, const CVector2D* dir, UnkMagnetSurface_l9ade14* surface,
                   u32* outHandle);
bool CCharacterMovement_BuildRequestParamsFromRecordOfClass(UnkTrackMovement_ovb0021* self,
                                                            const base::reflection::CClass* cls,
                                                            ActionInsertRequest* params, bool forced);
bool fn_71009e8218(UnkMove_b152* self, const UnkRequest_7101176ea8* request, bool flag);

extern void* g_unk_7101a22c88[];
extern const CVector2D g_unk_710164b3c8 __attribute__((visibility("hidden")));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkMoveParams_l9ad794 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    Vector3 speed;                // 0x3c

    explicit UnkMoveParams_l9ad794(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3),
          speed(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkMoveParams_l9ad794) == 0x48, "layout");

// CSamusHangMovementState::CParams (vtable g_unk_7101a22c88).
struct UnkHangParams_l9ad794 : UnkMoveParams_l9ad794 {
    Vector3 position;  // 0x48
    Vector3 field_0x54;
    Vector3 field_0x60;
    void* field_0x70;
    Vector3 field_0x78;
    UnkSegment2D segment;  // 0x84
    u32 field_0x98;
    u32 field_0x9c;

    UnkHangParams_l9ad794()
        : UnkMoveParams_l9ad794(&g_unk_7101a22c88[2]),
          position(0.0f, 0.0f, 0.0f),
          field_0x54(0.0f, 0.0f, 0.0f),
          field_0x60(0.0f, 0.0f, 0.0f),
          field_0x70(nullptr),
          field_0x78(0.0f, 0.0f, 0.0f),
          segment(g_unk_710164b3c8, g_unk_710164b3c8) {
        field_0x98 = 0xffffffff;
        field_0x9c = 0xffffffff;
    }
};
static_assert(__builtin_offsetof(UnkHangParams_l9ad794, segment) == 0x84, "layout");
static_assert(sizeof(UnkHangParams_l9ad794) == 0xa0, "layout");

struct UnkMagnetStick_l9ad794 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
};

struct UnkMagnetOwner_l9ad794 {
    u8 pad_0x0[0x1d8];
    UnkMagnetStick_l9ad794* stick;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkAnimationComponent* animation;  // 0x220
};

static inline bool ShapeOverlaps(UnkTree* tree, u32 mask, UnkShape* shape, const Vector3& position) {
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(position);
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, shape, reinterpret_cast<const UnkMtx44*>(&xf),
                                                         nullptr, 0);
}

struct UnkMagnetMovement_l9ad794;
struct UnkMagnetMovementVtable_l9ad794 {
    void* pad_0x0[0x208 / 8];
    void (*SetDirection)(UnkMagnetMovement_l9ad794* self, const Vector3* dir);  // 0x208
    void* pad_0x210[(0x380 - 0x210) / 8];
    void (*vf_0x380)(UnkMagnetMovement_l9ad794* self);
};

struct UnkMagnetMovement_l9ad794 {
    UnkMagnetMovementVtable_l9ad794* vtable;
    u8 pad_0x8[0x3cc - 0x8];
    u32 collision_mask;  // 0x3cc

    void SetDirection(const Vector3& dir) { vtable->SetDirection(this, &dir); }
};

struct UnkMagnetState_l9ad794 {
    u8 pad_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkMagnetOwner_l9ad794* owner;        // 0x30
    UnkMagnetMovement_l9ad794* movement;  // 0x38
    u8 pad_0x40[0x1c4 - 0x40];
    Vector3 direction;  // 0x1c4
    u8 pad_0x1d0[0x250 - 0x1d0];
    u32 segment;  // 0x250
    u8 pad_0x254[0x260 - 0x254];
    CVector2D climb;  // 0x260
    u8 pad_0x268[0x278 - 0x268];
    u8 shape[1];  // 0x278: the collision shape tested ahead of Samus
};
static_assert(__builtin_offsetof(UnkMagnetState_l9ad794, shape) == 0x278, "layout");

struct UnkMagnetBody_l9ad794 {
    u32 field_0x0;
    Transform xform;  // 0x4
};

struct UnkMagnetAimTunable_l9ad794 {
    u8 pad_0x0[0xb8];
    f32 min_angle;  // 0xb8
};

// Whether the state's shape at `position` touches what the movement collides with.
static inline bool IsBlocked(UnkMagnetState_l9ad794* self, const Vector3& position) {
    u32 mask = self->movement->collision_mask;
    UnkGameManagerSub_0x608* scenario = g_unk_7101d47310->field_0x608;
    return scenario && ShapeOverlaps(static_cast<UnkTree*>(scenario->field_0x820), mask,
                                     reinterpret_cast<UnkShape*>(self->shape), position);
}

// Whether there is something to hang from where Samus is; fills in how.
static inline bool FindHang(UnkMagnetState_l9ad794* self, const Transform& xform, UnkHangParams_l9ad794* hang,
                            ActionInsertRequest* request, bool* morphed) {
    Vector3 position = xform.GetTranslation();
    return fn_71009a9784(reinterpret_cast<UnkGloveParams_l9a9784*>(self), &position,
                         reinterpret_cast<UnkGloveInput_l9a9784*>(hang), request, morphed);
}

// The request to run on: the current track's, or `action`.
static inline void RunOn(UnkMagnetState_l9ad794* self, ActionInsertRequest* request, s64 action) {
    UnkAnimationComponent* animation = self->owner->animation;
    UnkMagnetMovement_l9ad794* movement = self->movement;
    UnkTrackQuery query = {CCharClassForceDefaultActionTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(animation, &query);
    if (query.result) {
        bool run = static_cast<CCharClassForceDefaultActionTrack*>(query.result)->brun;
        CCharacterMovement_BuildRequestParamsFromRecordOfClass(reinterpret_cast<UnkTrackMovement_ovb0021*>(movement),
                                                               CCharClassToRunTrack::refl_GetClass(), request, run);
    }
    if (request->action == -1)
        request->action = action;
}

// Moves on to the platform's next segment along the climb.
static inline bool NextSegment(UnkMagnetState_l9ad794* self, ActionInsertRequest* request) {
    return fn_71009ade14(reinterpret_cast<UnkMagnetState_l9ade14*>(self), &self->climb,
                         reinterpret_cast<UnkMagnetSurface_l9ade14*>(request), &self->segment);
}

bool fn_71009ad794(UnkMagnetState_l9ad794* self, bool down, bool up, const UnkSegment2D* segment, bool at_start,
                   bool at_end, UnkMagnetBody_l9ad794* body, ActionInsertRequest* request, bool* ran, bool* turned) {
    if (down) {
        bool leaves = (at_start && segment->start.y < segment->end.y) || (at_end && segment->end.y < segment->start.y);
        bool blocked = IsBlocked(self, body->xform.GetTranslation() + Vector3(0.0f, -1.0f, 0.0f));
        if (!leaves && !blocked) {
            RunOn(self, request, 0x36f0fcd20423254f);
            *ran = true;
            return true;
        }
        *turned = leaves && NextSegment(self, request);
        if (!*turned) {
            const UnkMagnetStick_l9ad794* stick = self->owner->stick;
            if (atan2f(stick->y, fabsf(stick->x)) <
                reinterpret_cast<const UnkMagnetAimTunable_l9ad794&>(g_tunable_aim).min_angle) {
                fn_71009a9434(reinterpret_cast<UnkMagnetFallState_ovb0082*>(self));
                return false;
            }
        }
    } else if (up) {
        bool leaves = (at_start && segment->start.y > segment->end.y) || (at_end && segment->end.y > segment->start.y);
        bool blocked = IsBlocked(self, body->xform.GetTranslation() + Vector3(0.0f, 1.0f, 0.0f));
        if (!leaves && !blocked) {
            RunOn(self, request, 0xc2b65f2a7da06e39);
            *ran = true;
            return true;
        }
        *turned = leaves && NextSegment(self, request);
        UnkHangParams_l9ad794 hang;
        ActionInsertRequest hang_request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                         base::global::timeline::AllLayers().bits);
        bool morphed = false;
        if (!*turned && FindHang(self, body->xform, &hang, &hang_request, &morphed)) {
            self->movement->SetDirection(-self->direction);
            body->xform.SetAngle(reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(-self->direction));
            fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&hang));
            if (morphed)
                fn_71009e8218(reinterpret_cast<UnkMove_b152*>(self->movement),
                              reinterpret_cast<const UnkRequest_7101176ea8*>(&hang_request), false);
            else
                CAnimationComponent_SendActionRequestRecordToTrack(
                    reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                    reinterpret_cast<const UnkRequest_7101176ea8*>(&hang_request), 0xf4061ff25a2163d6);
            self->movement->vtable->vf_0x380(self->movement);
            return false;
        }
    }
    return true;
}
