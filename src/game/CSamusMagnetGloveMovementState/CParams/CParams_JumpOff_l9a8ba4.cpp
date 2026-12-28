// CSamusMagnetGloveMovementState::CParams' unit (tools/tu_map.py unit 1466): Samus jumps off a magnet surface. Off a
// wall they jump towards it from a hang when there is one to take (a spin jump, or the hang state itself) or away from
// it, off a ceiling or a floor away from the surface's middle; without room the jump becomes a fall.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkSamusInputMovement.h"
#include "game/UnkTU109.h"
#include "game/UnkTU1455.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "reflected/CCharClassAllowEarlyJumpOverHangTrack.h"
#include "reflected/CCharClassTweakMagnetJumpSurfaceTypeTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMagnetMovement_l9a8ba4;
struct UnkMagnetFallState_ovb0082;
struct UnkMagnetDirState_ovb0082;
struct UnkMagnetDirOut_ovb0082;
struct UnkGloveParams_l9a9784;
struct UnkGloveInput_l9a9784;

void fn_71009ebdfc(UnkMagnetMovement_l9a8ba4* movement, f32 delay);
void fn_71009a9434(UnkMagnetFallState_ovb0082* self);
// The original's unit defines it, so the compiler knows it doesn't keep `dir`; noescape says so here.
void fn_71009a9628(UnkMagnetDirState_ovb0082* self, const Vector3* __attribute__((noescape)) dir,
                   UnkMagnetDirOut_ovb0082* out_2d, CVector3D* out_back, Vector3* out_rot,
                   ActionInsertRequest* request);
bool fn_71009a9784(UnkGloveParams_l9a9784* self, void* arg1, UnkGloveInput_l9a9784* input, ActionInsertRequest* out,
                   bool* morphed);

extern void* g_unk_7101a22c88[];
extern const CVector2D g_unk_710164b3c8 __attribute__((visibility("hidden")));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkJumpParams_l9a8ba4 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    Vector3 speed;                // 0x3c

    explicit UnkJumpParams_l9a8ba4(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3),
          speed(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkJumpParams_l9a8ba4) == 0x48, "layout");

// CSamusHangMovementState::CParams (vtable g_unk_7101a22c88).
struct UnkHangParams_l9a8ba4 : UnkJumpParams_l9a8ba4 {
    Vector3 position;  // 0x48
    Vector3 field_0x54;
    Vector3 field_0x60;
    void* field_0x70;
    Vector3 field_0x78;
    UnkSegment2D segment;  // 0x84
    u32 field_0x98;
    u32 field_0x9c;

    UnkHangParams_l9a8ba4()
        : UnkJumpParams_l9a8ba4(&g_unk_7101a22c88[2]),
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
static_assert(__builtin_offsetof(UnkHangParams_l9a8ba4, segment) == 0x84, "layout");
static_assert(sizeof(UnkHangParams_l9a8ba4) == 0xa0, "layout");

// A collider's shape; kind 0x10 holds a polygon collection at +0xa8.
struct UnkMagnetShape_l9a8ba4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 Kind();  // vf_0x18
    u8 pad_0x8[0xa8 - 0x8];
    u8 polygons[1];  // 0xa8
};

struct UnkMagnetBody_l9a8ba4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x158 - 0x94];
    UnkMagnetShape_l9a8ba4* shape;  // 0x158
};
static_assert(__builtin_offsetof(UnkMagnetBody_l9a8ba4, shape) == 0x158, "layout");

struct UnkMagnetLink_l9a8ba4 {
    u8 pad_0x0[0x10];
    UnkMagnetBody_l9a8ba4* body;  // 0x10
};

struct UnkMagnetStick_l9a8ba4 {
    u8 pad_0x0[0x9ec];
    f32 x;  // 0x9ec
    f32 y;  // 0x9f0
};

struct UnkMagnetAim_l9a8ba4 {
    u8 pad_0x0[0x360];
    bool active;  // 0x360
};

struct UnkMagnetOwner_l9a8ba4;
struct UnkMagnetOwnerVtable_l9a8ba4 {
    void* pad_0x0[0xd8 / 8];
    void (*SetAngles)(UnkMagnetOwner_l9a8ba4* self, const Vector3* angles, bool now);  // 0xd8
};

struct UnkMagnetOwner_l9a8ba4 {
    UnkMagnetOwnerVtable_l9a8ba4* vtable;
    u8 pad_0x8[0x38 - 0x8];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1d8 - 0x94];
    UnkMagnetStick_l9a8ba4* stick;  // 0x1d8
    u8 pad_0x1e0[0x220 - 0x1e0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkMagnetAim_l9a8ba4* aim;  // 0x2b0
    u8 pad_0x2b8[0x3b0 - 0x2b8];
    bool moved;  // 0x3b0

    void SetPosition(const Vector3& position) {
        xform.SetTranslation(position);
        moved = true;
    }
    void SetAngles(const Vector3& angles) { vtable->SetAngles(this, &angles, true); }
};
static_assert(__builtin_offsetof(UnkMagnetOwner_l9a8ba4, moved) == 0x3b0, "layout");

struct UnkMagnetMovementVtable_l9a8ba4 {
    void* pad_0x0[0x208 / 8];
    void (*SetDirection)(UnkMagnetMovement_l9a8ba4* self, const Vector3* dir);  // 0x208
    void* pad_0x210[(0x380 - 0x210) / 8];
    void (*vf_0x380)(UnkMagnetMovement_l9a8ba4* self);
};

struct UnkMagnetMovement_l9a8ba4 {
    UnkMagnetMovementVtable_l9a8ba4* vtable;
    u8 pad_0x8[0x40 - 0x8];
    f32 push;  // 0x40
    u8 pad_0x44[0x396 - 0x44];
    bool hangs;  // 0x396
    u8 pad_0x397[0x7e4 - 0x397];
    bool stealth;  // 0x7e4
    u8 pad_0x7e5[0x2318 - 0x7e5];
    f32 field_0x2318;
    bool field_0x231c;
    u8 pad_0x231d[0x2330 - 0x231d];
    f32 field_0x2330;
    f32 field_0x2334;

    void SetDirection(const Vector3& dir) { vtable->SetDirection(this, &dir); }
    void SetAway(f32 direction, f32 time) {
        field_0x2330 = direction;
        field_0x2334 = time;
    }
    void SetAwayTime(f32 time) {
        field_0x2318 = time;
        field_0x231c = true;
    }
};
static_assert(__builtin_offsetof(UnkMagnetMovement_l9a8ba4, field_0x2334) == 0x2334, "layout");

struct UnkMagnetConfig_l9a8ba4 {
    u8 pad_0x0[0x4c];
    Vector3 offset;  // 0x4c
    u8 pad_0x58[0x90 - 0x58];
    Vector3 anchor;  // 0x90
};

struct UnkMagnetState_l9a8ba4 {
    u8 pad_0x0[0x8];
    UnkAirTarget_B71a6* target;  // 0x8
    u8 pad_0x10[0x30 - 0x10];
    UnkMagnetOwner_l9a8ba4* owner;        // 0x30
    UnkMagnetMovement_l9a8ba4* movement;  // 0x38
    u8 pad_0x40[0x188 - 0x40];
    UnkMagnetConfig_l9a8ba4* config;  // 0x188
    f32 blend_time;                   // 0x190
    u8 pad_0x194[0x1ac - 0x194];
    f32 field_0x1ac;
    u8 pad_0x1b0[0x1c0 - 0x1b0];
    u32 surface;        // 0x1c0
    Vector3 direction;  // 0x1c4
    u8 pad_0x1d0[0x1e8 - 0x1d0];
    UnkMagnetLink_l9a8ba4* attachment;  // 0x1e8
    UnkMagnetLink_l9a8ba4* platform;    // 0x1f0
    u8 pad_0x1f8[0x250 - 0x1f8];
    u32 segment;  // 0x250
};
static_assert(__builtin_offsetof(UnkMagnetState_l9a8ba4, segment) == 0x250, "layout");

struct UnkMagnetTunable_l9a8ba4 {
    u8 pad_0x0[0x58];
    f32 fMagnetWallJumpIgnoreMovementTime;                    // 0x58
    f32 fOpticalCamouflageMagnetWallJumpIgnoreMovementTime;  // 0x5c
};

struct UnkMagnetAimTunable_l9a8ba4 {
    u8 pad_0x0[0xb0];
    f32 min_angle;  // 0xb0
};

// Bytes at +0xc4 of the game manager.
struct UnkMagnetGameMode_l9a8ba4 {
    bool enabled;  // 0xc4
    u8 pad_0x1;
    bool allows_spin;  // 0xc6
};

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline bool AllowsSpin(const UnkGameManager* gm) {
    const UnkMagnetGameMode_l9a8ba4& mode = reinterpret_cast<const UnkMagnetGameMode_l9a8ba4&>(gm->field_0xc4);
    if ((gm->field_0xc8 != 0 || gm->field_0x10c) && mode.enabled)
        return mode.allows_spin;
    return true;
}

static inline f32 Select(bool condition, f32 yes, f32 no) {
    return condition ? yes : no;
}

// How long input towards the wall is ignored after a jump off it.
static inline f32 AwayTime() {
    const UnkMagnetTunable_l9a8ba4& tunable = reinterpret_cast<const UnkMagnetTunable_l9a8ba4&>(g_tunable_samus_magnet_glove_movement_state);
    return Select(fn_7100df5740(g_unk_7101d47310), tunable.fOpticalCamouflageMagnetWallJumpIgnoreMovementTime,
                  tunable.fMagnetWallJumpIgnoreMovementTime);
}

// The segment of the platform's outline that Samus holds on to.
static inline UnkSegment2D HeldSegment(const UnkMagnetState_l9a8ba4* self) {
    UnkMagnetShape_l9a8ba4* shape = self->platform->body->shape;
    UnkMagnetShape_l9a8ba4* polygons = shape ? (shape->Kind() == 0x10 ? shape : nullptr) : nullptr;
    return fn_710012436c(reinterpret_cast<const UnkPolygonCollection2D*>(polygons->polygons), self->segment);
}

// The rotation that faces `dir`; fn_710007a7f0 reads it in place (UnkTU54.h declares it by value).
static inline Vector3 DirectionAngles(const Vector3& dir) {
    return reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(dir);
}

static inline void SetDirectionAngles(Vector3& out, const Vector3& dir) {
    const Vector3 angles = DirectionAngles(dir);
    reinterpret_cast<CVector3D&>(out) = reinterpret_cast<const CVector3D&>(angles);
}

static inline void Add(Vector3& to, const Vector3& v) {
    to.x += v.x;
    to.y += v.y;
    to.z += v.z;
}

void fn_71009a8ba4(UnkMagnetState_l9a8ba4* self) {
    if (!fn_71009e9bb8(reinterpret_cast<UnkSamusMovement_l9e13b4*>(self->movement)))
        return;
    if (self->owner->aim && self->owner->aim->active)
        return;

    u32 surface = self->surface;
    UnkTrackQuery query = {CCharClassTweakMagnetJumpSurfaceTypeTrack::refl_GetClass(), nullptr, -1.0f};
    if (fn_710117b08c(self->owner->animation, &query))
        surface = static_cast<u32>(
            static_cast<CCharClassTweakMagnetJumpSurfaceTypeTrack*>(query.result)->eSurfaceType);
    if (surface == 0) {
        const UnkMagnetStick_l9a8ba4* stick = self->owner->stick;
        f32 angle = atan2f(stick->y, fabsf(stick->x));
        if (angle <= reinterpret_cast<const UnkMagnetAimTunable_l9a8ba4&>(g_tunable_aim).min_angle) {
            fn_71009a9434(reinterpret_cast<UnkMagnetFallState_ovb0082*>(self));
            return;
        }
    }

    UnkJumpParams_l9a8ba4 params(g_unk_7101a22ce8 + 0x10);
    params.mode = 1;
    params.speed = Vector3(0.0f, 0.0f, 0.0f);
    if (surface == 0) {
        Vector3 dir = self->direction;
        if (query.result) {
            UnkSegment2D segment = HeldSegment(self);
            UnkVec2Result normal = fn_7100125e78(&segment);
            dir = Vector3(-normal.x, -normal.y, 0.0f);
        }

        Vector3 position = self->owner->xform.GetTranslation();
        if (self->blend_time > 0.0f) {
            const UnkMagnetConfig_l9a8ba4* config = self->config;
            position = config->offset;
            if (self->attachment && self->attachment->body)
                Add(position, self->attachment->body->xform.GetTranslation() - config->anchor);
        }

        Vector3 back(0.0f, 0.0f, 0.0f);
        Vector3 angles(0.0f, 0.0f, 0.0f);
        UnkHangParams_l9a8ba4 hang;
        ActionInsertRequest hang_request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                         base::global::timeline::AllLayers().bits);
        bool morphed = false;
        if (Sign(self->movement->push) == Sign(dir.x) &&
            fn_71009a9784(reinterpret_cast<UnkGloveParams_l9a9784*>(self), &position,
                          reinterpret_cast<UnkGloveInput_l9a9784*>(&hang), &hang_request, &morphed)) {
            self->blend_time = 0.0f;
            self->owner->SetPosition(hang.position);
            if (fn_710117b348(self->owner->animation, CCharClassAllowEarlyJumpOverHangTrack::refl_GetClass()) &&
                fn_71009e9fe0(self->movement) && AllowsSpin(g_unk_7101d47310) && !morphed) {
                UnkSamusInputSample sample = {};
                fn_71009ecf34(reinterpret_cast<UnkSamusInputMovement*>(self->movement), &sample, false);
                params.speed.x = sample.x * dir.x;
                params.speed.y = sample.y.value;
                back = dir;
                SetDirectionAngles(angles, dir);
                params.request.action = StringCrc64("hanginitspinjumpinit", 20);
                fn_71009ebdfc(self->movement, 0.2f);
            } else {
                self->movement->SetDirection(-dir);
                self->owner->SetAngles(DirectionAngles(-dir));
                self->movement->hangs = true;
                fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&hang));
                CAnimationComponent_SendActionRequestRecordToTrack(
                    reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                    reinterpret_cast<const UnkRequest_7101176ea8*>(&hang_request), 0xf4061ff25a2163d6);
                self->movement->vtable->vf_0x380(self->movement);
                return;
            }
        } else {
            f32 away_time = AwayTime();
            self->movement->SetAway(dir.x, away_time);
            self->movement->SetAwayTime(away_time);
            fn_71009a9628(reinterpret_cast<UnkMagnetDirState_ovb0082*>(self), &dir,
                          reinterpret_cast<UnkMagnetDirOut_ovb0082*>(&params.speed),
                          reinterpret_cast<CVector3D*>(&back), &angles, &params.request);
        }
        params.request.insertFlags.bits |= 8;
        self->movement->SetDirection(back);
        self->owner->SetAngles(angles);
    } else if (surface == 1 || surface == 2) {
        if (query.result) {
            UnkSegment2D segment = HeldSegment(self);
            f32 middle = (segment.start.x + segment.end.x) * 0.5f;
            Vector3 away = Vector3(1.0f, 0.0f, 0.0f) * Sign(middle - self->owner->xform.m[0][3]);
            self->movement->SetDirection(away);
            self->owner->SetAngles(DirectionAngles(away));
            params.request.insertFlags.bits = 8;
        }
        params.request.action = !self->movement->stealth ? 0xea0693966a28c0f0 : 0xbf7cd046ae83b513;
    }
    params.request.insertFlags.bits |= 1;
    fn_710098ae04(self->target, reinterpret_cast<UnkAirRequest_B71a6*>(&params));
    self->field_0x1ac = 0.0f;
}
