#pragma once

// GunListener (inferred name; no reflection type, RTTI or string names it): the registration of an object that listens
// to an actor's gun component, 0x20 bytes, held by value by CMorphBallLauncherComponent, as AnimationListener is for the
// animation component. Its virtual table is the original's object at 0x7101a23280. An owner sets `context` to itself and
// `callback` to its handler and adds the registration to the component's list at +0x228 (fn_710083b0b4); the destructor
// (fn_7100324e14) takes it off that list (fn_710083b0bc) while the component is alive and drops the handle's count. The
// component calls the callback with an event about its shots (fn_710083e33c with 1) and drops a listener whose callback
// answers with bit 0 clear.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct WeakHandle;

class GunListener {
public:
    virtual ~GunListener();
    void* context;                              // 0x8: the owner, untyped by design
    u32 (*callback)(void* context, u32 event);  // 0x10
    WeakHandle* gun;                            // 0x18: the gun component listened to
};
static_assert(sizeof(GunListener) == 0x20, "GunListener layout");
