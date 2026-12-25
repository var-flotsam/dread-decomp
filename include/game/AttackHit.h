#pragma once

// What CAttackComponent keeps of its hits and who it tells of them. No RTTI, reflected type or string names these
// types; the names are inferred from use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "types.h"

class CActor;
class DamageRequest;

// Where a hit struck: the 0x30 bytes that CollisionHit holds at +0x10 and DamageRequest at +0x68, member for member
// (game/CollisionHit.h and game/DamageRequest.h say what each is). CAttackComponent copies them from the one in slot
// 0x198 (fn_7101136314) and from the other in slot 0x190 (fn_7101136bb4).
struct HitPoint {
    s32 field_0x0 = -1;
    base::math::CVector3D point;
    base::math::CVector3D movement;
    base::math::CVector3D normal;
    f32 field_0x28;
    u32 field_0x2c;
};
static_assert(sizeof(HitPoint) == 0x30, "HitPoint layout");

// Who hears of a hit: a list of registrations that may be changed while it is called (fn_7101138188 takes one out;
// `calling` says how many calls are running, and what is added or removed meanwhile waits in the other two).
// CAttackComponent's slot 0x190 (fn_7101136bb4) calls each registration's function with its context.
struct HitListener;
class HitListeners {
public:
    virtual ~HitListeners();
    base::global::CRntVector<HitListener*> pending_add;     // 0x8
    base::global::CRntVector<HitListener*> pending_remove;  // 0x30
    base::global::CRntVector<HitListener*> items;           // 0x58
    s32 calling;                                            // 0x80
};
static_assert(sizeof(HitListeners) == 0x88, "HitListeners layout");

// A function CAttackComponent calls once a hit has hurt someone, with the actor, the request and how much life it took.
struct HitTakenCallback {
    void* context;
    void (*fn)(void* context, CActor* victim, const DamageRequest* request, f32 life_taken);
};
static_assert(sizeof(HitTakenCallback) == 0x10, "HitTakenCallback layout");
