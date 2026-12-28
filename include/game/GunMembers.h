#pragma once

// What CGunComponent and CSamusGunComponent keep beyond the engine's types (the names are inferred: no RTTI,
// reflected type or string names them).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

class CGun;
struct WeakHandle;

// The guns that can stand in for one another in one place, the one in use first.
using GunGroup = base::global::CRntVector<CGun*>;

// Who hears of a shot: a list of registrations that may be changed while it is called, as HitListeners is
// (game/AttackHit.h). fn_710083d27c and fn_710083e33c call each registration's function with its context;
// fn_7100841838 takes one out.
struct FireListener;
class FireListeners {
public:
    virtual ~FireListeners();
    base::global::CRntVector<FireListener*> pending_add;     // 0x8
    base::global::CRntVector<FireListener*> pending_remove;  // 0x30
    base::global::CRntVector<FireListener*> items;           // 0x58
    s32 calling;                                             // 0x80: how many calls are running
};
static_assert(sizeof(FireListeners) == 0x88, "FireListeners layout");

// Told of an item by its name (the game manager's set at +0x1d28).
using ItemPickedCallback = base::DeferredCallback<const base::global::CStrId&>;
static_assert(sizeof(ItemPickedCallback) == 0x18, "ItemPickedCallback layout");

// Something Samus's spinning body has hit, which it does not hit again at once (fn_710085ab64).
struct SpinAttackHit {
    WeakHandle* object;
    s32 tile_x;    // 0x8: the lowest number for none, as in every entry fn_710085ab64 makes
    s32 tile_y;    // 0xc: likewise
    f32 hit_time;  // 0x10: the game time of the hit; the screw attack may hit it again 0.2 s later
};
static_assert(sizeof(SpinAttackHit) == 0x18, "SpinAttackHit layout");
